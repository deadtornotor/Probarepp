#include "probare_core/registry.hpp"
#include <probare>

TEST_NO_PARALLEL(serial_registration_verification)
{
    bool found = false;

    for (const auto &[key, entry] : probare::test_map()) {
        if (entry.serial) {
            if (key.name == "serial_registration_verification") {
                found = true;
            }
        }
    }

    ASSERT_TRUE(found);
}
