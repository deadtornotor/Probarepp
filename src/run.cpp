#include "run.hpp"

#include "failure.hpp"
#include "messages.hpp"
#include "registry.hpp"
#include "summary.hpp"
#include "tests.hpp"
#include "warn.hpp"

#include "_interrupt.hpp"

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <mutex>
#include <queue>
#include <stop_token>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using probare::TestEntry;
using probare::TestEntryKey;
using probare::TestFunction;
using probare::TestResult;
using probare::TestStatus;
using probare::TestSummary;

namespace
{
    using Entry = std::pair<TestEntryKey, TestEntry>;

    void run_tests_parallel(TestSummary &summary_,
                            const std::vector<TestEntryKey> &tests_,
                            size_t cores_, std::atomic<std::size_t> &executed_);
    void run_tests_serial(TestSummary &summary_,
                          const std::vector<TestEntryKey> &tests_,
                          std::atomic<std::size_t> &executed_);

} // namespace

namespace probare
{
    bool run_tests(TestSummary &summary_, const TestOptions &options_)
    {
        const std::vector<TestEntryKey> tests{
            probare::test_select(options_.filters, options_.skips,
                                 options_.shard_index, options_.shard_count)};

        std::atomic<std::size_t> executed{0};
        const InterruptGuard guard{};

        auto start_time = std::chrono::high_resolution_clock::now();

        if (options_.parallel_cores > 1) {
            run_tests_parallel(summary_, tests, options_.parallel_cores,
                               executed);
        } else {
            run_tests_serial(summary_, tests, executed);
        }
        auto end_time = std::chrono::high_resolution_clock::now();
        summary_.duration =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end_time -
                                                                 start_time);

        if (stop_requested() && executed.load() < tests.size()) {
            PROBARE_MESSAGE("[INTERRUPTED] ran {} of {} selected tests",
                            executed.load(), tests.size());
            return false;
        }

        return summary_.error == 0;
    }

} // namespace probare

namespace
{
    TestResult run(const std::string &file_, const std::string &name_,
                   TestFunction func_, std::atomic<std::size_t> &executed_);

    void update_stats(TestSummary &stats_, const TestResult &result_)
    {
        switch (result_.status) {
        case TestStatus::PASSED:
            stats_.success++;
            return;
        case TestStatus::FAILED:
            stats_.error++;
            [[fallthrough]];
        case TestStatus::WARNED:
            stats_.warnings += result_.warnings;
            return;
        case TestStatus::NOT_RUN:
            break;
        }

        return;
    }

    void run_tests_parallel(TestSummary &summary_,
                            const std::vector<TestEntryKey> &tests_,
                            size_t cores_, std::atomic<std::size_t> &executed_)
    {
        std::mutex parallel_mutex;
        std::queue<Entry> parallel_queue;
        std::vector<Entry> serial_tests;

        const auto test_entries{probare::tests(tests_)};
        for (size_t i{0}; i < tests_.size(); ++i) {
            const auto &key{tests_[i]};
            const auto &entry{test_entries[i]};

            if (entry.serial) {
                serial_tests.emplace_back(key, entry);
            } else {
                parallel_queue.emplace(key, entry);
            }
        }

        summary_.results.resize(tests_.size());
        std::atomic_size_t summary_index{};

        PROBARE_MESSAGE("Running serial tests...");
        // Run Serial tests
        for (const auto &entry : serial_tests) {
            if (::probare::stop_requested()) {
                break;
            }

            const TestResult result = run(entry.first.file, entry.first.name,
                                          entry.second.func, executed_);

            update_stats(summary_, result);
            summary_.results[summary_index++] = result;
        }

        if (::probare::stop_requested()) {
            return;
        }

        PROBARE_MESSAGE("Running parallel tests...");
        const auto worker_func = [&](std::stop_token stop_token_) {
            while (true) {
                if (stop_token_.stop_requested() ||
                    ::probare::stop_requested()) {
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
                const TestResult result =
                    run(entry.first.file, entry.first.name, entry.second.func,
                        executed_);

                update_stats(summary_, result);
                summary_.results[summary_index++] = result;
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

    void run_tests_serial(TestSummary &summary_,
                          const std::vector<TestEntryKey> &tests_,
                          std::atomic<std::size_t> &executed_)
    {
        const auto test_entries{probare::tests(tests_)};
        summary_.results.resize(tests_.size());

        for (size_t i{0}; i < tests_.size(); ++i) {
            if (::probare::stop_requested()) {
                break;
            }

            const auto &key{tests_[i]};
            const auto &entry{test_entries[i]};

            const TestResult result =
                run(key.file, key.name, entry.func, executed_);

            update_stats(summary_, result);
            summary_.results[i] = result;
        }
    }

    TestResult run(const std::string &file_, const std::string &name_,
                   TestFunction func_, std::atomic<std::size_t> &executed_)
    {
        TestResult result{file_, name_};

        ++executed_;
        ::probare::set_current_test(name_);
        uint64_t &warnings = ::probare::test_warnings();
        warnings = 0;

        PROBARE_MESSAGE("[RUNNING      ] {}", name_);

        auto start_time = std::chrono::high_resolution_clock::now();

        try {
            func_();
        } catch (::probare::TestFailure) {
            auto end_time = std::chrono::high_resolution_clock::now();
            result.duration =
                std::chrono::duration_cast<std::chrono::nanoseconds>(
                    end_time - start_time);

            result.warnings = warnings;
            result.status = TestStatus::FAILED;

            PROBARE_MESSAGE("[        ERROR] {} exited with error", name_);
            return result;
        } catch (const std::exception &ex) {
            auto end_time = std::chrono::high_resolution_clock::now();
            result.duration =
                std::chrono::duration_cast<std::chrono::nanoseconds>(
                    end_time - start_time);

            result.warnings = warnings;
            result.status = TestStatus::FAILED;

            PROBARE_MESSAGE("[  EXCEPTION  ] {} exited with exception: {}",
                            name_, ex.what());
            return result;
        } catch (...) {
            auto end_time = std::chrono::high_resolution_clock::now();
            result.duration =
                std::chrono::duration_cast<std::chrono::nanoseconds>(
                    end_time - start_time);

            result.warnings = warnings;
            result.status = TestStatus::FAILED;

            PROBARE_MESSAGE("[  EXCEPTION  ] {} exited with unknown exception.",
                            name_);
            return result;
        }
        auto end_time = std::chrono::high_resolution_clock::now();
        result.duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
            end_time - start_time);

        if (warnings) {
            result.warnings = warnings;
            result.status = TestStatus::WARNED;
            PROBARE_MESSAGE("[   WARNING   ] {} finished with warnings", name_);
            return result;
        }
        PROBARE_MESSAGE("[         DONE] {}", name_);
        result.status = TestStatus::PASSED;
        return result;
    }
} // namespace
