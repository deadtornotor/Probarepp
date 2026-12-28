#pragma once

#include <atomic>
#include <cstdint>
#include <string>
#include <thread>
#include <vector>

namespace probare
{
    struct TestStats {
        std::atomic_uint64_t success{};
        std::atomic_uint64_t warnings{};
        std::atomic_uint64_t error{};
    };

    struct TestOptions {
        std::vector<std::string> filters{};
        std::vector<std::string> skips{};
        uint32_t shard_index{0}, shard_count{0};
        uint32_t parallel_cores{std::thread::hardware_concurrency()};
    };

    enum class ExitCode {
        OK,
        UNKNOWN_FLAG,
        BAD_ARGUMENT,
        WARNINGS,
        ERRORS,
        INTERRUPTED,
    };

    bool run_tests(TestStats &stats_, const TestOptions &options_);

    inline bool run_tests(TestStats &stats_, unsigned int parallel_)
    {
        TestOptions options{};
        if (!parallel_) {
            options.parallel_cores = 0;
        }
        return run_tests(stats_, options);
    }

} // namespace probare
