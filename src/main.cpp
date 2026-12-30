#include "probare_core/report.hpp"

#include "_args.hpp"
#include "_interrupt.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>

int main(int argc_, char **argv_)
{
    probare::Arguments arguments{};
    probare::ExitCode parse_ok = parse_args(argc_, argv_, arguments);
    if (parse_ok != probare::ExitCode::OK) {
        return static_cast<int>(parse_ok);
    }

    if (arguments.help) {
        ::probare::print_usage();

        return static_cast<int>(probare::ExitCode::OK);
    } else if (arguments.list) {
        ::probare::list_tests();

        return static_cast<int>(probare::ExitCode::OK);
    }

    probare::TestSummary summary{};
    bool ok = probare::run_tests(summary, arguments.options);

    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS]  ---- " << summary.success << '\n';
    std::cout << "[WARNINGS] ---- " << summary.warnings << '\n';
    std::cout << "[ERRORS]   ---- " << summary.error << '\n';
    std::cout << "[DURATION] ---- "
              << probare::format_duration(summary.duration) << "\n";

    if (arguments.report != probare::ReportType::NONE) {
        std::string output;
        switch (arguments.report) {
        case probare::ReportType::JSON:
            output = probare::report_json(summary);
            break;
        case probare::ReportType::MARKDOWN:
            output = probare::report_markdown(summary);
            break;
        case probare::ReportType::NONE:
            break;
        }

        const std::filesystem::path &report_file{arguments.report_file};

        if (!std::filesystem::exists(report_file.parent_path())) {
            std::filesystem::create_directories(report_file.parent_path());
        }

        std::ofstream ofs{report_file};
        if (!ofs) {
            std::cerr << "error: could not write report to "
                      << arguments.report_file << '\n';
            return static_cast<int>(probare::ExitCode::WRITE_FAILURE);
        }
        ofs << output;
    }

    if (summary.error) {
        std::cerr << "Tests completed with errors\n";
        return static_cast<int>(probare::ExitCode::ERRORS);
    } else if (summary.warnings) {
        std::cerr << "Tests completed with warnings\n";
        return static_cast<int>(probare::ExitCode::WARNINGS);
    } else if (!ok || ::probare::stop_requested()) {
        std::cerr << "Tests were interrupted\n";
        return static_cast<int>(probare::ExitCode::INTERRUPTED);
    }

    return static_cast<int>(probare::ExitCode::OK);
}
