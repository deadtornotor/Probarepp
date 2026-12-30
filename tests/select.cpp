#include <probare>

#include <algorithm>
#include <format>
#include <initializer_list>
#include <source_location>
#include <string>
#include <string_view>
#include <vector>

namespace
{
    static const std::source_location source_location{
        std::source_location::current()};
    constexpr std::size_t probe_count{4};

    void select_probe_noop() {}

    probare::TestRegister select_probe_a{"select_probe_a", &select_probe_noop,
                                         false, source_location};
    probare::TestRegister select_probe_b{"select_probe_b", &select_probe_noop,
                                         false, source_location};
    probare::TestRegister select_probe_c{"select_probe_c", &select_probe_noop,
                                         false, source_location};
    probare::TestRegister select_probe_d{"select_probe_d", &select_probe_noop,
                                         false, source_location};

    std::vector<probare::TestEntryKey>
    probe_keys(const std::initializer_list<std::string> &names_)
    {
        std::vector<probare::TestEntryKey> keys;
        keys.reserve(names_.size());
        for (const auto &name : names_) {
            keys.emplace_back(source_location.file_name(), name);
        }
        return keys;
    }

    std::string keys_to_string(const std::vector<probare::TestEntryKey> &keys_)
    {
        std::string out;
        for (const auto &key : keys_) {
            out += std::format("{}:{} ", key.file, key.name);
        }
        return out;
    }

    bool contains_key(const std::vector<probare::TestEntryKey> &keys_,
                      const probare::TestEntryKey &key_)
    {
        return std::find(keys_.begin(), keys_.end(), key_) != keys_.end();
    }
} // namespace

TEST(select_filter_selects_matching_tests)
{
    // Case-insensitive substring matching: the filter selects exactly the
    // probe tests.
    const auto result{probare::test_select({"select_probe_"}, {}, 0, 0)};
    ASSERT_EQ(keys_to_string(probe_keys({"select_probe_a", "select_probe_b",
                                         "select_probe_c", "select_probe_d"})),
              keys_to_string(result));

    ASSERT_EQ(
        keys_to_string(probe_keys({"select_probe_b"})),
        keys_to_string(probare::test_select({"SELECT_PROBE_B"}, {}, 0, 0)));
}

TEST(select_skip_excludes_matching_tests)
{
    // Skip wins over filter: select_probe_c matches both, but is excluded.
    const auto result{
        probare::test_select({"select_probe_"}, {"select_probe_c"}, 0, 0)};
    ASSERT_EQ(keys_to_string(probe_keys(
                  {"select_probe_a", "select_probe_b", "select_probe_d"})),
              keys_to_string(result));
}

TEST(select_skip_without_filter_excludes_tests)
{
    const auto result{probare::test_select({}, {"select_probe_"}, 0, 0)};
    ASSERT_EQ(probare::test_count() - probe_count, result.size());
    for (const auto &key : result) {
        REQUIRE_FALSE(key.name.starts_with("select_probe_"));
    }
}

TEST(select_without_filters_selects_all_tests)
{
    const auto result{probare::test_select({}, {}, 0, 0)};
    ASSERT_EQ(probare::test_count(), result.size());
    for (const auto *name : {"select_probe_a", "select_probe_b",
                             "select_probe_c", "select_probe_d"}) {
        REQUIRE_TRUE(contains_key(result, {source_location.file_name(), name}));
    }
}

TEST(select_shard_splits_filtered_tests)
{
    // Shard indices apply to the filtered set, in registry order.
    ASSERT_EQ(
        keys_to_string(probe_keys({"select_probe_a", "select_probe_c"})),
        keys_to_string(probare::test_select({"select_probe_"}, {}, 0, 2)));
    ASSERT_EQ(
        keys_to_string(probe_keys({"select_probe_b", "select_probe_d"})),
        keys_to_string(probare::test_select({"select_probe_"}, {}, 1, 2)));
}

TEST(select_shard_count_zero_or_one_selects_all)
{
    const auto all{
        keys_to_string(probe_keys({"select_probe_a", "select_probe_b",
                                   "select_probe_c", "select_probe_d"}))};
    ASSERT_EQ(
        all, keys_to_string(probare::test_select({"select_probe_"}, {}, 0, 0)));
    ASSERT_EQ(
        all, keys_to_string(probare::test_select({"select_probe_"}, {}, 0, 1)));
}

TEST(select_shard_index_out_of_range_selects_nothing)
{
    // test_index % shard_count_ is always < shard_count_, so an index equal
    // to the count selects nothing.
    ASSERT_TRUE(probare::test_select({"select_probe_"}, {}, 4, 4).empty());
}
