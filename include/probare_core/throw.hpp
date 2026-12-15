#pragma once

#define PROBARE_ASSERT_THROW(FAILURE, statement, exception_type)               \
    PROBARE_SCOPE(                                                             \
        bool caught = false;                                                   \
        try { statement; } catch (const exception_type &) {                    \
            caught = true;                                                     \
        } catch (...) {} if (!caught) {                                        \
            FAILURE("ASSERT_THROW failed: '{}' should throw '{}' at {}:{}",    \
                    #statement, #exception_type, __FILE__, __LINE__);          \
        })

#define PROBARE_ASSERT_NO_THROW(FAILURE, statement)                            \
    PROBARE_SCOPE(                                                             \
        try { statement; } catch (...) {                                       \
            FAILURE("ASSERT_NO_THROW failed: '{}' should not throw at {}:{}",  \
                    #statement, __FILE__, __LINE__);                           \
        })
