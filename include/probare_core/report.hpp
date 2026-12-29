#pragma once

#include "summary.hpp"

#include <chrono>
#include <string>

namespace probare
{
    std::string format_duration(std::chrono::nanoseconds duration_);

} // namespace probare
