#pragma once

#include "task.h"

namespace app::detail {
    struct Args {
        int       lhs;
        int       rhs;
        Operation op;

        bool show_help = false;
    };

    ParseError parse(int argc, char *const argv[], Args &args);
}; // namespace app::detail