#pragma once

#include "task.h"

namespace app::detail {
    void printParseErrorMessage(const char *app_name, ParseError err);
    void printCalculateErrorMessage(
        const char *app_name, int lhs, int rhs, Operation op, CalculateError err
    );

    void printCalculateResult(int lhs, int rhs, Operation op, int result);

    void printHelp(const char *app_name);
} // namespace app::detail