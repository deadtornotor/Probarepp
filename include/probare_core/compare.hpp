#pragma once

#include <source_location>
#include <string_view>

#include "failure.hpp"

namespace probare
{

    template <Failure TFail, typename TExpected, typename TActual>
    void check_eq(std::string_view label_, std::string_view expected_,
                  std::string_view actual_, TExpected e_, TActual a_,
                  std::source_location sl_ = std::source_location::current())
    {
        if (e_ == a_) {
            return;
        }
        TFail::fail("{} failed: '{}' == '{}' is false at {}:{}\n\tExpected: "
                    "'{}'\n\tActual: '{}'",
                    label_, expected_, actual_, sl_.file_name(), sl_.line(), e_,
                    a_);
    }

    template <Failure TFail, typename TExpected, typename TActual>
    void check_neq(std::string_view label_, std::string_view expected_,
                   std::string_view actual_, TExpected e_, TActual a_,
                   std::source_location sl_ = std::source_location::current())
    {
        if (e_ != a_) {
            return;
        }
        TFail::fail("{} failed: '{}' != '{}' is false at {}:{}\n\tExpected: "
                    "'{}'\n\tActual: '{}'",
                    label_, expected_, actual_, sl_.file_name(), sl_.line(), e_,
                    a_);
    }

    template <Failure TFail, typename TA, typename TB>
    void check_gt(std::string_view label_, std::string_view a_,
                  std::string_view b_, TA a_value_, TB b_value_,
                  std::source_location sl_ = std::source_location::current())
    {
        if (a_value_ > b_value_) {
            return;
        }
        TFail::fail("{} failed: '{}' > '{}' is false at {}:{}\n\ta: "
                    "'{}'\n\tb: '{}'",
                    label_, a_, b_, sl_.file_name(), sl_.line(), a_value_,
                    b_value_);
    }

    template <Failure TFail, typename TA, typename TB>
    void check_gt_eq(std::string_view label_, std::string_view a_,
                     std::string_view b_, TA a_value_, TB b_value_,
                     std::source_location sl_ = std::source_location::current())
    {
        if (a_value_ >= b_value_) {
            return;
        }
        TFail::fail("{} failed: '{}' >= '{}' is false at {}:{}\n\ta: "
                    "'{}'\n\tb: '{}'",
                    label_, a_, b_, sl_.file_name(), sl_.line(), a_value_,
                    b_value_);
    }

    template <Failure TFail, typename TA, typename TB>
    void check_lt(std::string_view label_, std::string_view a_,
                  std::string_view b_, TA a_value_, TB b_value_,
                  std::source_location sl_ = std::source_location::current())
    {
        if (a_value_ < b_value_) {
            return;
        }
        TFail::fail("{} failed: '{}' < '{}' is false at {}:{}\n\ta: "
                    "'{}'\n\tb: '{}'",
                    label_, a_, b_, sl_.file_name(), sl_.line(), a_value_,
                    b_value_);
    }

    template <Failure TFail, typename TA, typename TB>
    void check_lt_eq(std::string_view label_, std::string_view a_,
                     std::string_view b_, TA a_value_, TB b_value_,
                     std::source_location sl_ = std::source_location::current())
    {
        if (a_value_ <= b_value_) {
            return;
        }
        TFail::fail("{} failed: '{}' <= '{}' is false at {}:{}\n\ta: "
                    "'{}'\n\tb: '{}'",
                    label_, a_, b_, sl_.file_name(), sl_.line(), a_value_,
                    b_value_);
    }

} // namespace probare

#define PROBARE_CHECK_EQ(NAME, FAILURE, EXPECTED, ACTUAL)                      \
    ::probare::check_eq<FAILURE>(#NAME, #EXPECTED, #ACTUAL, EXPECTED, ACTUAL)

#define PROBARE_CHECK_NEQ(NAME, FAILURE, EXPECTED, ACTUAL)                     \
    ::probare::check_neq<FAILURE>(#NAME, #EXPECTED, #ACTUAL, EXPECTED, ACTUAL)

#define PROBARE_CHECK_GT(NAME, FAILURE, A, B)                                  \
    ::probare::check_gt<FAILURE>(#NAME, #A, #B, A, B)

#define PROBARE_CHECK_GT_EQ(NAME, FAILURE, A, B)                               \
    ::probare::check_gt_eq<FAILURE>(#NAME, #A, #B, A, B)

#define PROBARE_CHECK_LT(NAME, FAILURE, A, B)                                  \
    ::probare::check_lt<FAILURE>(#NAME, #A, #B, A, B)

#define PROBARE_CHECK_LT_EQ(NAME, FAILURE, A, B)                               \
    ::probare::check_lt_eq<FAILURE>(#NAME, #A, #B, A, B)
