#include <cstdint>
#include <probare>
#include <probare_core/run.hpp>

#include <chrono>
#include <iostream>
#include <ostream>

inline constexpr uint64_t expected_errors{15};
inline constexpr uint64_t expected_warnings{16};
inline constexpr uint64_t expected_success{10};

int main()
{
    // Start time
    auto start_time = std::chrono::high_resolution_clock::now();

    probare::TestStats stats;
    probare::run_tests(stats, true);

    // End time
    auto end_time = std::chrono::high_resolution_clock::now();

    // Duration in milliseconds
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    int exit_code{};

    if (stats.success != expected_success) {
        std::cout << "\n[ERROR]         Expected " << expected_success
                  << " tests to pass\n";
        std::cout << "[ERROR]         Passed " << stats.success << " tests\n";
        exit_code = -3;
    }
    if (stats.warnings != expected_warnings) {
        std::cout << "\n[ERROR]         Expected " << expected_warnings
                  << " warnings\n";
        std::cout << "[ERROR]         Had " << stats.warnings << " warnings\n";
        exit_code = -2;
    }
    if (stats.error != expected_errors) {
        std::cout << "\n[ERROR]         Expected " << expected_errors
                  << " fails to error\n";
        std::cout << "[ERROR]         " << stats.error << " tests error\n";
        exit_code = -1;
    }
    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS]  ---- " << stats.success << '\n';
    std::cout << "[WARNINGS] ---- " << stats.warnings << '\n';
    std::cout << "[ERRORS]   ---- " << stats.error << '\n';
    std::cout << "[DURATION] ---- " << duration.count() << " ms" << std::endl;

    return exit_code;
}

TEST(self_test_sample)
{
    // equal.hpp
    ASSERT_FLOAT_EQ(0.1 + 0.2, 0.3, 1e-9);
    ASSERT_STR_EQ("abc", std::string("abc"));
    ASSERT_MATCH("file_123.txt", "^file_\\d+\\.txt$");
    ASSERT_TRUE(true);
    ASSERT_FALSE(false);
    ASSERT_TRUE(!false);
    ASSERT_FALSE(!true);

    // logic.hpp
    ASSERT_EQ(5, 2 + 3);
    ASSERT_NEQ(5, 3 + 3);

    // throw.hpp
    ASSERT_THROW(throw std::runtime_error("oops"), std::runtime_error);
    ASSERT_NO_THROW(int x = 42; (void)x;);
}
