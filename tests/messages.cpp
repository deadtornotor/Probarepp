#include <probare>

#include <iostream>
#include <sstream>

TEST_NO_PARALLEL(send_message_writes_formatted_to_stdout)
{
    // Verify stdout output message
    std::ostringstream captured;
    std::streambuf *const old = std::cout.rdbuf(captured.rdbuf());
    probare::send_message("value: {}", 42);
    std::cout.rdbuf(old);

    ASSERT_STR_EQ("value: 42\n", captured.str());
}

TEST_NO_PARALLEL(send_error_writes_formatted_to_stderr)
{
    // Verify stderr output message
    std::ostringstream captured;
    std::streambuf *const old = std::cerr.rdbuf(captured.rdbuf());
    probare::send_error("code: {}", 7);
    std::cerr.rdbuf(old);

    ASSERT_STR_EQ("code: 7\n", captured.str());
}
