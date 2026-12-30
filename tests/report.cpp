#include <probare>

#include <probare_core/report.hpp>

#include <chrono>
#include <string>

namespace
{
    bool contains(const std::string &haystack_, const std::string &needle_)
    {
        return haystack_.find(needle_) != std::string::npos;
    }
} // namespace

TEST(format_duration_decomposes_into_components)
{
    using namespace std::chrono_literals;

    ASSERT_STR_EQ("0ns", probare::format_duration(0ns));
    ASSERT_STR_EQ("42ns", probare::format_duration(42ns));
    ASSERT_STR_EQ("1\u03BCs 235ns", probare::format_duration(1235ns));
    ASSERT_STR_EQ("2s 300ns", probare::format_duration(2s + 300ns));
    ASSERT_STR_EQ("1m 30s 500ms", probare::format_duration(1min + 30s + 500ms));
    ASSERT_STR_EQ("1h 2m 3s", probare::format_duration(1h + 2min + 3s));
}

TEST(report_markdown_groups_results_by_file_and_provider)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.duration = 100ms;
    summary.success = 3;
    summary.warnings = 3;
    summary.error = 1;
    summary.results = {
        {"src/alpha.cpp", "alpha_one", 10ms, 0, probare::TestStatus::PASSED},
        {"src/alpha.cpp", "alpha_two", 20ms, 2, probare::TestStatus::WARNED},
        {"src/alpha.cpp", "alpha_ghost", 0ns, 0, probare::TestStatus::NOT_RUN},
        {"src/beta.cpp", "sum/sum_cases[0]", 5ms, 0,
         probare::TestStatus::PASSED},
        {"src/beta.cpp", "sum/sum_cases[1]", 7ms, 1,
         probare::TestStatus::FAILED},
        // same provider name bound to a different test: must not merge
        {"src/beta.cpp", "mul/sum_cases[0]", 3ms, 0,
         probare::TestStatus::PASSED},
    };

    const std::string report{probare::report_markdown(summary)};

    ASSERT_TRUE(contains(report, "# Test Report"));
    // five rendered tests, NOT_RUN skipped
    ASSERT_TRUE(contains(report, "| 5 "));
    ASSERT_FALSE(contains(report, "alpha_ghost"));

    // file sections and test/provider sub headers
    ASSERT_TRUE(contains(report, "## alpha.cpp"));
    ASSERT_TRUE(contains(report, "## beta.cpp"));
    ASSERT_TRUE(contains(report, "### mul/sum_cases"));
    ASSERT_TRUE(contains(report, "### sum/sum_cases"));

    // status labels
    ASSERT_TRUE(contains(report, "PASS"));
    ASSERT_TRUE(contains(report, "WARN"));
    ASSERT_TRUE(contains(report, "FAIL"));

    // per test and per file percentages of the 100ms total
    ASSERT_TRUE(contains(report, "10.0%"));
    ASSERT_TRUE(contains(report, "20.0%"));
    ASSERT_TRUE(contains(report, "5.0%"));
    ASSERT_TRUE(contains(report, "7.0%"));
    ASSERT_TRUE(contains(report, "3.0%"));
    ASSERT_TRUE(contains(report, "30.0%"));
    ASSERT_TRUE(contains(report, "15.0%"));

    // durations
    ASSERT_TRUE(contains(report, "100ms"));
    ASSERT_TRUE(contains(report, "30ms"));
    ASSERT_TRUE(contains(report, "15ms"));

    // files sorted by path, parameterized groups sorted by test/provider
    ASSERT_TRUE(report.find("## alpha.cpp") < report.find("## beta.cpp"));
    ASSERT_TRUE(report.find("### mul/sum_cases") <
                report.find("### sum/sum_cases"));

    // provider instances sorted by index (5ms instance before 7ms one)
    const auto section{report.find("### sum/sum_cases")};
    ASSERT_TRUE(section != std::string::npos);
    ASSERT_TRUE(report.find("5ms", section) < report.find("7ms", section));
}

