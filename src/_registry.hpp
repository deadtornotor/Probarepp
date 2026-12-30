#pragma once

#include "probare_core/registry.hpp"

#include <mutex>

namespace probare
{
    inline TestEntryMap &test_map_internal()
    {
        static TestEntryMap instance;
        return instance;
    }

    inline std::mutex &test_map_mutex()
    {
        static std::mutex instance;
        return instance;
    }

} // namespace probare
