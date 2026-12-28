#include "probare_core/assert.hpp"
#include "probare_core/messages.hpp"
#include "probare_core/warnings.hpp"
#include <probare>

#include <cmath>
#include <limits>
#include <regex>

TEST(assert_true_failure_records_warning)
{
    ASSERT_TRUE(false);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_false_failure_records_warning)
{
    ASSERT_FALSE(true);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_eq_failure_records_warning)
{
    ASSERT_EQ(1, 2);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_neq_failure_records_warning)
{
    ASSERT_NEQ(1, 1);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_gt_failure_records_warning)
{
    ASSERT_GT(1, 2);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_lt_failure_records_warning)
{
    ASSERT_LT(2, 1);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_gt_eq_failure_records_warning)
{
    ASSERT_GT_EQ(1, 2);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_lt_eq_failure_records_warning)
{
    ASSERT_LT_EQ(2, 1);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_float_eq_failure_records_warning)
{
    ASSERT_FLOAT_EQ(0.1, 0.2, 1e-9);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_float_eq_respects_epsilon)
{
    // Difference is within epsilon -> no warning
    ASSERT_FLOAT_EQ(1.0, 1.0 + 1e-12, 1e-9);
    // Difference exceeds epsilon -> warning
    ASSERT_FLOAT_EQ(1.0, 1.1, 1e-9);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_str_eq_failure_records_warning)
{
    ASSERT_STR_EQ("abc", "abd");
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_match_failure_records_warning)
{
    ASSERT_MATCH("abc", "^xyz$");
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_match_requires_full_match)
{
    ASSERT_MATCH("123", "^\\d+$");
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

TEST(assert_throw_failure_records_warning)
{
    // Statement does not throw -> warning
    ASSERT_THROW(int x = 1; (void)x;, std::runtime_error);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_throw_wrong_type_records_warning)
{
    // Statement throws a different type -> warning
    ASSERT_THROW(throw std::logic_error("x"), std::runtime_error);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_no_throw_failure_records_warning)
{
    ASSERT_NO_THROW(throw std::runtime_error("x"));
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(assert_failure_does_not_abort_test)
{
    // Unlike REQUIRE_*, an ASSERT failure must not abort the test body.
    bool reached_end = false;
    ASSERT_TRUE(false);
    reached_end = true;
    REQUIRE_TRUE(reached_end);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

TEST(dangling_else_pattern_compiles)
{
    // check that defines can safely be used with dangling if else pattern
    int x = 5;
    if (x == 5)
        ASSERT_EQ(1, 1);
    else
        ASSERT_EQ(1, 2);

    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

// Non-finite comparisons follow IEEE equality: NaN != NaN warns, inf == inf
// passes.
TEST(assert_float_eq_non_finite_ieee_semantics)
{
    const double inf = std::numeric_limits<double>::infinity();
    ASSERT_FLOAT_EQ(std::nan(""), std::nan(""), 1e-9);
    ASSERT_FLOAT_EQ(inf, inf, 1e-9);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

// HAZARD: an invalid regex throws std::regex_error, counted as ERROR, not
// warning.
TEST(hazard_match_invalid_regex_throws_regex_error)
{
    bool threw = false;
    try {
        ASSERT_MATCH("abc", "((");
    } catch (const std::regex_error &) {
        threw = true;
    }
    ASSERT_TRUE(threw);
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

// HAZARD: ASSERT_THROW uses reference catch, so a base type matches a derived
// throw.
TEST(hazard_throw_base_type_catches_derived)
{
    ASSERT_THROW(throw std::runtime_error("x"), std::exception);
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}
