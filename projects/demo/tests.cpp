#include <probare>

#include <string>

TEST(demo_arithmetic)
{
    ASSERT_EQ(2 + 2, 4);
}

TEST(demo_string)
{
    ASSERT_STR_EQ("hello", std::string("hello"));
}

TEST(demo_main)
{
    ASSERT_TRUE(true);
}
