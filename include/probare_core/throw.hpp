#pragma once

#define ASSERT_THROW(statement, exception_type)                                \
    PROBARE_SCOPE(                                                             \
        bool caught = false;                                                   \
        try { statement; } catch (const exception_type &) {                    \
            caught = true;                                                     \
        } catch (...) {} if (!caught) {                                        \
            std::ostringstream oss;                                            \
            oss << "ASSERT_THROW failed: " #statement                          \
                   " should throw " #exception_type                            \
                << " at " << __FILE__ << ":" << __LINE__;                      \
            PROBARE_ERROR(oss)                                                 \
            PROBARE_FAILED                                                     \
        } else PROBARE_PASSED)

#define ASSERT_NO_THROW(statement)                                             \
    PROBARE_SCOPE(                                                             \
        try {                                                                  \
            statement;                                                         \
            PROBARE_PASSED                                                     \
        } catch (...) {                                                        \
            std::ostringstream oss;                                            \
            oss << "ASSERT_NO_THROW failed: " #statement " should not throw"   \
                << " at " << __FILE__ << ":" << __LINE__;                      \
            PROBARE_ERROR(oss)                                                 \
            PROBARE_FAILED                                                     \
        })
