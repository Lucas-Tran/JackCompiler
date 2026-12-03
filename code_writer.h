#ifndef COMPILER_CODE_WRITER_H
#define COMPILER_CODE_WRITER_H

#include <string>
#include <unordered_map>
#include "parser.h"

class code_writer {
public:
    code_writer(std::string output_path);
    ~code_writer();

    void write_arithmetic(std::string command);
    void write_push_pop(cmd_type cmd, std::string segment, int index);
    void set_file_name(std::string file_name);
    void write_init();
    void write_label(std::string label);
    void write_goto(std::string label);
    void write_if(std::string label);
    void write_function(std::string function_name, int num_vars);
    void write_call(std::string function_name, int num_args);
    void write_return();
private:
    std::ofstream output;
    std::string file_name;

    std::unordered_map<int, int> static_variable_addresses;
    int num_static_variables;

    int cond_num;
    int call_num;
};


#endif //COMPILER_CODE_WRITER_H
