#include "print.h"

#include <cassert>
#include <cstddef>
#include <cstdio>

namespace app::detail {
    namespace {
        const char *getParseErrorMessage(ParseError err);
        const char *getCalculateErrorMessage(CalculateError err);

        size_t getOperandString(int op, char *str, size_t cap);
        char   getOperationChar(Operation op);

        size_t getExpressionString(
            int lhs, int rhs, Operation op, char *str, size_t cap
        );

        void printErrorMessage(
            const char *const context[], size_t size, const char *msg
        );
    } // namespace
} // namespace app::detail

namespace app::detail {
    void printParseErrorMessage(
        const char *const app_name, const ParseError err
    ) {
        assert(("invalid argument", app_name != nullptr));

        printErrorMessage(&app_name, 1, getParseErrorMessage(err));
    }

    void printCalculateErrorMessage(
        const char *const    app_name,
        const int            lhs,
        const int            rhs,
        const Operation      op,
        const CalculateError err
    ) {
        assert(("invalid argument", app_name != nullptr));

        const auto expr_len = getExpressionString(lhs, rhs, op, nullptr, 0) + 1;
        char *const expr    = new char[expr_len];

        getExpressionString(lhs, rhs, op, expr, expr_len);

        const char *const context[] = {app_name, expr};
        printErrorMessage(
            static_cast<const char *const *>(context),
            2,
            getCalculateErrorMessage(err)
        );

        delete[] expr;
    }

    void printCalculateResult(
        const int lhs, const int rhs, const Operation op, const int result
    ) {
        const auto expr_len = getExpressionString(lhs, rhs, op, nullptr, 0) + 1;
        char *const expr    = new char[expr_len];

        getExpressionString(lhs, rhs, op, expr, expr_len);

        printf("%s = %d\n", expr, result);

        delete[] expr;
    }

    void printHelp(const char *const app_name) {
        assert(("invalid argument", app_name != nullptr));

        printf(
            "Usage:\n"
            "\t%s --lhs <value> --rhs <value> --op <operation>\n"
            "\n"
            "Options:\n"
            "\t-l, --lhs   Specify integer left operand.\n"
            "\t-r, --rhs   Specify integer right operand.\n"
            "\t-o, --op    Specify operation to perform.\n"
            "\t--help      Display this information.\n"
            "\n"
            "Operations:\n"
            "\t+    addition        (lhs + rhs)\n"
            "\t-    subtraction     (lhs - rhs)\n"
            "\t*    multiplication  (lhs * rhs)\n"
            "\t/    division        (lhs / rhs)\n"
            "\t^    exponentiation  (lhs ^ rhs)\n"
            "\t!    factorial       (lhs!)\n",

            app_name
        );

        fputs("\nExamples of use:\n", stdout);

        constexpr const char *const examples[] = {
            "\t%s --lhs 16 --rhs 49 --op '*'\n",
            "\t%s --lhs 45 --rhs 7 --op ^\n",
            "\t%s --lhs 8 --op !\n"
        };

        for (const auto *const example : examples) {
            printf(example, app_name);
        }
    }
} // namespace app::detail

namespace app::detail {
    namespace {
        const char *getParseErrorMessage(const ParseError err) {
            using enum ParseError;

            switch (err) {
                case None:
                    return "no error";

                case OptionInvalid:
                    return "unknown or invalid command-line option";

                case ArgumentInvalid:
                    return "no arguments expected";

                case LeftOperandMissing:
                    return "missing required option --lhs";

                case LeftOperandNoValue:
                    return "option --lhs requires a value";

                case LeftOperandNotInteger:
                    return "value of --lhs must be an integer";

                case LeftOperandUnderflow:
                    return "value of --lhs is below the minimum allowed value";

                case LeftOperandOverflow:
                    return "value of --lhs exceeds the maximum allowed value";

                case LeftOperandDuplicated:
                    return "option --lhs specified more than once";

                case RightOperandMissing:
                    return "missing required option --rhs";

                case RightOperandNoValue:
                    return "option --rhs requires a value";

                case RightOperandNotInteger:
                    return "value of --rhs must be an integer";

                case RightOperandUnderflow:
                    return "value of --rhs is below the minimum allowed value";

                case RightOperandOverflow:
                    return "value of --rhs exceeds the maximum allowed value";

                case RightOperandDuplicated:
                    return "option --rhs specified more than once";

                case OperationMissing:
                    return "missing required option --op";

                case OperationNoValue:
                    return "option --op requires a value";

                case OperationInvalid:
                    return "unknown or invalid value for option --op";

                case OperationDuplicated:
                    return "option --op specified more than once";

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("unexpected error", false));

                    return "unknown error";
            }
        }

        const char *getCalculateErrorMessage(const CalculateError err) {
            using enum CalculateError;

            switch (err) {
                case None:
                    return "no error";

                case Underflow:
                    return "result is below the minimum representable value";

                case Overflow:
                    return "result exceeds the maximum representable value";

                case DivisionByZero:
                    return "division by zero";

                case NegativeExponent:
                    return "exponent must be non-negative";

                case NegativeFactorialArgument:
                    return "factorial argument must be non-negative";

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("unexpected error", false));

                    return "unknown error";
            }
        }

        size_t getOperandString(
            const int op, char *const str, const size_t cap
        ) {
            assert(("invalid arguments", str != nullptr || cap == 0));

            const auto len = (op < 0) ? snprintf(str, cap, "(%d)", op)
                                      : snprintf(str, cap, "%d", op);

            assert(("string formatting failed", len >= 0));

            return len;
        }

        char getOperationChar(const Operation op) {
            using enum Operation;

            switch (op) {
                case Add:
                    return '+';

                case Sub:
                    return '-';

                case Mul:
                    return '*';

                case Div:
                    return '/';

                case Pow:
                    return '^';

                case Factorial:
                    return '!';

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("unexpected operation", false));

                    return '\0';
            }
        }

        size_t getExpressionString(
            const int       lhs,
            const int       rhs,
            const Operation op,
            char *const     str,
            const size_t    cap
        ) {
            assert(("invalid arguments", str != nullptr || cap == 0));

            const auto  lhs_len = getOperandString(lhs, nullptr, 0) + 1;
            char *const lhs_str = new char[lhs_len];

            getOperandString(lhs, lhs_str, lhs_len);

            const auto  rhs_len = getOperandString(rhs, nullptr, 0) + 1;
            char *const rhs_str = new char[rhs_len];

            getOperandString(rhs, rhs_str, rhs_len);

            int len; // NOLINT(cppcoreguidelines-init-variables)
            switch (op) {
                case Operation::Factorial:
                    len = snprintf(
                        str, cap, "%s%c", lhs_str, getOperationChar(op)
                    );

                    break;

                default:
                    len = snprintf(
                        str,
                        cap,
                        "%s %c %s",
                        lhs_str,
                        getOperationChar(op),
                        rhs_str
                    );

                    break;
            }

            assert(("string formatting failed", len >= 0));

            delete[] lhs_str;
            delete[] rhs_str;

            return len;
        }

        void printErrorMessage(
            const char *const context[],
            const size_t      size,
            const char *const msg
        ) {
            assert(("invalid arguments", context != nullptr || size == 0));
            assert(("invalid argument", msg != nullptr));

            for (size_t i = 0; i < size; ++i) {
                assert(("invalid argument", context[i] != nullptr));

                fprintf(stderr, "%s: ", context[i]);
            }

            fprintf(stderr, "%s\n", msg);
        }
    } // namespace
} // namespace app::detail