#include "probare_core/assert.hpp"
#include <probare>

#include <stdexcept>

TEST(registry_duplicate_add_test_throws)
{
    // Verifies registry behaviour: registering a test signature that already
    // exists (same file + name) is rejected with a std::runtime_error
    const auto &map = probare::test_map();
    REQUIRE_FALSE(map.empty());

    const auto entry_it = map.begin();
    const std::string file{entry_it->first.file};
    const std::string name{entry_it->first.name};
    const std::size_t size_before = map.size();

    ASSERT_THROW(probare::add_test(file.c_str(), name.c_str(),
                                   entry_it->second.func,
                                   entry_it->second.serial),
                 std::runtime_error);

    // The rejected registration must not have modified the registry.
    ASSERT_EQ(size_before, probare::test_map().size());
}
