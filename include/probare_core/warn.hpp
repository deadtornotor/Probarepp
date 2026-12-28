#pragma once

#include <cstdint>

#include "debug.hpp"
#include "failure.hpp"
#include "messages.hpp"

namespace probare
{
    struct Warn {
        static void fail()
        {
            ++test_warnings();
            PROBARE_DEBUG_BREAK();
        }

        template <class... Args>
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            send_message("Warning: {}",
                         std::format(fmt_, std::forward<Args>(args_)...));
            fail();
        }

        /*
         * Per-thread warning count for the currently running test
         */
        static uint64_t &test_warnings();
    };

    static_assert(Failure<Warn>);

    inline uint64_t &test_warnings()
    {
        return Warn::test_warnings();
    }

} // namespace probare

#define PROBARE_WARNING(...) ::probare::Warn::fail(__VA_ARGS__)
