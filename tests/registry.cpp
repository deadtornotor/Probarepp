#include "probare_core/registry.hpp"
#include "probare_core/assert.hpp"
#include <probare>

#include <stdexcept>

TEST(registry_duplicate_add_test_throws)
{
    // Verifies registry behaviour: registering a test signature that already
    // exists (same file + name) is rejected with a std::runtime_error
    REQUIRE_FALSE(probare::test_count() == 0);

    const auto entry = probare::test(1);
    const std::size_t size_before = probare::test_count();

    const std::string file{entry.first.file};
    const std::string name{entry.first.name};

    const auto func = entry.second.func;
    const auto serial = entry.second.serial;
    ASSERT_THROW(
        probare::TestRegister(file.c_str(), name.c_str(), func, serial),
        std::runtime_error);

    // The rejected registration must not have modified the registry.
    ASSERT_EQ(size_before, probare::test_count());
}
