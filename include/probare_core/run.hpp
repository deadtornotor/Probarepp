#pragma once

#include <cstdint>
#include <string>
#include <thread>
#include <vector>

#include "summary.hpp"

namespace probare
{
    struct TestOptions {
        std::vector<std::string> filters{};
        std::vector<std::string> skips{};
        uint32_t shard_index{0}, shard_count{0};
        uint32_t parallel_cores{std::thread::hardware_concurrency()};
    };

    enum class ExitCode {
        OK = 0,
        UNKNOWN_FLAG,
        BAD_ARGUMENT,
        WARNINGS,
        ERRORS,
        INTERRUPTED,
        WRITE_FAILURE,

        COUNT,
    };

    bool run_tests(TestSummary &summary_, const TestOptions &options_);

    inline bool run_tests(TestSummary &summary_, bool parallel_)
    {
        TestOptions options{};
        if (!parallel_) {
            options.parallel_cores = 0;
        }
        return run_tests(summary_, options);
    }

    inline bool run_tests(TestSummary &summary_, unsigned int parallel_)
    {
        TestOptions options{};
        options.parallel_cores = parallel_;
        return run_tests(summary_, options);
    }

} // namespace probare
