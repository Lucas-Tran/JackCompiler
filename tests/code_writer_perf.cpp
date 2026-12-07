#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include "../code_writer.h"
#include "hack_performance.h"

namespace {
    struct Workspace : hack_perf::TemporaryDirectory {
        std::string translate(const std::string &source, bool initialize = false) const {
            const auto inputPath = path / "Perf.vm";
            const auto outputPath = path / "result.asm";
            {
                std::ofstream input(inputPath);
                input << source;
                hack_perf::require(input.good(), "Cannot write performance fixture");
            }
            {
                code_writer writer(outputPath.string());
                writer.set_file_name("Perf");
                if (initialize) writer.write_init();
                parser input(inputPath.string());
                while (input.has_more_commands()) {
                    input.advance();
                    switch (input.command_type()) {
                        case C_ARITHMETIC:
                            writer.write_arithmetic(input.arg1());
                            break;
                        case C_PUSH:
                        case C_POP:
                            writer.write_push_pop(input.command_type(), input.arg1(), input.arg2());
                            break;
                        case C_LABEL:
                            writer.write_label(input.arg1());
                            break;
                        case C_GOTO:
                            writer.write_goto(input.arg1());
                            break;
                        case C_IF:
                            writer.write_if(input.arg1());
                            break;
                        case C_FUNCTION:
                            writer.write_function(input.arg1(), input.arg2());
                            break;
                        case C_CALL:
                            writer.write_call(input.arg1(), input.arg2());
                            break;
                        case C_RETURN:
                            writer.write_return();
                            break;
                        default:
                            throw std::runtime_error("Unsupported performance fixture command");
                    }
                }
            }
            std::ifstream output(outputPath);
            hack_perf::require(output.good(), "Cannot read performance assembly");
            return {std::istreambuf_iterator<char>(output), std::istreambuf_iterator<char>()};
        }
    };

    void reportCommandCounts(const Workspace &workspace) {
        const std::vector<std::string> commands = {
            "add", "sub", "and", "or", "neg", "not", "eq", "gt", "lt",
            "push constant 0", "push constant 1", "push constant 2",
            "push local 0", "push local 1", "push local 2", "push local 3",
            "pop temp 0", "pop local 0", "pop local 3", "pop local 5", "pop local 6",
            "push pointer 0", "pop pointer 0", "push static 0", "pop static 0",
            "if-goto CHECK", "call Example.run 0", "return",
            "function Example.run 0", "function Example.run 1", "function Example.run 16"
        };
        std::cout << "Command ROM counts (call/return sites exclude shared runtime):\n";
        for (const auto &command : commands) {
            const auto rom = hack_perf::assemble(workspace.translate(command + "\n"));
            std::cout << command << ": ROM=" << rom.size() << '\n';
        }
        const auto runtime = hack_perf::assemble(workspace.translate("", true));
        std::cout << "bootstrap/shared runtime: ROM=" << runtime.size() << '\n';
    }

    void reportBenchmarks(const Workspace &workspace) {
        std::cout << "Workloads (include bootstrap/shared runtime ROM and executed cycles):\n";
        for (const auto &[name, source] : hack_perf::benchmarkPrograms()) {
            const auto rom = hack_perf::assemble(
                workspace.translate("function Sys.init 0\n" + source, true));
            hack_perf::Machine cpu;
            cpu.run(rom);
            std::cout << name << ": ROM=" << rom.size() << ", cycles=" << cpu.cycles << '\n';
        }
    }
}

int main() {
    try {
        Workspace workspace;
        reportCommandCounts(workspace);
        reportBenchmarks(workspace);
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "Code writer performance report failed: " << error.what() << '\n';
        return 1;
    }
}
