#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

namespace probare
{
    enum class TestStatus : uint8_t {
        NOT_RUN,
        PASSED,
        WARNED,
        FAILED,
    };

    struct TestStats {
        std::atomic_uint64_t success{};
        std::atomic_uint64_t warnings{};
        std::atomic_uint64_t error{};
    };

    struct TestResult {
        std::string file;
        std::string name;
        std::chrono::nanoseconds duration{};
        uint64_t warnings{};
        TestStatus status{};
    };

    struct TestSummary {
        TestStats stats;
        std::vector<TestResult> results;
        std::chrono::nanoseconds duration{};
    };
} // namespace probare
