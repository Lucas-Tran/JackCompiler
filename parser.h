#ifndef COMPILER_PARSER_H
#define COMPILER_PARSER_H

#include <string>
#include <fstream>

enum cmd_type {
    C_ARITHMETIC,
    C_PUSH,
    C_POP,
    C_LABEL,
    C_GOTO,
    C_IF,
    C_FUNCTION,
    C_RETURN,
    C_CALL
};

class parser {
public:
    parser(std::string input_path);
    ~parser();

    bool has_more_commands();
    void advance();
    cmd_type command_type();
    std::string arg1();
    int arg2();
private:
    std::ifstream input;
    std::string next_line;

    cmd_type cmd;
    std::string a1;
    int a2;
};


#endif //COMPILER_PARSER_H
