#include "vm_writer.h"

vm_writer::vm_writer(std::string output_path): output(output_path) {}

vm_writer::~vm_writer() {
    output.close();
}

void vm_writer::write_push(std::string segment, int index) {
    output << "push " << segment << " " << index << std::endl;;
}

void vm_writer::write_pop(std::string segment, int index) {
    output << "pop " << segment << " " << index << std::endl;
}

void vm_writer::write_arithmetic(std::string command) {
    output << command << std::endl;
}

void vm_writer::write_label(std::string label) {
    output << "label " << label << std::endl;
}

void vm_writer::write_goto(std::string label) {
    output << "goto " << label << std::endl;
}

void vm_writer::write_ifgoto(std::string label) {
    output << "if-goto " << label << std::endl;
}

void vm_writer::write_call(std::string name, int n_args) {
    output << "call " << name << " " << n_args << std::endl;
}

void vm_writer::write_function(std::string name, int n_locals) {
    output << "function " << name << " " << n_locals << std::endl;
}

void vm_writer::write_return() {
    output << "return" << std::endl;
}
