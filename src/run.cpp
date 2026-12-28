#include "run.hpp"

#include "failure.hpp"
#include "messages.hpp"
#include "registry.hpp"
#include "tests.hpp"
#include "warn.hpp"

#include <algorithm>
#include <atomic>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <mutex>
#include <queue>
#include <stop_token>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

using probare::TestEntryKey;
using probare::TestFunction;
using probare::TestStats;

namespace
{
    struct Entry {
        std::string_view name;
        TestFunction func;
    };

    void run_tests_parallel(TestStats &stats_,
                            const std::vector<TestEntryKey> &tests_,
                            size_t cores_);
    void run_tests_serial(TestStats &stats_,
                          const std::vector<TestEntryKey> &tests_);

} // namespace

namespace probare
{
    bool run_tests(TestStats &stats_, const TestOptions &options_)
    {
        const std::vector<TestEntryKey> tests{
            probare::test_select(options_.filters, options_.skips,
                                 options_.shard_index, options_.shard_count)};

        if (options_.parallel_cores) {
            run_tests_parallel(stats_, tests, options_.parallel_cores);
        } else {
            run_tests_serial(stats_, tests);
        }

        return stats_.error == 0;
    }

} // namespace probare

namespace
{
    void run(TestStats &stats_, std::string_view name_, TestFunction func_);

    void run_tests_parallel(TestStats &stats_,
                            const std::vector<TestEntryKey> &tests_,
                            size_t cores_)
    {
        std::mutex parallel_mutex;
        std::queue<Entry> parallel_queue;
        std::vector<Entry> serial_tests;

        const auto test_entries{probare::tests(tests_)};

        for (size_t i{0}; i < tests_.size(); ++i) {
            const auto &key{tests_[i]};
            const auto &entry{test_entries[i]};

            if (entry.serial) {
                serial_tests.emplace_back(key.name, entry.func);
            } else {
                parallel_queue.emplace(key.name, entry.func);
            }
        }

        PROBARE_MESSAGE("Running serial tests...");
        // Run Serial tests
        for (const auto &entry : serial_tests) {
            run(stats_, entry.name, entry.func);
        }

        PROBARE_MESSAGE("Running parallel tests...");
        const auto worker_func = [&](std::stop_token stop_token_) {
            while (true) {
                if (stop_token_.stop_requested()) {
                    break;
                }
                Entry entry;
                {
                    std::scoped_lock lock(parallel_mutex);
                    if (parallel_queue.empty()) {
                        break;
                    }
                    entry = std::move(parallel_queue.front());
                    parallel_queue.pop();
                }
                run(stats_, entry.name, entry.func);
            }
        };

        // checking against queue size to not spawn more workers than acutual
        // work
        size_t queue_size = parallel_queue.size();

        std::vector<std::jthread> workers;
        workers.reserve(std::min(cores_, queue_size));

        for (std::size_t i = 0; i < cores_ && i < queue_size; ++i) {
            workers.emplace_back(worker_func);
        }

        for (auto &t : workers) {
            if (t.joinable())
                t.join();
        }
    }

    void run_tests_serial(TestStats &stats_,
                          const std::vector<TestEntryKey> &tests_)
    {
        const auto test_entries{probare::tests(tests_)};

        for (size_t i{0}; i < tests_.size(); ++i) {
            const auto &key{tests_[i]};
            const auto &entry{test_entries[i]};

            run(stats_, key.name, entry.func);
        }
    }

    void run(TestStats &stats_, std::string_view name_, TestFunction func_)
    {
        ::probare::set_current_test(name_);
        uint64_t &warnings = ::probare::test_warnings();
        warnings = 0;

        PROBARE_MESSAGE("[RUNNING      ] {}", name_);
        try {
            func_();
        } catch (::probare::TestFailure) {
            stats_.warnings += warnings;
            stats_.error++;
            PROBARE_MESSAGE("[        ERROR] {} exited with error", name_);
            return;
        } catch (const std::exception &ex) {
            PROBARE_MESSAGE("[  EXCEPTION  ] {} exited with exception: {}",
                            name_, ex.what());
            stats_.warnings += warnings;
            stats_.error++;
            return;
        } catch (...) {
            PROBARE_MESSAGE("[  EXCEPTION  ] {} exited with unknown exception.",
                            name_);
            stats_.warnings += warnings;
            stats_.error++;
            return;
        }

        if (warnings) {
            stats_.warnings += warnings;
            PROBARE_MESSAGE("[   WARNING   ] {} finished with warnings", name_);
            return;
        }
        PROBARE_MESSAGE("[         DONE] {}", name_);
        stats_.success++;
    }
} // namespace
