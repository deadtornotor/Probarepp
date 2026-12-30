#include "report.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <format>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

using ::probare::TestResult;
using ::probare::TestStatus;
using ::probare::TestSummary;

namespace
{
    struct Instance {
        uint64_t index{};
        const TestResult *result{};
    };

    struct FileGroup {
        std::vector<const TestResult *> plain;
        std::map<std::string, std::vector<Instance>> param_groups;
    };

    std::map<std::string, FileGroup> group_results(const TestSummary &summary_);

    bool parse_instance_name(std::string_view name_, std::string &test_,
                             std::string &provider_, uint64_t &index_);

    std::map<std::string, std::string>
    disambiguate_names(const std::vector<std::string> &files_);

    std::string status_label(TestStatus status_);

    std::string percent_of(std::chrono::nanoseconds duration_,
                           std::chrono::nanoseconds total_);

    std::string
    render_table(const std::vector<std::string> &headers_,
                 const std::vector<std::vector<std::string>> &rows_);
} // namespace

namespace probare
{
    std::string report_markdown(const TestSummary &summary_)
    {
        const auto grouped{group_results(summary_)};

        std::vector<std::string> files;
        files.reserve(grouped.size());
        for (const auto &[file, group] : grouped) {
            files.push_back(file);
        }
        const auto names{disambiguate_names(files)};

        std::ostringstream oss;
        oss << "# Test Report\n\n";

        std::size_t total{};
        for (const auto &[file, group] : grouped) {
            total += group.plain.size();
            for (const auto &[param_group, instances] : group.param_groups) {
                total += instances.size();
            }
        }

        oss << render_table(
            {"Tests", "Passed", "Warnings", "Errors", "Duration"},
            {{std::to_string(total), std::to_string(summary_.success.load()),
              std::to_string(summary_.warnings.load()),
              std::to_string(summary_.error.load()),
              format_duration(summary_.duration)}});
        oss << '\n';

        if (!grouped.empty()) {
            oss << "## Files\n\n";

            std::vector<std::vector<std::string>> rows;
            rows.reserve(grouped.size());
            for (const auto &[file, group] : grouped) {
                std::size_t tests{group.plain.size()};
                std::size_t passed{};
                std::size_t errors{};
                uint64_t warnings{};
                std::chrono::nanoseconds duration{};

                const auto accumulate{[&](const TestResult &result_) {
                    switch (result_.status) {
                    case TestStatus::PASSED:
                        ++passed;
                        break;
                    case TestStatus::FAILED:
                        ++errors;
                        break;
                    case TestStatus::WARNED:
                    case TestStatus::NOT_RUN:
                        break;
                    }
                    warnings += result_.warnings;
                    duration += result_.duration;
                }};

                for (const auto &result : group.plain) {
                    accumulate(*result);
                }
                for (const auto &[param_group, instances] :
                     group.param_groups) {
                    tests += instances.size();
                    for (const auto &instance : instances) {
                        accumulate(*instance.result);
                    }
                }

                rows.push_back(
                    {names.at(file), std::to_string(tests),
                     std::to_string(passed), std::to_string(warnings),
                     std::to_string(errors), format_duration(duration),
                     percent_of(duration, summary_.duration)});
            }

            oss << render_table({"File", "Tests", "Passed", "Warnings",
                                 "Errors", "Duration", "% of total"},
                                rows);
            oss << '\n';
        }

        for (const auto &[file, group] : grouped) {
            oss << "## " << names.at(file) << "\n\n";

            if (!group.plain.empty()) {
                std::vector<const TestResult *> sorted{group.plain};
                std::sort(
                    sorted.begin(), sorted.end(),
                    [](const TestResult *left_, const TestResult *right_) {
                        return left_->name < right_->name;
                    });

                std::vector<std::vector<std::string>> rows;
                rows.reserve(sorted.size());
                for (const auto &result : sorted) {
                    rows.push_back(
                        {result->name, status_label(result->status),
                         format_duration(result->duration),
                         percent_of(result->duration, summary_.duration),
                         std::to_string(result->warnings)});
                }

                oss << render_table(
                    {"Test", "Status", "Duration", "% of total", "Warnings"},
                    rows);
                oss << '\n';
            }

            for (const auto &[param_group, instances] : group.param_groups) {
                oss << "### " << param_group << "\n\n";

                std::vector<Instance> sorted{instances};
                std::sort(sorted.begin(), sorted.end(),
                          [](const Instance &left_, const Instance &right_) {
                              return left_.index < right_.index;
                          });

                std::vector<std::vector<std::string>> rows;
                rows.reserve(sorted.size());
                for (const auto &instance : sorted) {
                    rows.push_back({std::to_string(instance.index),
                                    status_label(instance.result->status),
                                    format_duration(instance.result->duration),
                                    percent_of(instance.result->duration,
                                               summary_.duration),
                                    std::to_string(instance.result->warnings)});
                }

                oss << render_table(
                    {"Index", "Status", "Duration", "% of total", "Warnings"},
                    rows);
                oss << '\n';
            }
        }

        return oss.str();
    }
} // namespace probare

