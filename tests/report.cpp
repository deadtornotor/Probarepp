#include <probare>

#include <probare_core/report.hpp>

#include <chrono>

TEST(format_duration_decomposes_into_components)
{
    using namespace std::chrono_literals;

    ASSERT_STR_EQ("0ns", probare::format_duration(0ns));
    ASSERT_STR_EQ("42ns", probare::format_duration(42ns));
    ASSERT_STR_EQ("1µs 235ns", probare::format_duration(1235ns));
    ASSERT_STR_EQ("2s 300ns", probare::format_duration(2s + 300ns));
    ASSERT_STR_EQ("1m 30s 500ms", probare::format_duration(1min + 30s + 500ms));
    ASSERT_STR_EQ("1h 2m 3s", probare::format_duration(1h + 2min + 3s));
}