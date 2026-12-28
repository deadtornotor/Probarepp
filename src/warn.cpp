#include "warn.hpp"

namespace
{
    thread_local uint64_t test_warnings_instance{};
}

namespace probare
{
    uint64_t &Warn::test_warnings()
    {
        return test_warnings_instance;
    }
} // namespace probare
