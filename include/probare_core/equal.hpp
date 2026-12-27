#pragma once

#include "scope.hpp"

#include <cmath>
#include <regex>
#include <string>

#define PROBARE_ASSERT_TRUE(NAME, FAILURE, CONDITION)                          \
    PROBARE_SCOPE(if (!(CONDITION)) {                                          \
        FAILURE(#NAME " failed: '" #CONDITION "' is false at {}:{}", __FILE__, \
                __LINE__);                                                     \
    })

#define PROBARE_ASSERT_FALSE(NAME, FAILURE, CONDITION)                         \
    PROBARE_SCOPE(if ((CONDITION)) {                                           \
        FAILURE(#NAME " failed: '" #CONDITION "' is true at {}:{}", __FILE__,  \
                __LINE__);                                                     \
    })

#define PROBARE_ASSERT_FLOAT_EQ(NAME, FAILURE, EXPECTED, ACTUAL, EPSILON)      \
    PROBARE_SCOPE(                                                             \
        double e{EXPECTED}; double a{ACTUAL}; double diff = std::fabs(e - a);  \
        if (!(e == a) && !(diff <= (EPSILON))) {                               \
            FAILURE(#NAME " failed: '" #EXPECTED "' - '" #ACTUAL               \
                          "' < '" #EPSILON "' at {}:{}\n"                      \
                          "\tExpected: '{}'\n\tActual: '{}'\n\tDiff: '{}' ",   \
                    __FILE__, __LINE__, e, a, diff);                           \
        })

#define PROBARE_ASSERT_STR_EQ(NAME, FAILURE, EXPECTED, ACTUAL)                 \
    PROBARE_SCOPE(const std::string e{EXPECTED}; const std::string a{ACTUAL};  \
                  if (e != a) {                                                \
                      FAILURE(#NAME " failed: '" #EXPECTED "' == '" #ACTUAL    \
                                    "' at {}:{}\n"                             \
                                    "\tExpected: '{}'\n\tActual: '{}'",        \
                              __FILE__, __LINE__, e, a);                       \
                  })

#define PROBARE_ASSERT_MATCH(NAME, FAILURE, STR, PATTERN)                      \
    PROBARE_SCOPE(const std::string s{STR}; const std::regex r{PATTERN};       \
                  if (!std::regex_match(s, r)) {                               \
                      FAILURE(#NAME " failed: '{}' does not "                  \
                                    "match pattern '" #PATTERN "' at {}:{}",   \
                              s, __FILE__, __LINE__);                          \
                  })
