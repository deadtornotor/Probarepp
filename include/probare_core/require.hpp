#pragma once

#include "compare.hpp"
#include "equal.hpp"
#include "throw.hpp"

#include "error.hpp"

/*
 * Equals
 */

#define REQUIRE_TRUE(condition)                                                \
    PROBARE_CHECK_TRUE(REQUIRE_TRUE, ::probare::Error, condition)
#define REQUIRE_FALSE(condition)                                               \
    PROBARE_CHECK_FALSE(REQUIRE_FALSE, ::probare::Error, condition)

#define REQUIRE_FLOAT_EQ(expected, actual, epsilon)                            \
    PROBARE_CHECK_FLOAT_EQ(REQUIRE_FLOAT_EQ, ::probare::Error, expected,       \
                           actual, epsilon)

#define REQUIRE_STR_EQ(expected, actual)                                       \
    PROBARE_CHECK_STR_EQ(REQUIRE_STR_EQ, ::probare::Error, expected, actual)
#define REQUIRE_MATCH(str, pattern)                                            \
    PROBARE_CHECK_MATCH(REQUIRE_MATCH, ::probare::Error, str, pattern)

/*
 * Logic
 */

#define REQUIRE_EQ(expected, actual)                                           \
    PROBARE_CHECK_EQ(REQUIRE_EQ, ::probare::Error, expected, actual)
#define REQUIRE_NEQ(expected, actual)                                          \
    PROBARE_CHECK_NEQ(REQUIRE_NEQ, ::probare::Error, expected, actual)
#define REQUIRE_GT(a, b) PROBARE_CHECK_GT(REQUIRE_GT, ::probare::Error, a, b)
#define REQUIRE_LT(a, b) PROBARE_CHECK_LT(REQUIRE_LT, ::probare::Error, a, b)

#define REQUIRE_GT_EQ(a, b)                                                    \
    PROBARE_CHECK_GT_EQ(REQUIRE_GT_EQ, ::probare::Error, a, b)
#define REQUIRE_LT_EQ(a, b)                                                    \
    PROBARE_CHECK_LT_EQ(REQUIRE_LT_EQ, ::probare::Error, a, b)

/*
 * Throws
 */
#define REQUIRE_THROW(statement, exception_type)                               \
    PROBARE_CHECK_THROW(REQUIRE_THROW, ::probare::Error, statement,            \
                        exception_type)
#define REQUIRE_NO_THROW(statement)                                            \
    PROBARE_CHECK_NO_THROW(REQUIRE_NO_THROW, ::probare::Error, statement)
