#pragma once

#include <mutex>
#include <probare_core/registry.hpp>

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
