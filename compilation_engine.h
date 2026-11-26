#ifndef COMPILER_COMPILATIONENGINE_H
#define COMPILER_COMPILATIONENGINE_H

#include <string>
#include "jack_tokenizer.h"

class compilation_engine {
public:
    compilation_engine(std::string inputPath, std::string outputPath);
    ~compilation_engine();
private:
    void compile_class();
    void compile_class_var_dec();
    void compile_subroutine_dec();
    void compile_parameter_list();
    void compile_subroutine_body();
    void compile_var_dec();
    void compile_statements();
    void compile_let();
    void compile_if();
    void compile_while();
    void compile_do();
    void compile_return();
    void compile_expression();
    void compile_term();
    void compile_expression_list();

    jack_tokenizer tokenizer;
    std::ofstream output;
};


#endif //COMPILER_COMPILATIONENGINE_H
