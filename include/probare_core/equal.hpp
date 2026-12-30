#pragma once

#include <cmath>
#include <mutex>
#include <regex>
#include <source_location>
#include <string>

#include "failure.hpp"

namespace probare
{
    template <Failure TFail, typename TCondition>
    void check_true(std::string_view label_, std::string_view condition_,
                    TCondition c_,
                    std::source_location sl_ = std::source_location::current())
    {
        if (c_) {
            return;
        }
        TFail::fail("{} failed: '{}' is false at {}:{}", label_, condition_,
                    sl_.file_name(), sl_.line());
    }

    template <Failure TFail, typename TCondition>
    void check_false(std::string_view label_, std::string_view condition_,
                     TCondition c_,
                     std::source_location sl_ = std::source_location::current())
    {
        if (!c_) {
            return;
        }
        TFail::fail("{} failed: '{}' is true at {}:{}", label_, condition_,
                    sl_.file_name(), sl_.line());
    }

    template <Failure TFail, typename TExpected, typename TActual,
              typename TEpsilon>
    void
    check_float_eq(std::string_view label_, std::string_view expected_,
                   std::string_view actual_, std::string_view epsilon_,
                   TExpected e_, TActual a_, TEpsilon eps_,
                   std::source_location sl_ = std::source_location::current())
    {
        const double diff{
            std::fabs(static_cast<double>(e_) - static_cast<double>(a_))};
        if (e_ == a_) {
            return;
        } else if (diff <= eps_) {
            return;
        }

        TFail::fail("{} failed: '{}' - '{}' <= '{}' at {}:{}\n\tExpected: "
                    "'{}'\n\tActual: '{}'\n\tEpsilon: '{}'\n\tDiff: '{}'",
                    label_, expected_, actual_, epsilon_, sl_.file_name(),
                    sl_.line(), e_, a_, eps_, diff);
    }

    template <Failure TFail>
    void
    check_string_eq(std::string_view label_, std::string_view expected_,
                    std::string_view actual_, std::string_view e_,
                    std::string_view a_,
                    std::source_location sl_ = std::source_location::current())
    {
        if (e_ == a_) {
            return;
        }
        TFail::fail("{} failed: '{}' == '{}' is false at "
                    "{}:{}\n\tExpected: '{}'\n\tActual: '{}'",
                    label_, expected_, actual_, sl_.file_name(), sl_.line(), e_,
                    a_);
    }

    template <Failure TFail, typename TPattern>
    void check_match(std::string_view label_, std::string_view pattern_,
                     const std::string &str_, const TPattern &p_,
                     std::source_location sl_ = std::source_location::current())
    {
        /*regex has issues in parallel from the std*/
        static std::mutex regex_mutex;
        std::scoped_lock lock{regex_mutex};

        const std::regex r{p_};
        if (std::regex_match(str_, r)) {
            return;
        }
        TFail::fail("{} failed: '{}' does not match pattern '{}' at "
                    "{}:{}",
                    label_, str_, pattern_, sl_.file_name(), sl_.line());
    }
} // namespace probare

#define PROBARE_CHECK_TRUE(NAME, FAILURE, CONDITION)                           \
    ::probare::check_true<FAILURE>(#NAME, #CONDITION, CONDITION)

#define PROBARE_CHECK_FALSE(NAME, FAILURE, CONDITION)                          \
    ::probare::check_false<FAILURE>(#NAME, #CONDITION, CONDITION)

#define PROBARE_CHECK_FLOAT_EQ(NAME, FAILURE, EXPECTED, ACTUAL, EPSILON)       \
    ::probare::check_float_eq<FAILURE>(#NAME, #EXPECTED, #ACTUAL, #EPSILON,    \
                                       EXPECTED, ACTUAL, EPSILON)

#define PROBARE_CHECK_STR_EQ(NAME, FAILURE, EXPECTED, ACTUAL)                  \
    ::probare::check_string_eq<FAILURE>(#NAME, #EXPECTED, #ACTUAL, EXPECTED,   \
                                        ACTUAL)

#define PROBARE_CHECK_MATCH(NAME, FAILURE, STR, PATTERN)                       \
    ::probare::check_match<FAILURE>(#NAME, #PATTERN, STR, PATTERN)
