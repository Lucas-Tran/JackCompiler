#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "hack_performance.h"

namespace VM {
    void translate(std::ifstream &reader, std::ofstream &writer);
    void process_directory(std::string dir_path, std::string assem_file_stem);
}

namespace {
    using hack_perf::assemble;
    using hack_perf::Machine;
    using hack_perf::require;

    struct Workspace : hack_perf::TemporaryDirectory {
        std::string translate(const std::string &source, bool directory = false) const {
            const auto input = path / "Main.vm";
            const auto output = path / "result.asm";
            {
                std::ofstream file(input);
                file << source;
                require(file.good(), "Cannot write VM fixture");
            }
            if (directory) {
                VM::process_directory(path.string(), (path / "result").string());
            } else {
                std::ifstream reader(input);
                std::ofstream writer(output);
                VM::translate(reader, writer);
                require(writer.good(), "Cannot write assembly fixture");
            }
            std::ifstream result(output);
            require(result.good(), "Cannot read assembly fixture");
            return {std::istreambuf_iterator<char>(result), std::istreambuf_iterator<char>()};
        }
    };

    void reportCommandCounts(const Workspace &workspace) {
        const std::vector<std::string> commands = {
            "add", "sub", "and", "or", "neg", "not", "eq", "gt", "lt",
            "push constant 0", "push constant 1", "push constant 2",
            "push local 0", "push local 1", "push local 2", "push local 3",
            "pop temp 0", "pop local 0", "pop local 3", "pop local 5", "pop local 6",
            "if-goto CHECK", "call Example.run 0", "return"
        };
        for (const auto &command : commands) {
            const auto rom = assemble(workspace.translate(command + "\n"));
            std::cout << command << ": ROM=" << rom.size() << '\n';
        }
    }

    void reportBenchmarks(const Workspace &workspace) {
        for (const auto &[name, source] : hack_perf::benchmarkPrograms()) {
            const auto rom = assemble(workspace.translate(source, true));
            Machine cpu;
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
        std::cerr << "VM translator performance report failed: " << error.what() << '\n';
        return 1;
    }
}
