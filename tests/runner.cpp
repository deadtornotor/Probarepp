#include <probare>

#include <stdexcept>

TEST(runner_catches_std_exception)
{
    // Verifies the runner's exception handling: run() catches exceptions thrown
    throw std::runtime_error("thrown from test body");
}

TEST(runner_catches_non_std_exception)
{
    // A type that does not derive from std::exception must still be caught
    // by the catch(...) block in run().
    throw 42;
}
