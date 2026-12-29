#pragma once

#include "probare_core/run.hpp"

namespace probare
{
    bool parse_args(int argc_, char **argv_, probare::TestOptions &options_,
                    bool &list_, bool &help_);

    void list_tests();

    void print_usage();
} // namespace probare
