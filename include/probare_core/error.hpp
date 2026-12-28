#pragma once

#include "debug.hpp"
#include "failure.hpp"
#include "messages.hpp"

namespace probare
{
    struct Error {
        static void fail()
        {
            PROBARE_DEBUG_BREAK();
            throw TestFailure{};
        }

        template <class... Args>
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            send_error("Error: {}",
                       std::format(fmt_, std::forward<Args>(args_)...));
            fail();
        }
    };

    static_assert(Failure<Error>);
} // namespace probare

#define PROBARE_ERROR(...) ::probare::Error::fail(__VA_ARGS__)
