#include "_interrupt.hpp"
#include "probare_core/registry.hpp"
#include "probare_core/run.hpp"

#include "_registry.hpp"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <string_view>

namespace
{
    bool parse_uint(std::string_view, uint32_t &);

    bool parse_args(int argc_, char **argv_, probare::TestOptions &options_,
                    bool &list_, bool &help_)
    {
        for (int i = 1; i < argc_; ++i) {
            const std::string_view arg{argv_[i]};

            if (arg == "--list") {
                list_ = true;
            } else if (arg == "--help") {
                help_ = true;
            } else if (arg == "--serial") {
                options_.parallel_cores = 0;
            } else if (arg == "--filter" || arg == "--skip") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return false;
                }
                if (arg == "--filter") {
                    options_.filters.emplace_back(argv_[i]);
                } else {
                    options_.skips.emplace_back(argv_[i]);
                }
            } else if (arg == "--shard") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return false;
                }
                if (!parse_uint(argv_[i], options_.shard_index)) {
                    std::cerr << "error: invalid --shard value: " << argv_[i]
                              << '\n';
                    return false;
                }
            } else if (arg == "--shards") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return false;
                }
                if (!parse_uint(argv_[i], options_.shard_count)) {
                    std::cerr << "error: invalid --shards value: " << argv_[i]
                              << '\n';
                    return false;
                }
            } else if (arg == "--cores") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return false;
                }
                if (!parse_uint(argv_[i], options_.parallel_cores)) {
                    std::cerr << "error: invalid --cores value: " << argv_[i]
                              << '\n';
                    return false;
                }
            } else {
                std::cerr << "error: unknown argument: " << arg << '\n';
                return false;
            }
        }
        return true;
    }

    bool parse_uint(std::string_view text_, uint32_t &out_)
    {
        if (text_.empty()) {
            return false;
        }

        try {
            std::size_t pos = 0;
            const auto value = std::stoul(std::string{text_}, &pos);

            if (pos != text_.size() || value > UINT32_MAX) {
                return false;
            }

            out_ = static_cast<uint32_t>(value);
            return true;
        } catch (const std::exception &) {
            return false;
        }
    }

    void list_tests()
    {
        std::scoped_lock lock(probare::test_map_mutex());
        for (const auto &[key, entry] : probare::test_map_internal()) {
            if (entry.serial) {
                std::cout << "(S) ";
            } else {
                std::cout << "(P) ";
            }
            std::cout << key.name + '\n';
        }
    }

    void print_usage()
    {
        std::cout << "Probarepp: a small multithreaded C++ testing library\n\n"
                  << "Usage: probarepp_test [options]\n\n"
                  << "Options:\n"
                  << "  --list              List all registered tests\n"
                  << "  --serial            Run tests serially\n"
                  << "  --filter <pattern>  Run only tests matching pattern\n"
                  << "  --skip <pattern>    Skip tests matching pattern\n"
                  << "  --shard <index>     Shard index to run\n"
                  << "  --shards <count>    Total number of shards\n"
                  << "  --cores <count>     Number of cores to use\n"
                  << "  --help              Print this help and exit\n";
    }
} // namespace

int main(int argc_, char **argv_)
{
    auto start_time = std::chrono::high_resolution_clock::now();

    probare::TestOptions options{};
    bool list{false};
    bool help{false};
    if (!parse_args(argc_, argv_, options, list, help)) {
        return static_cast<int>(probare::ExitCode::UNKNOWN_FLAG);
    }

    if (help) {
        print_usage();

        return static_cast<int>(probare::ExitCode::OK);
    }

    if (list) {
        list_tests();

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

    probare::TestStats stats{};
    bool ok = probare::run_tests(stats, options);

    // End time
    auto end_time = std::chrono::high_resolution_clock::now();

    // Duration in milliseconds
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    std::cout << "\n=== Summary ===\n";
    std::cout << "[SUCCESS]  ---- " << stats.success << '\n';
    std::cout << "[WARNINGS] ---- " << stats.warnings << '\n';
    std::cout << "[ERRORS]   ---- " << stats.error << '\n';
    std::cout << "[DURATION] ---- " << duration.count() << " ms\n";

    if (stats.error) {
        std::cerr << "Tests completed with errors\n";
        return static_cast<int>(probare::ExitCode::ERRORS);
    } else if (stats.warnings) {
        std::cerr << "Tests completed with warnings\n";
        return static_cast<int>(probare::ExitCode::WARNINGS);
    } else if (!ok || ::probare::stop_requested()) {
        std::cerr << "Tests were interrupted\n";
        return static_cast<int>(probare::ExitCode::INTERRUPTED);
    }

    return static_cast<int>(probare::ExitCode::OK);
}
