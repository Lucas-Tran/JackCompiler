#include <fstream>
#include <sstream>

#include "bin_mappings.h"

using namespace std;

namespace ASM {
    map<string, int> default_symbols = {
        {"R0",0},
        {"R1",1},
        {"R2",2},
        {"R3",3},
        {"R4",4},
        {"R5",5},
        {"R6",6},
        {"R7",7},
        {"R8",8},
        {"R9",9},
        {"R10",10},
        {"R11",11},
        {"R12",12},
        {"R13",13},
        {"R14",14},
        {"R15",15},
        {"SCREEN",16384},
        {"KBD",24576},
        {"SP",0},
        {"LCL",1},
        {"ARG",2},
        {"THIS",3},
        {"THAT",4},
    };

    int variable_index = 16;
    map<string, int> symbols;



    string find_label_name(string line, int start) {
        int i = start + 1;
        while (line[i] != ')') {
            i++;
        }
        return line.substr(start + 1, i - (start + 1));
    }

    void process_c_instruction(string& line, int start, string& dest, string& comp, string& jump) {
        dest = "null";

        bool dontJump = true;
        string component;
        int i = start;
        while (i < line.length() && line[i] != ' ' && line[i] != '/') {
            switch (line[i]) {
                case '=': {
                    dest = component;
                    component = "";
                    break;
                }
                case ';': {
                    comp = component;
                    dontJump = false;
                    component = "";
                    break;
                }
                default: {
                    component += line[i];
                }
            }
            i++;
        }
        jump = (dontJump) ? "null" : component;
        if (dontJump) {
            comp = component;
        }
    }

    void process_a_instruction(string& line, int start, int& address) {
        int i = start + 1;
        while (i < line.length() && line[i] != ' ' && line[i] != '/') {
            i += 1;
        }
        string value = line.substr(start + 1, i - (start + 1));
        try {
            size_t pos;
            address = std::stoi(value, &pos);
        }
        catch (const std::invalid_argument&) {
            if (!symbols.contains(value)) {
                symbols[value] = variable_index;
                variable_index++;
            }
            address = symbols[value];
        }
    }

    int find_valid_start(string& line) {
        size_t start = line.find_first_not_of(' ');
        if (start == string::npos) {
            start = 0;
        }
        if (start >= line.length() || line.substr(start,2) == "//") {
            return -1;
        }
        return start;
    }

    string process_line(string& line) {
        int start = find_valid_start(line);
        if (start < 0 || line[start] == '(') {
            return "";
        }
        if (line[start] == '@') {
            int address;
            process_a_instruction(line, start, address);
            string instruction = "0000000000000000";
            for (int i = 0; i < 15; i++) {
                if (address & 1) {
                    instruction[15 - i] = '1';
                }
                address >>= 1;
            }
            return instruction;
        } else {
            string dest, comp, jump;
            process_c_instruction(line, start, dest, comp, jump);
            return "111" + comp_map[comp] + dest_map[dest] + jump_map[jump];
        }
    }

    void process_file(string input_file_name, string output_file_name) {
        ifstream reader(input_file_name);
        ofstream writer(output_file_name);

        // Read labels
        symbols = default_symbols;
        int instructionNum = 0;
        while (!reader.eof()) {
            string line;
            getline(reader, line);
            int start = find_valid_start(line);
            if (start < 0) {
                continue;
            }
            if (line[start] == '(') {
                symbols[find_label_name(line, start)] = instructionNum;
            } else {
                instructionNum++;
            }
        }

        // Reset
        reader.clear();
        reader.seekg(0, std::ios::beg);

        variable_index = 16;
        while (!reader.eof()) {
            string line;
            getline(reader, line);
            string instruction = process_line(line);
            if (!instruction.empty()) {
                writer << instruction << endl;
            }
        }
        reader.close();
        writer.close();
    }
}