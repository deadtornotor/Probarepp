#pragma once

#include "compare.hpp"
#include "equal.hpp"
#include "throw.hpp"

#include "debug.hpp"
#include "messages.hpp"
#include "warnings.hpp"

#define PROBARE_WARNING(...)                                                   \
    PROBARE_SCOPE(::probare::test_warnings()++;                                \
                  PROBARE_MESSAGE("Warning: " __VA_ARGS__);                    \
                  PROBARE_DEBUG_BREAK();)

/*
 * Equals
 */

#define ASSERT_TRUE(condition)                                                 \
    PROBARE_ASSERT_TRUE(ASSERT_TRUE, PROBARE_WARNING, condition)
#define ASSERT_FALSE(condition)                                                \
    PROBARE_ASSERT_FALSE(ASSERT_FALSE, PROBARE_WARNING, condition)

#define ASSERT_FLOAT_EQ(expected, actual, epsilon)                             \
    PROBARE_ASSERT_FLOAT_EQ(ASSERT_FLOAT_EQ, PROBARE_WARNING, expected,        \
                            actual, epsilon)

#define ASSERT_STR_EQ(expected, actual)                                        \
    PROBARE_ASSERT_STR_EQ(ASSERT_STR_EQ, PROBARE_WARNING, expected, actual)
#define ASSERT_MATCH(str, pattern)                                             \
    PROBARE_ASSERT_MATCH(ASSERT_MATCH, PROBARE_WARNING, str, pattern)

/*
 * Logic
 */

#define ASSERT_EQ(expected, actual)                                            \
    PROBARE_ASSERT_EQ(ASSERT_EQ, PROBARE_WARNING, expected, actual)
#define ASSERT_NEQ(expected, actual)                                           \
    PROBARE_ASSERT_NEQ(ASSERT_NEQ, PROBARE_WARNING, expected, actual)
#define ASSERT_GT(a, b) PROBARE_ASSERT_GT(ASSERT_GT, PROBARE_WARNING, a, b)
#define ASSERT_LT(a, b) PROBARE_ASSERT_LT(ASSERT_LT, PROBARE_WARNING, a, b)

#define ASSERT_GT_EQ(a, b)                                                     \
    PROBARE_ASSERT_GT_EQ(ASSERT_GT_EQ, PROBARE_WARNING, a, b)
#define ASSERT_LT_EQ(a, b)                                                     \
    PROBARE_ASSERT_LT_EQ(ASSERT_LT_EQ, PROBARE_WARNING, a, b)

/*
 * Throws
 */
#define ASSERT_THROW(statement, exception_type)                                \
    PROBARE_ASSERT_THROW(ASSERT_THROW, PROBARE_WARNING, statement,             \
                         exception_type)
#define ASSERT_NO_THROW(statement)                                             \
    PROBARE_ASSERT_NO_THROW(ASSERT_NO_THROW, PROBARE_WARNING, statement)
