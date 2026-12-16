#include "app.h"

#include "calculate.h"
#include "parse.h"
#include "print.h"
#include "task.h"

namespace app::detail {
    namespace {
        void makeTask(int argc, char *const argv[], Task &task);
        void makeCalculate(Task &task);
        void printResult(const Task &task);

        int getExitCode(const Task &task);
    } // namespace
} // namespace app::detail

namespace app {
    int run(int argc, char *const argv[]) {
        detail::Task task{};

        detail::makeTask(argc, argv, task);
        detail::makeCalculate(task);
        detail::printResult(task);

        return detail::getExitCode(task);
    }
}; // namespace app

namespace app::detail {
    namespace {
        void makeTask(const int argc, char *const argv[], Task &task) {
            task.app_name = argv[0];

            Args args{};
            task.parse_err = parse(argc, argv, args);
            task.show_help = args.show_help;

            if (task.parse_err == ParseError::None && !task.show_help) {
                task.lhs = args.lhs;
                task.rhs = args.rhs;
                task.op  = args.op;
            }
        }

        void makeCalculate(Task &task) {
            if (task.parse_err != ParseError::None || task.show_help) {
                return;
            }

            task.calc_err = calculate(task.lhs, task.rhs, task.op, task.result);
        }

        void printResult(const Task &task) {
            if (task.show_help) {
                printHelp(task.app_name);
                return;
            }

            if (task.parse_err != ParseError::None) {
                printParseErrorMessage(task.app_name, task.parse_err);
                return;
            }

            if (task.calc_err != CalculateError::None) {
                printCalculateErrorMessage(
                    task.app_name, task.lhs, task.rhs, task.op, task.calc_err
                );

                return;
            }

            printCalculateResult(task.lhs, task.rhs, task.op, task.result);
        }

        int getExitCode(const Task &task) {
            if (task.parse_err != ParseError::None) {
                return -1;
            }

            if (task.calc_err != CalculateError::None) {
                return -2;
            }

            return 0;
        }
    } // namespace
} // namespace app::detail