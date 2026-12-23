#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string_view>
#include <utility>
#include <vector>

namespace probare
{
    struct TestEntryKey {
        std::string_view file;
        std::string_view name;

        bool operator==(const TestEntryKey &other_) const noexcept
        {
            return file == other_.file && name == other_.name;
        }

        bool operator<(const TestEntryKey &other_) const noexcept
        {
            if (file != other_.file)
                return file < other_.file;

            return name < other_.name;
        }
    };

    using TestFunction = std::function<void(uint64_t &warnings_)>;

    struct TestEntry {
        TestFunction func;
        bool serial;
    };

    using TestEntryMap = std::map<TestEntryKey, TestEntry>;

    size_t test_count();
    TestEntry test(TestEntryKey key_);
    std::vector<TestEntry> tests(const std::vector<TestEntryKey> &keys_);

    std::pair<TestEntryKey, TestEntry> test(size_t index_);
    bool test_exists(TestEntryKey key_);

    std::vector<TestEntryKey>
    test_select(const std::vector<std::string> &filters_,
                const std::vector<std::string> &skips_, uint32_t shard_index_,
                uint32_t shard_count_);

    struct TestRegister {
        TestRegister(const char *filename_, const char *name_,
                     TestFunction function_, bool serial_)
        {
            add_test(filename_, name_, function_, serial_);
        }

      private:
        static void add_test(const char *filename_, const char *name_,
                             TestFunction function_, bool serial_);
    };
} // namespace probare
