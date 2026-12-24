#include "registry.hpp"

#include "messages.hpp"

#include "_registry.hpp"

#include <format>
#include <iterator>
#include <mutex>
#include <stdexcept>
#include <vector>

using namespace probare;

namespace
{
    inline bool matches(std::string_view pattern_, std::string_view text_)
    {
        return std::search(text_.begin(), text_.end(), pattern_.begin(),
                           pattern_.end(),
                           [](unsigned char a_, unsigned char b_) {
                               return std::tolower(a_) == std::tolower(b_);
                           }) != text_.end();
    }

} // namespace

namespace probare
{

    size_t test_count()
    {
        std::scoped_lock lock{test_map_mutex()};
        TestEntryMap &map = test_map_internal();

        return map.size();
    }

    TestEntry test(TestEntryKey key_)
    {
        std::scoped_lock lock{test_map_mutex()};
        TestEntryMap &map = test_map_internal();

        return map.at(key_);
    }

    std::vector<TestEntry> tests(const std::vector<TestEntryKey> &keys_)
    {
        std::scoped_lock lock{test_map_mutex()};
        const TestEntryMap &map = test_map_internal();
        std::vector<TestEntry> result(keys_.size());

        for (size_t i = 0; i < keys_.size(); ++i) {
            const auto &key = keys_[i];
            result[i] = map.at(key);
        }

        return result;
    }

    std::pair<TestEntryKey, TestEntry> test(size_t index_)
    {
        std::scoped_lock lock{test_map_mutex()};
        TestEntryMap &map = test_map_internal();

        if (index_ >= map.size()) {
            throw std::out_of_range("Test index out of range");
        }

        auto it = map.begin();
        std::advance(it, index_);

        return *it;
    }

    bool test_exists(TestEntryKey key_)
    {
        std::scoped_lock lock{test_map_mutex()};
        TestEntryMap &map = test_map_internal();

        return map.contains(key_);
    }

    void TestRegister::add_test(const char *filename_, const char *name_,
                                TestFunction function_, bool serial_)
    {
        const TestEntryKey key{filename_, name_};
        std::scoped_lock lock{test_map_mutex()};
        TestEntryMap &map = test_map_internal();
        if (map.contains(key)) {
            const std::string message{std::format(
                "{} ({}) signature already registered", name_, filename_)};
            PROBARE_MESSAGE_ERROR(message);
            throw std::runtime_error(message);
        }

        const TestEntry entry{function_, serial_};
        map.emplace(key, entry);
    }

    std::vector<TestEntryKey>
    test_select(const std::vector<std::string> &filters_,
                const std::vector<std::string> &skips_, uint32_t shard_index_,
                uint32_t shard_count_)
    {
        std::scoped_lock lock{test_map_mutex()};
        const TestEntryMap &map{test_map_internal()};
        std::vector<TestEntryKey> tests;
        const size_t tests_reserve =
            map.size() / (shard_count_ ? shard_count_ : 1);
        tests.reserve(tests_reserve);

        uint32_t test_index{};
        for (const auto &[key, entry] : map) {
            const auto &name{key.name};

            bool skip{false};
            for (const auto &pattern : skips_) {
                if (matches(pattern, name)) {
                    skip = true;
                    break;
                }
            }
            if (!filters_.empty() && !skip) {
                skip = true;
                for (const auto &pattern : filters_) {
                    if (matches(pattern, name)) {
                        skip = false;
                        break;
                    }
                }
            }
            if (skip) {
                continue;
            }

            bool is_selected =
                !shard_count_ || (test_index % shard_count_) == shard_index_;
            test_index++;
            if (!is_selected) {
                continue;
            }
            tests.emplace_back(key);
        }

        return tests;
    }

} // namespace probare
