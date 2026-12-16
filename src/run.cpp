#include "run.hpp"
#include "failure.hpp"
#include "messages.hpp"
#include "registry.hpp"

#include <cstdint>
#include <exception>
#include <mutex>
#include <queue>
#include <stop_token>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

using probare::TestEntryMap;
using probare::TestFailure;
using probare::TestFunction;
using probare::TestStats;

namespace
{
    struct Entry {
        std::string_view name;
        TestFunction func;
    };

    void run_tests_parallel(TestStats &stats_);
    void run_tests_serial(TestStats &stats_);
} // namespace

namespace probare
{
    bool run_tests(TestStats &stats_, bool parallel_)
    {
        if (parallel_) {
            run_tests_parallel(stats_);
        } else {
            run_tests_serial(stats_);
        }

        return stats_.error == 0;
    }
} // namespace probare

namespace
{
    void run(TestStats &stats_, std::string_view name_, TestFunction func_);

    void run_tests_parallel(TestStats &stats_)
    {
        std::mutex parallel_mutex;
        std::queue<Entry> parallel_queue;
        std::vector<Entry> serial_tests;

        const TestEntryMap &tests = probare::test_map();

        serial_tests.reserve(tests.size());

        for (const auto &[key, entry] : tests) {
            if (!entry.serial) {
                parallel_queue.push(Entry{key.name, entry.func});
            } else {
                serial_tests.emplace_back(key.name, entry.func);
            }
        }

        PROBARE_MESSAGE("Running serial tests...");
        // Run Serial tests
        for (const auto &entry : serial_tests) {
            run(stats_, entry.name, entry.func);
        }

        unsigned int worker_cores = std::thread::hardware_concurrency();
        if (worker_cores == 0)
            worker_cores = 4; // Fallback if unknown

        std::vector<std::jthread> workers;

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

        for (unsigned int i = 0; i < worker_cores; ++i) {
            workers.emplace_back(worker_func);
        }

        for (auto &t : workers) {
            if (t.joinable())
                t.join();
        }
    }

    void run_tests_serial(TestStats &stats_)
    {
        const TestEntryMap &tests = probare::test_map();
        for (const auto &[key, entry] : tests) {
            run(stats_, key.name, entry.func);
        }
    }

    void run(TestStats &stats_, std::string_view name_, TestFunction func_)
    {
        uint64_t warnings{};

        PROBARE_MESSAGE("[RUNNING      ] {}", name_);
        try {
            func_(warnings);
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
