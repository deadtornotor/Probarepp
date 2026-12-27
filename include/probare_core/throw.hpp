#pragma once

#include "failure.hpp"
#include "scope.hpp"

#include <exception>

#define PROBARE_ASSERT_THROW(NAME, FAILURE, STATEMENT, EXCEPTION_TYPE)         \
    PROBARE_SCOPE(                                                             \
        bool caught = false;                                                   \
        try { STATEMENT; } catch (const EXCEPTION_TYPE &) {                    \
            caught = true;                                                     \
        } catch (const probare::TestFailure &) {                               \
            std::rethrow_exception(std::current_exception());                  \
        } catch (...) {} if (!caught) {                                        \
            FAILURE(#NAME " failed: '" #STATEMENT                              \
                          "' should throw '" #EXCEPTION_TYPE "' at {}:{}",     \
                    __FILE__, __LINE__);                                       \
        })

#define PROBARE_ASSERT_NO_THROW(NAME, FAILURE, STATEMENT)                      \
    PROBARE_SCOPE(                                                             \
        try { STATEMENT; } catch (const probare::TestFailure &) {              \
            std::rethrow_exception(std::current_exception());                  \
        } catch (...) {                                                        \
            FAILURE(#NAME " failed: '" #STATEMENT                              \
                          "' should not throw at {}:{}",                       \
                    __FILE__, __LINE__);                                       \
        })
