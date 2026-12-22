#pragma once

#include <atomic>
#include <cstddef>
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
        size_t shard_index{0}, shard_count{0};
        unsigned int parallel_cores{std::thread::hardware_concurrency()};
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
