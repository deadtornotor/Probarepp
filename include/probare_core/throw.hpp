#pragma once

#include "failure.hpp"
#include "scope.hpp"

#include <exception>
#include <source_location>
#include <string_view>

namespace probare
{
    template <typename TFail, typename TExpection, typename TStatement>
    void check_throw(std::string_view label_, std::string_view statement_,
                     std::string_view expection_, TStatement stmt_,
                     std::source_location sl_ = std::source_location::current())
    {
        bool caught{false};
        try {
            stmt_();
        } catch (const TExpection &) {
            caught = true;
        } catch (const TestFailure &) {
            std::rethrow_exception(std::current_exception());
        } catch (...) {
        }

        if (!caught) {
            TFail::fail("{} failed: '{}' should throw '{}' at {}:{}", label_,
                        statement_, expection_, sl_.line(), sl_.column());
        }
    }

    template <typename TFail, typename TStatement>
    void
    check_no_throw(std::string_view label_, std::string_view statement_,
                   TStatement stmt_,
                   std::source_location sl_ = std::source_location::current())
    {
        try {
            stmt_();
        } catch (const TestFailure &) {
            std::rethrow_exception(std::current_exception());
        } catch (...) {
            TFail::fail("{} failed: '{}' should not throw at {}:{}", label_,
                        statement_, sl_.line(), sl_.column());
        }
    }
} // namespace probare

#define PROBARE_CHECK_THROW(NAME, FAILURE, STATEMENT, EXCEPTION_TYPE)          \
    ::probare::check_throw<FAILURE, EXCEPTION_TYPE>(                           \
        #NAME, #STATEMENT, #EXCEPTION_TYPE, [&]() { STATEMENT; })

#define PROBARE_CHECK_NO_THROW(NAME, FAILURE, STATEMENT)                       \
    ::probare::check_no_throw<FAILURE>(#NAME, #STATEMENT, [&]() { STATEMENT; })