TEST(report_markdown_disambiguates_colliding_file_names)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.duration = 10ms;
    summary.success = 7;
    summary.results = {
        {"alpha/select.cpp", "alpha_case", 1ms, 0, probare::TestStatus::PASSED},
        {"beta/select.cpp", "beta_case", 1ms, 0, probare::TestStatus::PASSED},
        {"gamma/unique.cpp", "gamma_case", 1ms, 0, probare::TestStatus::PASSED},
        {"one/two/deep.cpp", "deep_one", 1ms, 0, probare::TestStatus::PASSED},
        {"three/four/deep.cpp", "deep_two", 1ms, 0,
         probare::TestStatus::PASSED},
        {"root.cpp", "root_case", 1ms, 0, probare::TestStatus::PASSED},
        {"sub/root.cpp", "sub_case", 1ms, 0, probare::TestStatus::PASSED},
    };

    const std::string report{probare::report_markdown(summary)};

    // shared basename: parent component added
    ASSERT_TRUE(contains(report, "## alpha/select.cpp"));
    ASSERT_TRUE(contains(report, "## beta/select.cpp"));
    ASSERT_TRUE(!contains(report, "## select.cpp"));

    // unique basename stays as is
    ASSERT_TRUE(contains(report, "## unique.cpp"));

    // two levels deep collision resolves at the second parent
    ASSERT_TRUE(contains(report, "## two/deep.cpp"));
    ASSERT_TRUE(contains(report, "## four/deep.cpp"));

    // root level file keeps its basename, nested one gets the parent
    ASSERT_TRUE(contains(report, "## root.cpp"));
    ASSERT_TRUE(contains(report, "## sub/root.cpp"));
}

TEST(report_markdown_handles_empty_summary)
{
    const probare::TestSummary summary{};

    const std::string report{probare::report_markdown(summary)};

    ASSERT_TRUE(contains(report, "# Test Report"));
    ASSERT_TRUE(!contains(report, "## Files"));
}

TEST(report_json_serializes_summary_counters)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.duration = 1250000ns;
    summary.success = 3;
    summary.warnings = 1;
    summary.error = 0;

    const std::string report{probare::report_json(summary)};

    ASSERT_TRUE(contains(report, "\"success\": 3"));
    ASSERT_TRUE(contains(report, "\"warnings\": 1"));
    ASSERT_TRUE(contains(report, "\"errors\": 0"));
    ASSERT_TRUE(contains(report, "\"duration_ns\": 1250000"));
}

TEST(report_json_serializes_result_entries)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.success = 1;
    summary.results = {
        {"tests/self_test.cpp", "self_test_sample", 42000ns, 0,
         probare::TestStatus::PASSED},
    };

    const std::string report{probare::report_json(summary)};

    ASSERT_TRUE(contains(report, "\"file\": \"tests/self_test.cpp\""));
    ASSERT_TRUE(contains(report, "\"name\": \"self_test_sample\""));
    ASSERT_TRUE(contains(report, "\"duration_ns\": 42000"));
    ASSERT_TRUE(contains(report, "\"warnings\": 0"));
    ASSERT_TRUE(contains(report, "\"status\": \"P\""));
}

TEST(report_json_maps_every_status_to_its_letter)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.results = {
        {"a.cpp", "passed_case", 0ns, 0, probare::TestStatus::PASSED},
        {"a.cpp", "warned_case", 0ns, 1, probare::TestStatus::WARNED},
        {"a.cpp", "failed_case", 0ns, 0, probare::TestStatus::FAILED},
        {"a.cpp", "not_run_case", 0ns, 0, probare::TestStatus::NOT_RUN},
    };

    const std::string report{probare::report_json(summary)};

    ASSERT_TRUE(contains(report, "\"status\": \"P\""));
    ASSERT_TRUE(contains(report, "\"status\": \"W\""));
    ASSERT_TRUE(contains(report, "\"status\": \"F\""));
    ASSERT_FALSE(contains(report, "\"status\": \"N\""));
}

TEST(report_json_escapes_control_characters)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.results = {
        {"a\nb.cpp", "na\tme\x01\"q", 0ns, 0, probare::TestStatus::PASSED},
    };

    const std::string report{probare::report_json(summary)};

    ASSERT_TRUE(contains(report, "\"file\": \"a\\nb.cpp\""));
    ASSERT_TRUE(contains(report, "\"name\": \"na\\tme\\u0001\\\"q\""));
}

TEST(report_json_handles_empty_summary)
{
    const probare::TestSummary summary{};

    const std::string report{probare::report_json(summary)};

    ASSERT_TRUE(contains(report, "\"success\": 0"));
    ASSERT_TRUE(contains(report, "\"warnings\": 0"));
    ASSERT_TRUE(contains(report, "\"errors\": 0"));
    ASSERT_TRUE(contains(report, "\"duration_ns\": 0"));
    ASSERT_TRUE(contains(report, "\"results\""));
    // no result entries rendered
    ASSERT_FALSE(contains(report, "\"file\""));
}

TEST(report_markdown_formats_zero_duration_percentages)
{
    using namespace std::chrono_literals;

    probare::TestSummary summary{};
    summary.duration = 0ns;
    summary.success = 1;
    summary.results = {
        {"src/fast.cpp", "fast_case", 5ms, 0, probare::TestStatus::PASSED},
    };

    const std::string report{probare::report_markdown(summary)};

    ASSERT_TRUE(contains(report, "0.0%"));
    ASSERT_TRUE(contains(report, "5ms"));
    ASSERT_FALSE(contains(report, "nan"));
    ASSERT_FALSE(contains(report, "inf"));
}
