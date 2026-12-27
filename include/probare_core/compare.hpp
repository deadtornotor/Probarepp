#pragma once

#include "scope.hpp"

#define PROBARE_ASSERT_EQ(FAILURE, expected, actual)                           \
    PROBARE_SCOPE(const auto e = (expected); const auto a = (actual);          \
                  if (e != a) {                                                \
                      FAILURE("ASSERT_EQ failed: '{}' == '{}' at {}:{}\n"      \
                              "\tExpected: '{}'\n\tActual: '{}'",              \
                              #expected, #actual, __FILE__, __LINE__, e, a);   \
                  })

#define PROBARE_ASSERT_NEQ(FAILURE, expected, actual)                          \
    PROBARE_SCOPE(const auto e = (expected); const auto a = (actual);          \
                  if (e == a) {                                                \
                      FAILURE("ASSERT_NEQ failed: '{}' != '{}' at {}:{}\n"     \
                              "\tValues: '{}' | '{}'",                         \
                              #expected, #actual, __FILE__, __LINE__, e, a);   \
                  })

#define PROBARE_ASSERT_GT(FAILURE, a, b)                                       \
    PROBARE_SCOPE(const auto val_a = (a); const auto val_b = (b);              \
                  if (!((val_a) > (val_b))) {                                  \
                      FAILURE("ASSERT_GT failed: '{}' > '{}' at {}:{}\n"       \
                              "\ta: '{}'\n"                                    \
                              "\tb: '{}'",                                     \
                              #a, #b, __FILE__, __LINE__, val_a, val_b);       \
                  })

#define PROBARE_ASSERT_LT(FAILURE, a, b)                                       \
    PROBARE_SCOPE(const auto val_a = (a); const auto val_b = (b);              \
                  if (!((val_a) < (val_b))) {                                  \
                      FAILURE("ASSERT_LT failed: '{}' < '{}' at {}:{}\n"       \
                              "\ta: '{}'\n"                                    \
                              "\tb: '{}'",                                     \
                              #a, #b, __FILE__, __LINE__, val_a, val_b);       \
                  })

#define PROBARE_ASSERT_GT_EQ(FAILURE, a, b)                                    \
    PROBARE_SCOPE(const auto val_a = (a); const auto val_b = (b);              \
                  if (!((val_a) >= (val_b))) {                                 \
                      FAILURE("ASSERT_GT_EQ failed: '{}' >= '{}' at {}:{}\n"   \
                              "\ta: '{}'\n"                                    \
                              "\tb: '{}'",                                     \
                              #a, #b, __FILE__, __LINE__, val_a, val_b);       \
                  })

#define PROBARE_ASSERT_LT_EQ(FAILURE, a, b)                                    \
    PROBARE_SCOPE(const auto val_a = (a); const auto val_b = (b);              \
                  if (!((val_a) <= (val_b))) {                                 \
                      FAILURE("ASSERT_LT_EQ failed: '{}' <= '{}' at {}:{}\n"   \
                              "\ta: '{}'\n"                                    \
                              "\tb: '{}'",                                     \
                              #a, #b, __FILE__, __LINE__, val_a, val_b);       \
                  })
