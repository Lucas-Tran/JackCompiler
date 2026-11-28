#ifndef COMPILER_COMPILATIONENGINE_H
#define COMPILER_COMPILATIONENGINE_H

#include <string>
#include "jack_tokenizer.h"
#include "vm_writer.h"
#include "symbol_table.h"

class compilation_engine {
public:
    compilation_engine(std::string input_path, std::string output_path);
private:
    void compile_class();
    void compile_class_var_dec();
    void compile_subroutine_dec();
    void compile_parameter_list();
    void compile_subroutine_body(std::string subroutine_name, std::string subroutine_kind);
    void compile_var_dec();
    void compile_statements();
    void compile_let();
    void compile_if();
    void compile_while();
    void compile_do();
    void compile_return();
    void compile_expression();
    void compile_term();
    int compile_expression_list();

    jack_tokenizer tokenizer;
    vm_writer writer;
    symbol_table table;
    std::string class_name;
    int label_num;
};


#endif //COMPILER_COMPILATIONENGINE_H
