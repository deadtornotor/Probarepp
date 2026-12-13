// currently empty, should contain main function eventually

#include "probare"
#include <chrono>
#include <iostream>

int main()
{
    // Start time
    auto start_time = std::chrono::high_resolution_clock::now();

    int error_value = probare::run_tests(true);

    // End time
    auto end_time = std::chrono::high_resolution_clock::now();

    // Duration in milliseconds
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    std::cout << "Duration: " << duration.count() << " ms" << std::endl;

    return error_value;
}
