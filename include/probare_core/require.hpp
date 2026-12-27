#pragma once

#include "compare.hpp"
#include "equal.hpp"
#include "throw.hpp"

#include "debug.hpp"
#include "messages.hpp"

#define PROBARE_ERROR(...)                                                     \
    PROBARE_SCOPE(PROBARE_MESSAGE_ERROR("Error: " __VA_ARGS__);                \
                  PROBARE_DEBUG_BREAK(); throw ::probare::TestFailure{};);

/*
 * Equals
 */

#define REQUIRE_TRUE(condition)                                                \
    PROBARE_ASSERT_TRUE(REQUIRE_TRUE, PROBARE_ERROR, condition)
#define REQUIRE_FALSE(condition)                                               \
    PROBARE_ASSERT_FALSE(REQUIRE_FALSE, PROBARE_ERROR, condition)

#define REQUIRE_FLOAT_EQ(expected, actual, epsilon)                            \
    PROBARE_ASSERT_FLOAT_EQ(REQUIRE_FLOAT_EQ, PROBARE_ERROR, expected, actual, \
                            epsilon)

#define REQUIRE_STR_EQ(expected, actual)                                       \
    PROBARE_ASSERT_STR_EQ(REQUIRE_STR_EQ, PROBARE_ERROR, expected, actual)
#define REQUIRE_MATCH(str, pattern)                                            \
    PROBARE_ASSERT_MATCH(REQUIRE_MATCH, PROBARE_ERROR, str, pattern)

/*
 * Logic
 */

#define REQUIRE_EQ(expected, actual)                                           \
    PROBARE_ASSERT_EQ(REQUIRE_EQ, PROBARE_ERROR, expected, actual)
#define REQUIRE_NEQ(expected, actual)                                          \
    PROBARE_ASSERT_NEQ(REQUIRE_NEQ, PROBARE_ERROR, expected, actual)
#define REQUIRE_GT(a, b) PROBARE_ASSERT_GT(REQUIRE_GT, PROBARE_ERROR, a, b)
#define REQUIRE_LT(a, b) PROBARE_ASSERT_LT(REQUIRE_LT, PROBARE_ERROR, a, b)

#define REQUIRE_GT_EQ(a, b)                                                    \
    PROBARE_ASSERT_GT_EQ(REQUIRE_GT_EQ, PROBARE_ERROR, a, b)
#define REQUIRE_LT_EQ(a, b)                                                    \
    PROBARE_ASSERT_LT_EQ(REQUIRE_LT_EQ, PROBARE_ERROR, a, b)

/*
 * Throws
 */
#define REQUIRE_THROW(statement, exception_type)                               \
    PROBARE_ASSERT_THROW(REQUIRE_THROW, PROBARE_ERROR, statement,              \
                         exception_type)
#define REQUIRE_NO_THROW(statement)                                            \
    PROBARE_ASSERT_NO_THROW(REQUIRE_NO_THROW, PROBARE_ERROR, statement)
