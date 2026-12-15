#include "registry.hpp"

#include "messages.hpp"

#include <cstdlib>
#include <format>
#include <stdexcept>

using namespace probare;

namespace
{
    TestEntryMap &test_map_internal()
    {
        static TestEntryMap instance;
        return instance;
    }
} // namespace

namespace probare
{
    const TestEntryMap &test_map()
    {
        return test_map_internal();
    }

    void add_test(const char *filename_, const char *name_,
                  TestFunction function_, bool serial_)
    {
        const TestEntryKey key{filename_, name_};
        TestEntryMap &map = test_map_internal();
        if (map.contains(key)) {
            const std::string message{std::format(
                "{} ({}) signature already registered", name_, filename_)};
            PROBARE_MESSAGE_ERROR(message);
            throw std::runtime_error(message);
        }

        const TestEntry entry{function_, serial_};
        map.emplace(key, entry);
    }

} // namespace probare
