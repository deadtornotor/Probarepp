#include "_args.hpp"
#include "_interrupt.hpp"

#include <cstdint>
#include <probare>
#include <probare_core/report.hpp>
#include <probare_core/run.hpp>

#include <iostream>
#include <ostream>

inline constexpr uint64_t expected_errors{16};
inline constexpr uint64_t expected_warnings{19};
inline constexpr uint64_t expected_success{24};

enum class ExitCode {
    SUCCESS = static_cast<int>(probare::ExitCode::OK),
    TOO_MANY_PASSES = static_cast<int>(probare::ExitCode::COUNT),
    TOO_MANY_WARNINGS,
    TOO_MANY_ERRORS,
};

int main(int argc_, char **argv_)
{
    probare::TestOptions options{};
    bool list{false};
    bool help{false};
    if (!parse_args(argc_, argv_, options, list, help)) {
        return static_cast<int>(probare::ExitCode::UNKNOWN_FLAG);
    }

    if (help) {
        ::probare::print_usage();

        return static_cast<int>(probare::ExitCode::OK);
    }

    if (list) {
        ::probare::list_tests();

        return static_cast<int>(probare::ExitCode::OK);
    }

    if (options.shard_count && (options.shard_count > probare::test_count())) {
        std::cerr << "error: shard count (" << options.shard_count
                  << ") exceeds test count (" << probare::test_count() << ")\n";

        return static_cast<int>(probare::ExitCode::BAD_ARGUMENT);
    } else if (options.shard_count &&
               (options.shard_index >= options.shard_count)) {
        std::cerr << "error: shard index (" << options.shard_index
                  << ") exceeds shard count (" << options.shard_count << ")\n";

        return static_cast<int>(probare::ExitCode::BAD_ARGUMENT);
    } else if (!options.shard_count && options.shard_index) {
        std::cerr
            << "error: shard index specified without shard count (--shards)\n";

        return static_cast<int>(probare::ExitCode::BAD_ARGUMENT);
    }

    probare::TestSummary summary{};
    bool ok = probare::run_tests(summary, options);

    ExitCode exit_code{ExitCode::SUCCESS};

    if (summary.stats.success != expected_success) {
        std::cout << "\n[ERROR]         Expected " << expected_success
                  << " tests to pass\n";
        std::cout << "[ERROR]         Passed " << summary.stats.success
                  << " tests\n";
        exit_code = ExitCode::TOO_MANY_PASSES;
    }
    if (summary.stats.warnings != expected_warnings) {
        std::cout << "\n[ERROR]         Expected " << expected_warnings
                  << " warnings\n";
        std::cout << "[ERROR]         Had " << summary.stats.warnings
                  << " warnings\n";
        exit_code = ExitCode::TOO_MANY_WARNINGS;
    }
    if (summary.stats.error != expected_errors) {
        std::cout << "\n[ERROR]         Expected " << expected_errors
                  << " fails to error\n";
        std::cout << "[ERROR]         " << summary.stats.error
                  << " tests error\n";
        exit_code = ExitCode::TOO_MANY_ERRORS;
    }

    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS]  ---- " << summary.stats.success << '\n';
    std::cout << "[WARNINGS] ---- " << summary.stats.warnings << '\n';
    std::cout << "[ERRORS]   ---- " << summary.stats.error << '\n';
    std::cout << "[DURATION] ---- "
              << probare::format_duration(summary.duration) << "\n";

    if (summary.stats.error) {
    } else if (summary.stats.warnings) {
    } else if (!ok || ::probare::stop_requested()) {
        std::cerr << "Tests were interrupted\n";
        return static_cast<int>(probare::ExitCode::INTERRUPTED);
    }

    return static_cast<int>(exit_code);
}
