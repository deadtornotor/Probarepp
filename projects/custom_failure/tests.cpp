/*
 * Demonstrates custom failure types: any struct satisfying the
 * probare::Failure concept can drive the check templates and the
 * PROBARE_CHECK_* macros instead of probare::Warn / probare::Error.
 *
 * A Failure type must provide both overloads:
 *   static void fail();
 *   template <class... Args> static void fail(std::format_string<Args...>,
 * Args&&...);
 */

#include <probare>

#include <format>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    // Throwing failure: raises a dedicated exception type instead of
    // probare::TestFailure.
    struct DemoError {
        struct Error : std::runtime_error {
            using std::runtime_error::runtime_error;
        };

        [[noreturn]] static void fail() { throw Error{"demo check failed"}; }

        template <class... Args>
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            throw Error{std::format(fmt_, std::forward<Args>(args_)...)};
        }
    };

    static_assert(probare::Failure<DemoError>);

    // Collecting failure: records messages instead of failing the test.
    // Thread-local because test bodies may run in parallel.
    struct CollectingFailure {
        static std::vector<std::string> &messages()
        {
            static thread_local std::vector<std::string> msgs;
            return msgs;
        }

        static void fail() { messages().emplace_back("(no message)"); }

        template <class... Args>
        static void fail(std::format_string<Args...> fmt_, Args &&...args_)
        {
            messages().emplace_back(
                std::format(fmt_, std::forward<Args>(args_)...));
        }
    };

    static_assert(probare::Failure<CollectingFailure>);

} // namespace

#define DEMO_ERROR_EQ(expected, actual)                                        \
    PROBARE_CHECK_EQ(DEMO_ERROR_EQ, ::DemoError, expected, actual)

#define DEMO_ERROR_TRUE(condition)                                             \
    PROBARE_CHECK_TRUE(DEMO_ERROR_TRUE, ::DemoError, condition)

#define COLLECTING_FAILURE_EQ(expected, actual)                                \
    PROBARE_CHECK_EQ(COLLECTING_FAILURE_EQ, ::CollectingFailure, expected,     \
                     actual)

#define COLLECTING_FAILURE_TRUE(condition)                                     \
    PROBARE_CHECK_TRUE(COLLECTING_FAILURE_TRUE, ::CollectingFailure, condition)

TEST(custom_failure_throwing_type)
{
    // Passing checks never invoke the failure type.
    DEMO_ERROR_EQ(4, 2 + 2);
    DEMO_ERROR_TRUE(true);

    // Failing checks raise DemoError::Error, not probare::TestFailure.
    ASSERT_THROW(DEMO_ERROR_EQ(5, 2 + 2), DemoError::Error);
    ASSERT_THROW(DEMO_ERROR_EQ(1, 2), DemoError::Error);

    // The no-message overload is available for direct use.
    ASSERT_THROW(DemoError::fail(), DemoError::Error);
}

TEST(custom_failure_collecting_type)
{
    CollectingFailure::messages().clear();

    // Failing checks record a message instead of failing the test.
    COLLECTING_FAILURE_EQ(1, 2);
    COLLECTING_FAILURE_TRUE(false);
    // Passing check records nothing.
    COLLECTING_FAILURE_EQ(4, 2 + 2);

    const auto &messages{CollectingFailure::messages()};
    REQUIRE_EQ(messages.size(), 2u);
    ASSERT_TRUE(messages[0].starts_with("COLLECTING_FAILURE_EQ failed:"));
    ASSERT_TRUE(messages[1].starts_with("COLLECTING_FAILURE_TRUE failed:"));
    ASSERT_TRUE(messages[0].find("Expected: '1'") != std::string::npos);
    ASSERT_TRUE(messages[0].find("Actual: '2'") != std::string::npos);
}
