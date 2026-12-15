// currently empty, should contain main function eventually

#include "probare_core/run.hpp"

#include <chrono>
#include <iostream>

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

    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS ] " << stats.success << '\n';
    std::cout << "[WARNINGS] " << stats.warnings << '\n';
    std::cout << "[ERRORS  ] " << stats.error << '\n';
    std::cout << "[DURATION] " << duration.count() << " ms" << std::endl;
    int exit = stats.error ? -1 : (stats.warnings ? -2 : 0);
    return exit;
}
