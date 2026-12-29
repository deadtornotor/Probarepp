#pragma once

#include "summary.hpp"

#include <chrono>
#include <string>

namespace probare
{
    std::string format_duration(std::chrono::nanoseconds duration_);

    std::string report_json(const TestSummary &summary_);

    std::string report_markdown(const TestSummary &summary_);
} // namespace probare
