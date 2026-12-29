#include "_args.hpp"
#include "_registry.hpp"

#include "run.hpp"

#include <iostream>
#include <string>

namespace
{
    bool parse_uint(std::string_view, uint32_t &);
}

namespace probare
{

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
