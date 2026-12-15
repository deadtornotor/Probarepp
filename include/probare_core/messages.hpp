#pragma once

#include <format>
#include <mutex>
#include <string>
#include <utility>

namespace probare
{
    std::mutex &message_mutex();

    void send_message(const std::string &message_);

    template <class... Args>
        requires(sizeof...(Args) >= 1)
    void send_message(std::format_string<Args...> fmt_, Args &&...args_)
    {
        send_message(std::format(fmt_, std::forward<Args>(args_)...));
    }

    void send_error(const std::string &message_);

    template <class... Args>
        requires(sizeof...(Args) >= 1)
    void send_error(std::format_string<Args...> fmt_, Args &&...args_)
    {
        send_error(std::format(fmt_, std::forward<Args>(args_)...));
    }
} // namespace probare

#define PROBARE_MESSAGE(...) ::probare::send_message(__VA_ARGS__)

#define PROBARE_MESSAGE_ERROR(...) ::probare::send_message(__VA_ARGS__)
