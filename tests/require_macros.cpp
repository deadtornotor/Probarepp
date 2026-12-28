#include "probare_core/messages.hpp"
#include "probare_core/warnings.hpp"
#include <probare>

TEST(require_true_failure_aborts_test)
{
    REQUIRE_TRUE(false);
    ASSERT_TRUE(false); // must not run: REQUIRE aborts the test
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_false_failure_aborts_test)
{
    REQUIRE_FALSE(true);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_eq_failure_aborts_test)
{
    REQUIRE_EQ(1, 2);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_neq_failure_aborts_test)
{
    REQUIRE_NEQ(1, 1);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_gt_failure_aborts_test)
{
    REQUIRE_GT(1, 2);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_lt_failure_aborts_test)
{
    REQUIRE_LT(2, 1);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_gt_eq_failure_aborts_test)
{
    REQUIRE_GT_EQ(1, 2);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_lt_eq_failure_aborts_test)
{
    REQUIRE_LT_EQ(2, 1);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_float_eq_failure_aborts_test)
{
    REQUIRE_FLOAT_EQ(0.1, 0.2, 1e-9);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_str_eq_failure_aborts_test)
{
    REQUIRE_STR_EQ("abc", "abd");
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_match_failure_aborts_test)
{
    REQUIRE_MATCH("abc", "^xyz$");
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_throw_failure_aborts_test)
{
    // Statement does not throw -> error, test aborts
    REQUIRE_THROW(int x = 1; (void)x;, std::runtime_error);
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(require_no_throw_failure_aborts_test)
{
    REQUIRE_NO_THROW(throw std::runtime_error("x"));
    ASSERT_TRUE(false); // must not run
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

// HAZARD: REQUIRE_* aborts inside lambda since it uses exceptions
TEST(hazard_require_in_lambda_does_not_abort_test)
{
    bool lambda_completed = false;
    bool test_continued = false;
    auto lambda = [&]() {
        REQUIRE_TRUE(false);
        lambda_completed = true;
    };
    lambda();
    test_continued = true;
    ASSERT_TRUE(test_continued);
    ASSERT_FALSE(lambda_completed);
}
