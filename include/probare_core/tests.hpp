#pragma once

#include "registry.hpp"

#include <format>
#include <source_location>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

namespace probare
{
    template <typename... TArgs, typename TRange>
    bool bind_parameterized(
        const char *test_name_, const char *provider_name_,
        void (*func_)(TArgs...), const TRange &values_, bool serial_,
        std::source_location sl_ = std::source_location::current())
    {
        using TValue = TRange::value_type;
        static_assert(
            std::is_same_v<TValue, std::tuple<TArgs...>>,
            "PARAM_PROVIDER element type does not match PARAM_TEST parameters");
        size_t index{};
        for (const TValue &value : values_) {
            const std::string instance{
                std::format("{}/{}[{}]", test_name_, provider_name_, index)};
            TestRegister(
                instance.c_str(),
                [func_, value]() { std::apply(func_, value); }, serial_, sl_);
            ++index;
        }
        return true;
    }

    void set_current_test(std::string_view name_);
    void set_current_test(const std::string &name_);
    const std::string &current_test();
} // namespace probare

#define TEST(name)                                                             \
    void name();                                                               \
    static const ::probare::TestRegister probare_register_##name{#name, &name, \
                                                                 false};       \
    void name()

#define TEST_SERIAL(name)                                                      \
    void name();                                                               \
    static const ::probare::TestRegister probare_register_##name{#name, &name, \
                                                                 true};        \
    void name()

#define PARAM_TEST(name, ...) void name(__VA_ARGS__)

#define PARAM_PROVIDER(name, ...) std::vector<std::tuple<__VA_ARGS__>> name()

#define PARAM_BIND(test, provider)                                             \
    static const bool probare_bind_##test__##provider                          \
    {                                                                          \
        ::probare::bind_parameterized(#test, #provider, &test, provider(),     \
                                      false)                                   \
    }

#define PARAM_BIND_SERIAL(test, provider)                                      \
    static const bool probare_bind_##test__##provider                          \
    {                                                                          \
        ::probare::bind_parameterized(#test, #provider, &test, provider(),     \
                                      true)                                    \
    }
