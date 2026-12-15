#pragma once

#include "scope.hpp"

#define PROBARE_ASSERT_EQ(FAILURE, expected, actual)                           \
    PROBARE_SCOPE(auto e = (expected); auto a = (actual); if (e != a) {        \
        FAILURE("ASSERT_EQ failed: '{}' == '{}' at {}:{}\n"                    \
                "\tExpected: '{}'\n\tActual: '{}'",                            \
                #expected, #actual, __FILE__, __LINE__, e, a);                 \
    })

#define PROBARE_ASSERT_NEQ(FAILURE, expected, actual)                          \
    PROBARE_SCOPE(auto e = (expected); auto a = (actual); if (e == a) {        \
        FAILURE("ASSERT_NEQ failed: '{}' != '{}' at {}:{}\n"                   \
                "\tValues: '{}' | '{}'",                                       \
                #expected, #actual, __FILE__, __LINE__, e, a);                 \
    })

#define PROBARE_ASSERT_GT(FAILURE, a, b)                                       \
    PROBARE_SCOPE(if (!((a) > (b))) {                                          \
        FAILURE("ASSERT_GT failed: '{}' > '{}' at {}:{}\n"                     \
                "\ta: '{}'\n"                                                  \
                "\tb: '{}'",                                                   \
                #a, #b, __FILE__, __LINE__, a, b);                             \
    })

#define PROBARE_ASSERT_LT(FAILURE, a, b)                                       \
    PROBARE_SCOPE(if (!((a) < (b))) {                                          \
        FAILURE("ASSERT_LT failed: '{}' < '{}' at {}:{}\n"                     \
                "\ta: '{}'\n"                                                  \
                "\tb: '{}'",                                                   \
                #a, #b, __FILE__, __LINE__, a, b);                             \
    })

#define PROBARE_ASSERT_GT_EQ(FAILURE, a, b)                                    \
    PROBARE_SCOPE(if (!((a) >= (b))) {                                         \
        FAILURE("ASSERT_GT_EQ failed: '{}' >= '{}' at {}:{}\n"                 \
                "\ta: '{}'\n"                                                  \
                "\tb: '{}'",                                                   \
                #a, #b, __FILE__, __LINE__, a, b);                             \
    })

#define PROBARE_ASSERT_LT_EQ(FAILURE, a, b)                                    \
    PROBARE_SCOPE(if (!((a) <= (b))) {                                         \
        FAILURE("ASSERT_LT_EQ failed: '{}' <= '{}' at {}:{}\n"                 \
                "\ta: '{}'\n"                                                  \
                "\tb: '{}'",                                                   \
                #a, #b, __FILE__, __LINE__, a, b);                             \
    })
