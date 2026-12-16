#pragma once

#include "scope.hpp"

#include <cmath>
#include <regex>
#include <string>

#define PROBARE_ASSERT_TRUE(FAILURE, condition)                                \
    PROBARE_SCOPE(if (!(condition)) {                                          \
        FAILURE("ASSERT_TRUE failed: '{}' at {}:{}", #condition, __FILE__,     \
                __LINE__);                                                     \
    })

#define PROBARE_ASSERT_FALSE(FAILURE, condition)                               \
    PROBARE_SCOPE(if ((condition)) {                                           \
        FAILURE("ASSERT_FALSE failed: '{}' at {}:{}", #condition, __FILE__,    \
                __LINE__);                                                     \
    })

#define PROBARE_ASSERT_FLOAT_EQ(FAILURE, expected, actual, epsilon)            \
    PROBARE_SCOPE(                                                             \
        double e = (expected); double a = (actual);                            \
        double diff = std::fabs(e - a);                                        \
        if (!(e == a) && !(diff <= (epsilon))) {                               \
            FAILURE("ASSERT_FLOAT_EQ failed: | '{}' - '{}' < '{}' at {}:{}\n"  \
                    "\tExpected: '{}'\n\tActual: '{}'\n\tDiff: '{}' ",         \
                    #expected, #actual, #epsilon, __FILE__, __LINE__, e, a,    \
                    diff);                                                     \
        })

#define PROBARE_ASSERT_STR_EQ(FAILURE, expected, actual)                       \
    PROBARE_SCOPE(std::string e = (expected); std::string a = (actual);        \
                  if (e != a) {                                                \
                      FAILURE("ASSERT_STR_EQ failed: '{}' == '{}' at {}:{}\n"  \
                              "\tExpected: '{}'\n\tActual: '{}'",              \
                              #expected, #actual, __FILE__, __LINE__, e, a);   \
                  })

#define PROBARE_ASSERT_MATCH(FAILURE, str, pattern)                            \
    PROBARE_SCOPE(std::string s = (str); std::regex r(pattern);                \
                  if (!std::regex_match(s, r)) {                               \
                      FAILURE("ASSERT_MATCH failed: '{}' does not "            \
                              "match regex '{}' at {}:{}",                     \
                              s, #pattern, __FILE__, __LINE__);                \
                  })
