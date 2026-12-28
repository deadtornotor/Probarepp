#pragma once

#include "compare.hpp"
#include "equal.hpp"
#include "throw.hpp"

#include "warn.hpp"

/*
 * Equals
 */

#define ASSERT_TRUE(condition)                                                 \
    PROBARE_CHECK_TRUE(ASSERT_TRUE, ::probare::Warn, condition)
#define ASSERT_FALSE(condition)                                                \
    PROBARE_CHECK_FALSE(ASSERT_FALSE, ::probare::Warn, condition)

#define ASSERT_FLOAT_EQ(expected, actual, epsilon)                             \
    PROBARE_CHECK_FLOAT_EQ(ASSERT_FLOAT_EQ, ::probare::Warn, expected, actual, \
                           epsilon)

#define ASSERT_STR_EQ(expected, actual)                                        \
    PROBARE_CHECK_STR_EQ(ASSERT_STR_EQ, ::probare::Warn, expected, actual)
#define ASSERT_MATCH(str, pattern)                                             \
    PROBARE_CHECK_MATCH(ASSERT_MATCH, ::probare::Warn, str, pattern)

/*
 * Logic
 */

#define ASSERT_EQ(expected, actual)                                            \
    PROBARE_CHECK_EQ(ASSERT_EQ, ::probare::Warn, expected, actual)
#define ASSERT_NEQ(expected, actual)                                           \
    PROBARE_CHECK_NEQ(ASSERT_NEQ, ::probare::Warn, expected, actual)
#define ASSERT_GT(a, b) PROBARE_CHECK_GT(ASSERT_GT, ::probare::Warn, a, b)
#define ASSERT_LT(a, b) PROBARE_CHECK_LT(ASSERT_LT, ::probare::Warn, a, b)

#define ASSERT_GT_EQ(a, b)                                                     \
    PROBARE_CHECK_GT_EQ(ASSERT_GT_EQ, ::probare::Warn, a, b)
#define ASSERT_LT_EQ(a, b)                                                     \
    PROBARE_CHECK_LT_EQ(ASSERT_LT_EQ, ::probare::Warn, a, b)

/*
 * Throws
 */
#define ASSERT_THROW(statement, exception_type)                                \
    PROBARE_CHECK_THROW(ASSERT_THROW, ::probare::Warn, statement,              \
                        exception_type)
#define ASSERT_NO_THROW(statement)                                             \
    PROBARE_CHECK_NO_THROW(ASSERT_NO_THROW, ::probare::Warn, statement)
