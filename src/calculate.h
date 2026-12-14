#pragma once

#include "task.h"

namespace app::detail {
    CalculateError calculate(int lhs, int rhs, Operation op, int &result);
}