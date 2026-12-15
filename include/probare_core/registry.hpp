#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string_view>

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

    using TestFunction = std::function<void(uint64_t &warnings_, bool &error_)>;

    struct TestEntry {
        TestFunction func;
        bool serial;
    };

    using TestEntryMap = std::map<TestEntryKey, TestEntry>;

    const TestEntryMap &test_map();

    void add_test(const char *filename_, const char *name_,
                  TestFunction function_, bool serial_);

    struct TestRegister {
        TestRegister(const char *filename_, const char *name_,
                     TestFunction function_, bool serial_)
        {
            add_test(filename_, name_, function_, serial_);
        }
    };
} // namespace probare
