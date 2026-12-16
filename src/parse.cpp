#include "parse.h"

#include <cassert>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <cstring>

#include <getopt.h>

#include "task.h"

namespace app::detail {
    namespace {
        enum class OperandParseError : signed char {
            None,
            Missing,
            NoValue,
            NotInteger,
            Underflow,
            Overflow,
            Duplicated
        };

        OperandParseError parseOperand(const char *arg, int &op);

        ParseError convertToLeftOperandParseError(OperandParseError err);
        ParseError convertToRightOperandParseError(OperandParseError err);

        ParseError parseLeftOperand(const char *arg, int &op);
        ParseError parseRightOperand(const char *arg, int &op);

        ParseError parseOperation(const char *arg, Operation &op);
    } // namespace
} // namespace app::detail

namespace app::detail {
    ParseError parse(const int argc, char *const argv[], Args &args) {
        using enum ParseError;

        args.show_help = false;

        bool is_lhs_passed = false;
        bool is_rhs_passed = false;
        bool is_op_passed  = false;

        optind = 1;
        opterr = 0;

        constexpr option long_opts[] = {
            {"lhs",   required_argument, nullptr, 'l'},
            {"rhs",   required_argument, nullptr, 'r'},
            {"op",    required_argument, nullptr, 'o'},
            {"help",  no_argument,       nullptr, 'h'},
            {nullptr, 0,                 nullptr, 0  }
        };

        while (true) {
            const int opt = getopt_long(
                argc,
                argv,
                "-l:r:o:h",
                static_cast<const option *>(long_opts),
                nullptr
            );

            if (opt == -1) {
                break;
            }

            switch (opt) {
                case 'l':
                    if (is_lhs_passed) {
                        return LeftOperandDuplicated;
                    }

                    if (const auto err = parseLeftOperand(optarg, args.lhs);
                        err != None) {
                        return err;
                    }

                    is_lhs_passed = true;

                    break;

                case 'r':
                    if (is_rhs_passed) {
                        return RightOperandDuplicated;
                    }

                    if (const auto err = parseRightOperand(optarg, args.rhs);
                        err != None) {
                        return err;
                    }

                    is_rhs_passed = true;

                    break;

                case 'o':
                    if (is_op_passed) {
                        return OperationDuplicated;
                    }

                    if (const auto err = parseOperation(optarg, args.op);
                        err != None) {
                        return err;
                    }

                    is_op_passed = true;

                    break;

                case 'h':
                    args.show_help = true;
                    return None;

                case '?':
                    switch (optopt) {
                        case 'l':
                            return is_lhs_passed ? LeftOperandDuplicated
                                                 : LeftOperandNoValue;

                        case 'r':
                            return is_rhs_passed ? RightOperandDuplicated
                                                 : RightOperandNoValue;

                        case 'o':
                            return is_op_passed ? OperationDuplicated
                                                : OperationNoValue;

                        default:
                            return OptionInvalid;
                    }

                case 1:
                    return ArgumentInvalid;

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("unexpected option code", false));

                    break;
            }
        }

        if (!is_lhs_passed) {
            return LeftOperandMissing;
        }

        if (!is_op_passed) {
            return OperationMissing;
        }

        if (!is_rhs_passed && args.op != Operation::Factorial) {
            return RightOperandMissing;
        }

        return None;
    }
} // namespace app::detail

namespace app::detail {
    namespace {
        OperandParseError parseOperand(const char *const arg, int &op) {
            using enum OperandParseError;

            if (arg == nullptr || strlen(arg) == 0) {
                return Missing;
            }

            errno = 0;

            char      *end; // NOLINT(cppcoreguidelines-init-variables)
            const auto long_op = strtol(arg, &end, 10);

            if (end == arg || *end != '\0') {
                return NotInteger;
            }

            if (long_op < 0 && (errno == ERANGE || long_op < INT_MIN)) {
                return Underflow;
            }

            if (long_op > 0 && (errno == ERANGE || long_op > INT_MAX)) {
                return Overflow;
            }

            op = static_cast<int>(long_op);

            return None;
        }

        ParseError convertToLeftOperandParseError(const OperandParseError err) {
            using enum OperandParseError;

            switch (err) {
                case None:
                    return ParseError::None;

                case Missing:
                    return ParseError::LeftOperandMissing;

                case NoValue:
                    return ParseError::LeftOperandNoValue;

                case NotInteger:
                    return ParseError::LeftOperandNotInteger;

                case Underflow:
                    return ParseError::LeftOperandUnderflow;

                case Overflow:
                    return ParseError::LeftOperandOverflow;

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("invalid conversion", false));

                    return ParseError::None;
            }
        }

        ParseError convertToRightOperandParseError(const OperandParseError err
        ) {
            using enum OperandParseError;

            switch (err) {
                case None:
                    return ParseError::None;

                case Missing:
                    return ParseError::RightOperandMissing;

                case NoValue:
                    return ParseError::RightOperandNoValue;

                case NotInteger:
                    return ParseError::RightOperandNotInteger;

                case Underflow:
                    return ParseError::RightOperandUnderflow;

                case Overflow:
                    return ParseError::RightOperandOverflow;

                default:
                    // NOLINTNEXTLINE(misc-static-assert)
                    assert(("invalid conversion", false));

                    return ParseError::None;
            }
        }

        ParseError parseLeftOperand(const char *const arg, int &op) {
            return convertToLeftOperandParseError(parseOperand(arg, op));
        }

        ParseError parseRightOperand(const char *const arg, int &op) {
            return convertToRightOperandParseError(parseOperand(arg, op));
        }

        ParseError parseOperation(const char *const arg, Operation &op) {
            using enum ParseError;
            using enum Operation;

            if (arg == nullptr) {
                return OperationNoValue;
            }

            const auto len = strlen(arg);

            if (len == 0) {
                return OperationNoValue;
            }

            if (len > 1) {
                return OperationInvalid;
            }

            switch (arg[0]) {
                case '+':
                    op = Add;
                    break;

                case '-':
                    op = Sub;
                    break;

                case '*':
                    op = Mul;
                    break;

                case '/':
                    op = Div;
                    break;

                case '^':
                    op = Pow;
                    break;

                case '!':
                    op = Factorial;
                    break;

                default:
                    return OperationInvalid;
            }

            return None;
        }
    } // namespace
} // namespace app::detail