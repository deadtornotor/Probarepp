#include "_interrupt.hpp"
#include "probare_core/registry.hpp"
#include "probare_core/report.hpp"
#include "probare_core/run.hpp"

#include "_args.hpp"

#include <chrono>
#include <iostream>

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

    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS]  ---- " << summary.stats.success << '\n';
    std::cout << "[WARNINGS] ---- " << summary.stats.warnings << '\n';
    std::cout << "[ERRORS]   ---- " << summary.stats.error << '\n';
    std::cout << "[DURATION] ---- "
              << probare::format_duration(summary.duration) << "\n";

    if (summary.stats.error) {
        std::cerr << "Tests completed with errors\n";
        return static_cast<int>(probare::ExitCode::ERRORS);
    } else if (summary.stats.warnings) {
        std::cerr << "Tests completed with warnings\n";
        return static_cast<int>(probare::ExitCode::WARNINGS);
    } else if (!ok || ::probare::stop_requested()) {
        std::cerr << "Tests were interrupted\n";
        return static_cast<int>(probare::ExitCode::INTERRUPTED);
    }

    return static_cast<int>(probare::ExitCode::OK);
}
