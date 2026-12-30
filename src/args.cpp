#include "_args.hpp"
#include "_registry.hpp"

#include "registry.hpp"
#include "report.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace
{
    bool parse_uint(std::string_view, uint32_t &);
}

namespace probare
{

    ExitCode parse_args(int argc_, char **argv_, Arguments &args_)
    {
        bool shards_given{false};

        for (int i = 1; i < argc_; ++i) {
            const std::string_view arg{argv_[i]};

            if (arg == "--list") {
                args_.list = true;
            } else if (arg == "--help") {
                args_.help = true;
            } else if (arg == "--serial") {
                args_.options.parallel_cores = 0;
            } else if (arg == "--report") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                const std::string_view option{argv_[i]};
                if (option == "markdown" || option == "md") {
                    args_.report = ReportType::MARKDOWN;
                } else if (option == "json") {
                    args_.report = ReportType::JSON;
                } else {
                    std::cerr << "error: " << arg << " does not know " << option
                              << " (markdown|md|json)\n";
                    return ExitCode::BAD_ARGUMENT;
                }
            } else if (arg == "--output") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                const std::string_view output_file{argv_[i]};
                args_.report_file = std::filesystem::path{
                    std::filesystem::path() / output_file};
            } else if (arg == "--filter" || arg == "--skip") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                if (arg == "--filter") {
                    args_.options.filters.emplace_back(argv_[i]);
                } else {
                    args_.options.skips.emplace_back(argv_[i]);
                }
            } else if (arg == "--shard") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                if (!parse_uint(argv_[i], args_.options.shard_index)) {
                    std::cerr << "error: invalid --shard value: " << argv_[i]
                              << '\n';
                    return ExitCode::BAD_ARGUMENT;
                }

                shards_given = true;
            } else if (arg == "--shards") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                if (!parse_uint(argv_[i], args_.options.shard_count)) {
                    std::cerr << "error: invalid --shards value: " << argv_[i]
                              << '\n';
                    return ExitCode::BAD_ARGUMENT;
                }
                if (args_.options.shard_count == 0) {
                    std::cerr << "error: shards count must exceed 0\n";
                    return ExitCode::BAD_ARGUMENT;
                }
            } else if (arg == "--cores") {
                if (++i >= argc_) {
                    std::cerr << "error: " << arg << " requires a value\n";
                    return ExitCode::BAD_ARGUMENT;
                }
                if (!parse_uint(argv_[i], args_.options.parallel_cores)) {
                    std::cerr << "error: invalid --cores value: " << argv_[i]
                              << '\n';
                    return ExitCode::BAD_ARGUMENT;
                }
            } else {
                std::cerr << "error: unknown argument: " << arg << '\n';
                return ExitCode::UNKNOWN_FLAG;
            }
        }

        if (shards_given && !args_.options.shard_count) {
            std::cerr << "error: shard index specified without shard count "
                         "(--shards)\n";

            return ExitCode::BAD_ARGUMENT;
        } else if (args_.options.shard_count &&
                   (args_.options.shard_count > probare::test_count())) {
            std::cerr << "error: shard count (" << args_.options.shard_count
                      << ") exceeds test count (" << probare::test_count()
                      << ")\n";

            return ExitCode::BAD_ARGUMENT;
        } else if (args_.options.shard_count &&
                   (args_.options.shard_index >= args_.options.shard_count)) {
            std::cerr << "error: shard index (" << args_.options.shard_index
                      << ") exceeds shard count (" << args_.options.shard_count
                      << ")\n";

            return ExitCode::BAD_ARGUMENT;
        }

        if (args_.report != ReportType::NONE && args_.report_file.empty()) {
            switch (args_.report) {
            case ReportType::JSON:
                args_.report_file =
                    std::filesystem::current_path() / "report.json";
                break;
            case ReportType::MARKDOWN:
                args_.report_file =
                    std::filesystem::current_path() / "report.md";
                break;
            default:
                break;
            }
        }

        return ExitCode::OK;
    }

    void list_tests(const TestOptions &options_)
    {
        const std::vector<TestEntryKey> selected{
            test_select(options_.filters, options_.skips, options_.shard_index,
                        options_.shard_count)};

        std::scoped_lock lock(probare::test_map_mutex());
        for (const auto &key : selected) {
            const auto &entry{probare::test_map_internal().at(key)};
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
                  << "  --list              List selected tests\n"
                  << "  --serial            Run tests serially\n"
                  << "  --filter <pattern>  Run only tests matching pattern\n"
                  << "  --skip <pattern>    Skip tests matching pattern\n"
                  << "  --shard <index>     Shard index to run\n"
                  << "  --shards <count>    Total number of shards\n"
                  << "  --cores <count>     Number of cores to use\n"
                  << "  --report <type>     Type of report to output "
                     "(markdown|md|json)\n"
                  << "  --output <file>     Report output file (default: "
                     "report.json/md)\n"
                  << "  --help              Print this help and exit\n";
    }

    ExitCode output_report(ReportType type_, std::filesystem::path file_,
                           const TestSummary &summary_)
    {
        std::string output;
        switch (type_) {
        case probare::ReportType::JSON:
            output = probare::report_json(summary_);
            break;
        case probare::ReportType::MARKDOWN:
            output = probare::report_markdown(summary_);
            break;
        case probare::ReportType::NONE:
            return probare::ExitCode::OK;
        }

        const std::filesystem::path &report_file{file_};
        const auto parent{report_file.parent_path()};

        if (!parent.empty()) {
            std::error_code ec;
            std::filesystem::create_directories(parent, ec);

            if (ec) {
                std::cerr << "error: could not create directory "
                          << parent.string() << ": " << ec.message() << '\n';
                return probare::ExitCode::WRITE_FAILURE;
            }
        }

        std::ofstream ofs{report_file};
        ofs << output;
        ofs.close();
        if (!ofs) {
            std::cerr << "error: could not write report to " << file_.string()
                      << '\n';
            return probare::ExitCode::WRITE_FAILURE;
        }
        return probare::ExitCode::OK;
    }
} // namespace probare

namespace
{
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

} // namespace
