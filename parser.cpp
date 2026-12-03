#include "parser.h"
#include <sstream>

parser::parser(std::string input_path): input(input_path) {
    size_t i;
    do {
        if (input.eof()) {
            input.clear();
            break;
        }
        std::getline(input, next_line);
        i = next_line.find_first_not_of(' ');
    } while (next_line.empty() || (next_line[i] == '/' && next_line[i + 1] == '/'));
}

parser::~parser() {
    input.close();
}

bool parser::has_more_commands() {
    return !next_line.empty();
}

void parser::advance() {
    std::stringstream ss(next_line);
    std::string type;
    ss >> type;
    if (type == "push") {
        cmd = C_PUSH;
        ss >> a1 >> a2;
    } else if (type == "pop") {
        cmd = C_POP;
        ss >> a1 >> a2;
    } else if (type == "label") {
        cmd = C_LABEL;
        ss >> a1;
    } else if (type == "goto") {
        cmd = C_GOTO;
        ss >> a1;
    } else if (type == "if-goto") {
        cmd = C_IF;
        ss >> a1;
    } else if (type == "function") {
        cmd = C_FUNCTION;
        ss >> a1 >> a2;
    } else if (type == "return") {
        cmd = C_RETURN;
    } else if (type == "call") {
        cmd = C_CALL;
        ss >> a1 >> a2;
    } else {
        cmd = C_ARITHMETIC;
        a1 = type;
    }
    size_t i;
    do {
        if (input.eof()) {
            input.clear();
            break;
        }
        std::getline(input, next_line);
        i = next_line.find_first_not_of(' ');
    } while (next_line.empty() || (next_line[i] == '/' && next_line[i + 1] == '/'));
}

cmd_type parser::command_type() {
    return cmd;
}

std::string parser::arg1() {
    return a1;
}

int parser::arg2() {
    return a2;
}