namespace
{
    std::map<std::string, FileGroup> group_results(const TestSummary &summary_)
    {
        std::map<std::string, FileGroup> grouped;
        for (const auto &result : summary_.results) {
            if (result.status == TestStatus::NOT_RUN) {
                continue;
            }

            auto &group{grouped[result.file]};
            std::string test;
            std::string provider;
            uint64_t index{};
            if (parse_instance_name(result.name, test, provider, index)) {
                group.param_groups[test + '/' + provider].push_back(
                    Instance{index, &result});
            } else {
                group.plain.push_back(&result);
            }
        }
        return grouped;
    }

    bool parse_instance_name(std::string_view name_, std::string &test_,
                             std::string &provider_, uint64_t &index_)
    {
        if (!name_.ends_with(']')) {
            return false;
        }

        const auto bracket{name_.find_last_of('[')};
        if (bracket == std::string_view::npos || bracket == 0) {
            return false;
        }

        const auto slash{name_.find_last_of('/')};
        if (slash == std::string_view::npos || slash > bracket) {
            return false;
        }

        const std::string_view index_text{
            name_.substr(bracket + 1, name_.size() - bracket - 2)};
        if (index_text.empty()) {
            return false;
        }

        uint64_t index{};
        const auto *begin{index_text.data()};
        const auto *end{begin + index_text.size()};
        const auto [pointer, error]{std::from_chars(begin, end, index)};
        if (error != std::errc{} || pointer != end) {
            return false;
        }

        test_ = std::string{name_.substr(0, slash)};
        provider_ = std::string{name_.substr(slash + 1, bracket - slash - 1)};
        index_ = index;
        return true;
    }

    std::map<std::string, std::string>
    disambiguate_names(const std::vector<std::string> &files_)
    {
        std::vector<std::vector<std::string_view>> components;
        components.reserve(files_.size());
        for (const auto &file : files_) {
            std::vector<std::string_view> parts;
            std::string_view path{file};
            std::size_t start{};
            while (true) {
                const auto slash{path.find('/', start)};
                if (slash == std::string_view::npos) {
                    parts.emplace_back(path.substr(start));
                    break;
                }
                parts.emplace_back(path.substr(start, slash - start));
                start = slash + 1;
            }
            components.emplace_back(std::move(parts));
        }

        const auto display{
            [&components](std::size_t file_index_, std::size_t depth_) {
                const auto &parts{components[file_index_]};
                const std::size_t start{
                    parts.size() > depth_ ? parts.size() - depth_ : 0};

                std::string out;
                for (std::size_t part{start}; part < parts.size(); ++part) {
                    if (part > start) {
                        out += '/';
                    }
                    out += parts[part];
                }
                return out;
            }};

        std::vector<std::size_t> depth(files_.size(), 1);
        while (true) {
            std::map<std::string, std::vector<std::size_t>> groups;
            for (std::size_t file_index{0}; file_index < files_.size();
                 ++file_index) {
                groups[display(file_index, depth[file_index])].push_back(
                    file_index);
            }

            bool collided{false};
            for (const auto &[name, members] : groups) {
                if (members.size() < 2) {
                    continue;
                }
                collided = true;
                for (const std::size_t member : members) {
                    if (depth[member] < components[member].size()) {
                        ++depth[member];
                    }
                }
            }

            if (!collided) {
                break;
            }
        }

        std::map<std::string, std::string> names;
        for (std::size_t file_index{0}; file_index < files_.size();
             ++file_index) {
            names[files_[file_index]] = display(file_index, depth[file_index]);
        }
        return names;
    }

    std::string status_label(TestStatus status_)
    {
        switch (status_) {
        case TestStatus::PASSED:
            return "PASS";
        case TestStatus::WARNED:
            return "WARN";
        case TestStatus::FAILED:
            return "FAIL";
        case TestStatus::NOT_RUN:
            break;
        }
        return "SKIP";
    }

    std::string percent_of(std::chrono::nanoseconds duration_,
                           std::chrono::nanoseconds total_)
    {
        if (total_.count() == 0) {
            return "0.0%";
        }

        const double percent{100.0 * static_cast<double>(duration_.count()) /
                             static_cast<double>(total_.count())};
        return std::format("{:.1f}%", percent);
    }

    std::string render_table(const std::vector<std::string> &headers_,
                             const std::vector<std::vector<std::string>> &rows_)
    {
        std::vector<std::size_t> widths(headers_.size(), 0);
        for (std::size_t column{0}; column < headers_.size(); ++column) {
            widths[column] = headers_[column].size();
        }
        for (const auto &row : rows_) {
            for (std::size_t column{0};
                 column < row.size() && column < widths.size(); ++column) {
                widths[column] = std::max(widths[column], row[column].size());
            }
        }

        std::ostringstream oss;
        const auto emit_row{[&oss,
                             &widths](const std::vector<std::string> &cells_) {
            oss << '|';
            for (std::size_t column{0}; column < cells_.size(); ++column) {
                oss << ' ' << cells_[column]
                    << std::string(widths[column] - cells_[column].size(), ' ')
                    << ' ' << '|';
            }
            oss << '\n';
        }};
        const auto emit_separator{[&oss, &widths]() {
            oss << '|';
            for (std::size_t column{0}; column < widths.size(); ++column) {
                oss << ' ' << std::string(widths[column], '-') << ' ' << '|';
            }
            oss << '\n';
        }};

        emit_row(headers_);
        emit_separator();
        for (const auto &row : rows_) {
            emit_row(row);
        }

        return oss.str();
    }
} // namespace
