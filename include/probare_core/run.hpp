#pragma once

#include <atomic>

namespace probare
{
    struct TestStats {
        std::atomic_uint64_t success;
        std::atomic_uint64_t warnings;
        std::atomic_uint64_t error;
    };

    bool run_tests(TestStats &stats_, bool parallel_);
} // namespace probare
