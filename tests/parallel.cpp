#include <probare>

TEST(parallel_registration_verification)
{
    bool found = false;

    for (const auto &[key, entry] : probare::test_map()) {
        if (!entry.serial) {
            if (key.name == "parallel_registration_verification") {
                found = true;
            }
        }
    }

    REQUIRE_TRUE(found);
}
