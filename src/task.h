#pragma once

#include <basic_math/error.h>

namespace app::detail {
    using CalculateError = basic_math::Error;

    enum class Operation { Add, Sub, Mul, Div, Pow, Factorial };

    enum class ParseError {
        None,

        OptionInvalid,
        ArgumentInvalid,

        LeftOperandMissing,
        LeftOperandNoValue,
        LeftOperandNotInteger,
        LeftOperandUnderflow,
        LeftOperandOverflow,
        LeftOperandDuplicated,

        RightOperandMissing,
        RightOperandNoValue,
        RightOperandNotInteger,
        RightOperandUnderflow,
        RightOperandOverflow,
        RightOperandDuplicated,

        OperationMissing,
        OperationNoValue,
        OperationInvalid,
        OperationDuplicated
    };

    struct Task {
        int       lhs;
        int       rhs;
        Operation op;

        int            result;
        CalculateError calc_err = CalculateError::None;

        bool       show_help = false;
        ParseError parse_err = ParseError::None;

        const char *app_name;
    };
} // namespace app::detail