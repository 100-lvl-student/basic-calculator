#include "calculate.h"

#include <cassert>

#include <basic_math/basic_math.h>

namespace app::detail {
    CalculateError calculate(
        const int       lhs,
        const int       rhs,
        const Operation op, /*NOLINT(readability-identifier-length)*/
        int            &result
    ) {
        using enum Operation;

        switch (op) {
            case Add:
                return basic_math::add(lhs, rhs, result);

            case Sub:
                return basic_math::sub(lhs, rhs, result);

            case Mul:
                return basic_math::mul(lhs, rhs, result);

            case Div:
                return basic_math::div(lhs, rhs, result);

            case Pow:
                return basic_math::pow(lhs, rhs, result);

            case Factorial:
                return basic_math::factorial(lhs, result);

            default:
                // NOLINTNEXTLINE(misc-static-assert)
                assert(("unexpected operation", false));

                return CalculateError::None;
        }
    }
} // namespace app::detail