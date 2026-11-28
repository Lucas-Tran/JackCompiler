#ifndef COMPILER_VM_WRITER_H
#define COMPILER_VM_WRITER_H

#include <fstream>
#include <string>

class vm_writer {
public:
    vm_writer(std::string output_path);
    ~vm_writer();

    void write_push(std::string segment, int index);
    void write_pop(std::string segment, int index);
    void write_arithmetic(std::string command);
    void write_label(std::string label);
    void write_goto(std::string label);
    void write_ifgoto(std::string label);
    void write_call(std::string name, int n_args);
    void write_function(std::string name, int n_locals);
    void write_return();
private:
    std::ofstream output;
};


#endif //COMPILER_VM_WRITER_H
