#pragma once

#include <cstdint>
#include <string>

#include "debug.hpp"
#include "messages.hpp"

namespace probare
{
    struct Warn {
        static void fail(const std::string &message_)
        {
            ++test_warnings();
            send_message("Warning: {}", message_);
            PROBARE_DEBUG_BREAK();
        }

        template <class... Args>
            requires(sizeof...(Args) >= 1)
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            ++test_warnings();
            send_message("Warning: {}",
                         std::format(fmt_, std::forward<Args>(args_)...));
            PROBARE_DEBUG_BREAK();
        }

        /*
         * Per-thread warning count for the currently running test
         */
        static uint64_t &test_warnings();
    };

    inline uint64_t &test_warnings()
    {
        return Warn::test_warnings();
    }
} // namespace probare

#define PROBARE_WARNING(...) ::probare::Warn::fail(__VA_ARGS__)
