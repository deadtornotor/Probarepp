#pragma once

#include "debug.hpp"
#include "failure.hpp"
#include "messages.hpp"

namespace probare
{
    struct Error {
        static void fail(const std::string &message_)
        {
            send_message("Error: {}", message_);
            PROBARE_DEBUG_BREAK();
            throw TestFailure{};
        }

        template <class... Args>
            requires(sizeof...(Args) >= 1)
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            send_message("Error: {}",
                         std::format(fmt_, std::forward<Args>(args_)...));
            PROBARE_DEBUG_BREAK();
            throw TestFailure{};
        }
    };
} // namespace probare

#define PROBARE_ERROR(...) ::probare::Error::fail(__VA_ARGS__)
