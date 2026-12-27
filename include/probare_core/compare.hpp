#pragma once

#include "scope.hpp"

#define PROBARE_ASSERT_EQ(NAME, FAILURE, EXPECTED, ACTUAL)                     \
    PROBARE_SCOPE(const auto e{EXPECTED}; const auto a{ACTUAL}; if (e != a) {  \
        FAILURE(#NAME " failed: '" #EXPECTED "' != '" #ACTUAL                  \
                      "' is false at {}:{}\n"                                  \
                      "\tExpected: '{}'\n\tActual: '{}'",                      \
                __FILE__, __LINE__, e, a);                                     \
    })

#define PROBARE_ASSERT_NEQ(NAME, FAILURE, EXPECTED, ACTUAL)                    \
    PROBARE_SCOPE(const auto e{EXPECTED}; const auto a{ACTUAL}; if (e == a) {  \
        FAILURE(#NAME " failed: '" #EXPECTED "' == '" #ACTUAL                  \
                      "' is false at {}:{}\n"                                  \
                      "\tValues: '{}' | '{}'",                                 \
                __FILE__, __LINE__, e, a);                                     \
    })

#define PROBARE_ASSERT_GT(NAME, FAILURE, A, B)                                 \
    PROBARE_SCOPE(                                                             \
        const auto val_a{A}; const auto val_b{B}; if (!((val_a) > (val_b))) {  \
            FAILURE(#NAME " failed: '" #A "' > '" #B "' is false at {}:{}\n"   \
                          "\ta: '{}'\n"                                        \
                          "\tb: '{}'",                                         \
                    __FILE__, __LINE__, val_a, val_b);                         \
        })

#define PROBARE_ASSERT_LT(NAME, FAILURE, A, B)                                 \
    PROBARE_SCOPE(                                                             \
        const auto val_a{A}; const auto val_b{B}; if (!((val_a) < (val_b))) {  \
            FAILURE(#NAME " failed: '" #A "' < '" #B "' is false at {}:{}\n"   \
                          "\ta: '{}'\n"                                        \
                          "\tb: '{}'",                                         \
                    __FILE__, __LINE__, val_a, val_b);                         \
        })

#define PROBARE_ASSERT_GT_EQ(NAME, FAILURE, A, B)                              \
    PROBARE_SCOPE(                                                             \
        const auto val_a{A}; const auto val_b{B}; if (!((val_a) >= (val_b))) { \
            FAILURE(#NAME " failed: '" #A "' >= '" #B "' is false at {}:{}\n"  \
                          "\ta: '{}'\n"                                        \
                          "\tb: '{}'",                                         \
                    __FILE__, __LINE__, val_a, val_b);                         \
        })

#define PROBARE_ASSERT_LT_EQ(NAME, FAILURE, A, B)                              \
    PROBARE_SCOPE(                                                             \
        const auto val_a{A}; const auto val_b{B}; if (!((val_a) <= (val_b))) { \
            FAILURE(#NAME " failed: '" #A "' <= '" #B "' is false at {}:{}\n"  \
                          "\ta: '{}'\n"                                        \
                          "\tb: '{}'",                                         \
                    __FILE__, __LINE__, val_a, val_b);                         \
        })
