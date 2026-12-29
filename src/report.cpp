#include "report.hpp"
#include "summary.hpp"

#include <format>
#include <sstream>
#include <vector>

using ::probare::TestResult;
using ::probare::TestStatus;

namespace
{
    static constexpr size_t indent_width{4};

    std::string report_json(const TestResult &result_, size_t indent_);
    std::string report_json(const std::vector<TestResult> &results_,
                            size_t indent_);

    std::string json_quote(const std::string &value_);
    char status_name(TestStatus status_);

} // namespace

namespace probare
{

    std::string format_duration(std::chrono::nanoseconds duration_)
    {
        // Decompose into h/m/s/ms/µs/ns components. divisors in nanoseconds.
        const auto total = duration_.count();
        const auto hours = total / 3'600'000'000'000LL;
        const auto minutes = (total / 60'000'000'000LL) % 60;
        const auto seconds = (total / 1'000'000'000LL) % 60;
        const auto millis = (total / 1'000'000LL) % 1000;
        const auto micros = (total / 1'000LL) % 1000;
        const auto nanos = total % 1'000LL;

        std::string out{};
        const auto append = [&out](auto value_, const char *unit_) {
            if (!value_) {
                return;
            }
            if (!out.empty()) {
                out += ' ';
            }
            out += std::format("{}{}", value_, unit_);
        };

        append(hours, "h");
        append(minutes, "m");
        append(seconds, "s");
        append(millis, "ms");
        append(micros, "\u03BCs");
        append(nanos, "ns");

        return out.empty() ? "0ns" : out;
    }

    std::string report_json(const TestSummary &summary_)
    {
        return std::format(
            "{{\n"
            "{}\"success\": {},\n"
            "{}\"warnings\": {},\n"
            "{}\"errors\": {},\n"
            "{}\"duration_ns\": {},\n"
            "{}\"results\":\n"
            "{}"
            "}}",
            std::string(indent_width, ' '), summary_.success.load(),
            std::string(indent_width, ' '), summary_.warnings.load(),
            std::string(indent_width, ' '), summary_.error.load(),
            std::string(indent_width, ' '), summary_.duration.count(),
            std::string(indent_width, ' '), ::report_json(summary_.results, 1));
    }

    std::string report_markdown(const TestSummary & /*summary_*/)
    {
        return "";
    }

} // namespace probare
namespace
{
    std::string report_json(const std::vector<TestResult> &results_,
                            size_t indent_)
    {
        const std::string indent(indent_width * indent_, ' ');

        std::ostringstream oss;
        oss << indent << '[';
        bool first{true};
        for (const auto &result : results_) {
            oss << (first ? "\n" : ",\n");
            oss << report_json(result, indent_ + 1);
            first = false;
        }
        oss << '\n' << indent << "]\n";

        return oss.str();
    }

    std::string report_json(const TestResult &result_, size_t indent_)
    {
        return std::format("{}{{\n"
                           "{}\"file\": {},\n"
                           "{}\"name\": {},\n"
                           "{}\"duration_ns\": {},\n"
                           "{}\"warnings\": {},\n"
                           "{}\"status\": \"{}\"\n"
                           "{}}}",
                           std::string(indent_width * indent_, ' '),
                           std::string(indent_width * (indent_ + 1), ' '),
                           json_quote(result_.file),
                           std::string(indent_width * (indent_ + 1), ' '),
                           json_quote(result_.name),
                           std::string(indent_width * (indent_ + 1), ' '),
                           result_.duration.count(),
                           std::string(indent_width * (indent_ + 1), ' '),
                           result_.warnings,
                           std::string(indent_width * (indent_ + 1), ' '),
                           status_name(result_.status),
                           std::string(indent_width * indent_, ' '));
    }

    std::string json_quote(const std::string &value_)
    {
        std::string out{};
        out.reserve(value_.size() + 2);
        out += '"';
        for (const char character : value_) {
            if (character == '"' || character == '\\') {
                out += '\\';
            }
            out += character;
        }
        out += '"';
        return out;
    }

    char status_name(TestStatus status_)
    {
        switch (status_) {
        case TestStatus::PASSED:
            return 'P';
        case TestStatus::WARNED:
            return 'W';
        case TestStatus::FAILED:
            return 'F';
        case TestStatus::NOT_RUN:
            break;
        }
        return 'N';
    }
} // namespace
