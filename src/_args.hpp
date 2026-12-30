#pragma once

#include "probare_core/run.hpp"
#include "probare_core/summary.hpp"

#include <cstdint>
#include <filesystem>

namespace probare
{
    enum class ReportType : uint8_t { NONE = 0, MARKDOWN, JSON };

    struct Arguments {
        TestOptions options{};
        std::filesystem::path report_file{};
        ReportType report{ReportType::NONE};
        bool list{false};
        bool help{false};
    };

    ExitCode parse_args(int argc_, char **argv_, Arguments &args_);

    void list_tests(const TestOptions &options_);

    void print_usage();

    ExitCode output_report(ReportType type_, std::filesystem::path file_,
                           const TestSummary &summary_);
} // namespace probare
