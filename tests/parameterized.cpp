#include <probare>

// each provider value becomes its own registered instance,
// the tuple is forwarded to the test body in order, and a clean instance is
// reported as a success.
PARAM_TEST(param_pair_forwarded, int first_, int second_)
{
    // Every provided pair has first_ < second_
    ASSERT_LT(first_, second_);
    REQUIRE_EQ(::probare::test_warnings(), 0u);
}

PARAM_PROVIDER(param_pair_forwarded_cases, int, int)
{
    return {{1, 2}, {3, 4}, {5, 6}};
}

PARAM_BIND(param_pair_forwarded, param_pair_forwarded_cases);

// a failed ASSERT inside an instance records exactly one
// warning for that instance without aborting it.
PARAM_TEST(param_zero_mismatch, int value_)
{
    // value_ is never 0 for the provided values, so this always warns.
    ASSERT_EQ(value_, 0);
    REQUIRE_EQ(::probare::test_warnings(), 1u);
}

PARAM_PROVIDER(param_zero_mismatch_cases, int)
{
    return {{1}, {2}};
}

PARAM_BIND(param_zero_mismatch, param_zero_mismatch_cases);
