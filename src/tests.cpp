#include "tests.hpp"

namespace
{
    thread_local std::string current_test_instance{""};
}

namespace probare
{
    void set_current_test(std::string_view name_)
    {
        current_test_instance = name_;
    }
    void set_current_test(const std::string &name_)
    {
        current_test_instance = name_;
    }

    const std::string &current_test()
    {
        return current_test_instance;
    }
} // namespace probare
