#pragma once

#include <format>

namespace probare
{
    struct TestFailure {};

    template <typename T, typename... Args>
    concept FormattableFailure =
        requires(std::format_string<Args...> fmt_, Args &&...args_) {
            T::fail(fmt_, std::forward<Args>(args_)...);
        };

    template <typename T>
    concept Failure = requires { T::fail(); } && FormattableFailure<T>;
} // namespace probare
