#include "registry.hpp"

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
        const TestEntry entry{function_, serial_};
        test_map_internal().emplace(key, entry);
    }

} // namespace probare
