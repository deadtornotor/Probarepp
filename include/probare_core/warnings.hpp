#pragma once

#include <cstdint>

namespace probare
{
    /*
     * Per-thread warning count for the currently running test
     */
    uint64_t &test_warnings();

} // namespace probare
