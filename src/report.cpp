#include "report.hpp"

#include <format>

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

} // namespace probare
