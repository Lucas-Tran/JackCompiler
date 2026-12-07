#ifndef JACK_COMPILER_HACK_PERFORMANCE_H
#define JACK_COMPILER_HACK_PERFORMANCE_H

#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../bin_mappings.h"

namespace hack_perf {
    using Word = uint16_t;

    inline void require(bool condition, const std::string &message) {
        if (!condition) throw std::runtime_error(message);
    }

    struct TemporaryDirectory {
        std::filesystem::path path = std::filesystem::temp_directory_path() /
            ("jack-vm-perf-" + std::to_string(
                std::chrono::steady_clock::now().time_since_epoch().count()));

        TemporaryDirectory() {
            require(std::filesystem::create_directory(path), "Cannot create performance directory");
        }

        ~TemporaryDirectory() {
            std::error_code error;
            std::filesystem::remove_all(path, error);
            if (error) std::cerr << "Performance cleanup failed: " << error.message() << '\n';
        }
    };

    inline std::vector<Word> assemble(const std::string &source) {
        std::unordered_map<std::string, int> symbols = {
            {"SP", 0}, {"LCL", 1}, {"ARG", 2}, {"THIS", 3}, {"THAT", 4},
            {"SCREEN", 16384}, {"KBD", 24576}
        };
        for (int i = 0; i < 16; ++i) symbols["R" + std::to_string(i)] = i;
        std::vector<std::string> lines;
        std::istringstream input(source);
        std::string line;
        while (std::getline(input, line)) {
            line = line.substr(0, line.find("//"));
            const auto start = line.find_first_not_of(" \t\r");
            if (start == std::string::npos) continue;
            line = line.substr(start, line.find_last_not_of(" \t\r") - start + 1);
            if (line.front() == '(') {
                require(line.back() == ')', "Malformed assembly label");
                require(symbols.emplace(line.substr(1, line.size() - 2), lines.size()).second,
                        "Duplicate assembly label: " + line);
            } else {
                lines.push_back(line);
            }
        }
        int nextVariable = 16;
        std::vector<Word> rom;
        for (const auto &instruction : lines) {
            if (instruction.front() == '@') {
                const auto operand = instruction.substr(1);
                require(!operand.empty(), "Empty A instruction");
                int address;
                if (operand.find_first_not_of("0123456789") == std::string::npos) {
                    address = std::stoi(operand);
                } else {
                    const auto [symbol, inserted] = symbols.emplace(operand, nextVariable);
                    if (inserted) ++nextVariable;
                    address = symbol->second;
                }
                require(address >= 0 && address < 32768, "A instruction out of range");
                rom.push_back(static_cast<Word>(address));
                continue;
            }
            const auto equals = instruction.find('=');
            const auto semicolon = instruction.find(';');
            const auto compStart = equals == std::string::npos ? 0 : equals + 1;
            const auto dest = equals == std::string::npos ? "null" : instruction.substr(0, equals);
            const auto comp = instruction.substr(compStart, semicolon == std::string::npos
                ? std::string::npos : semicolon - compStart);
            const auto jump = semicolon == std::string::npos ? "null" : instruction.substr(semicolon + 1);
            require(dest_map.contains(dest) && comp_map.contains(comp) && jump_map.contains(jump),
                    "Invalid Hack instruction: " + instruction);
            rom.push_back(static_cast<Word>(std::stoul(
                "111" + comp_map.at(comp) + dest_map.at(dest) + jump_map.at(jump), nullptr, 2)));
        }
        return rom;
    }

    struct Machine {
        std::array<Word, 32768> ram{};
        Word a = 0;
        Word d = 0;
        size_t pc = 0;
        size_t cycles = 0;

        Machine() {
            ram[0] = 256;
            ram[1] = 300;
            ram[2] = 400;
            ram[3] = 3000;
            ram[4] = 3010;
            ram[255] = 12345;
        }

        void run(const std::vector<Word> &rom) {
            while (pc < rom.size()) {
                require(cycles++ < 1000000, "Hack execution did not terminate");
                const Word instruction = rom[pc];
                if ((instruction & 0x8000) == 0) {
                    a = instruction;
                    ++pc;
                    continue;
                }
                require((instruction & 0xe000) == 0xe000, "Invalid C instruction prefix");
                const Word oldA = a;
                Word x = d;
                Word y = (instruction & 0x1000) ? ram[oldA & 0x7fff] : oldA;
                if (instruction & 0x0800) x = 0;
                if (instruction & 0x0400) x = static_cast<Word>(~x);
                if (instruction & 0x0200) y = 0;
                if (instruction & 0x0100) y = static_cast<Word>(~y);
                Word result = (instruction & 0x0080) ? static_cast<Word>(x + y) : (x & y);
                if (instruction & 0x0040) result = static_cast<Word>(~result);
                if (instruction & 0x0008) ram[oldA & 0x7fff] = result;
                if (instruction & 0x0010) d = result;
                if (instruction & 0x0020) a = result;
                const bool negative = (result & 0x8000) != 0;
                const bool zero = result == 0;
                const int jump = instruction & 7;
                const bool taken = (negative && (jump & 4)) || (zero && (jump & 2)) ||
                    (!negative && !zero && (jump & 1));
                pc = taken ? (oldA & 0x7fff) : pc + 1;
            }
        }
    };

    inline std::vector<std::pair<std::string, std::string>> benchmarkPrograms() {
        std::vector<std::pair<std::string, std::string>> programs;
        std::string arithmetic;
        for (int i = 0; i < 40; ++i) {
            arithmetic += "push constant 17\npush constant 5\nsub\nneg\nnot\n";
            if (i != 0) arithmetic += "add\n";
        }
        programs.emplace_back("arithmetic", arithmetic);
        std::string memory;
        for (int i = 0; i < 40; ++i) memory +=
            "push constant 17\npop temp 0\npush temp 0\npop pointer 0\n";
        programs.emplace_back("memory", memory);
        std::string calls;
        for (int i = 0; i < 20; ++i) calls += "call Bench.run 0\npop temp 0\n";
        calls += "goto END\nfunction Bench.run 0\npush constant 42\nreturn\nlabel END\n";
        programs.emplace_back("calls", calls);
        return programs;
    }
}

#endif
