#include "code_writer.h"
#include <stdexcept>

code_writer::code_writer(std::string output_path): output(output_path) {
    cond_num = 0;
    call_num = 0;
    num_static_variables = 16;
}

code_writer::~code_writer() {
    output.close();
}

void code_writer::write_arithmetic(std::string command) {
    output << "// " << command << std::endl;
    if (command == "add") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "M=D+M" << std::endl;
    } else if (command == "sub") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "M=M-D" << std::endl;
    } else if (command == "neg") {
        output << "@SP" << std::endl;
        output << "A=M-1" << std::endl;
        output << "M=-M" << std::endl;
    } else if (command == "eq") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "D=M-D" << std::endl;
        output << "@T_" << cond_num << std::endl;
        output << "D;JEQ" << std::endl;
        output << "D=0" << std::endl;
        output << "@F_" << cond_num << std::endl;
        output << "D;JMP" << std::endl;
        output << "(T_" << cond_num << ")" << std::endl;
        output << "D=-1" << std::endl;
        output << "(F_" << cond_num << ")" << std::endl;
        output << "@SP" << std::endl;
        output << "A=M-1" << std::endl;
        output << "M=D" << std::endl;
        cond_num++;
    } else if (command == "lt") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "D=M-D" << std::endl;
        output << "@T_" << cond_num << std::endl;
        output << "D;JLT" << std::endl;
        output << "D=0" << std::endl;
        output << "@F_" << cond_num << std::endl;
        output << "D;JMP" << std::endl;
        output << "(T_" << cond_num << ")" << std::endl;
        output << "D=-1" << std::endl;
        output << "(F_" << cond_num << ")" << std::endl;
        output << "@SP" << std::endl;
        output << "A=M-1" << std::endl;
        output << "M=D" << std::endl;
        cond_num++;
    } else if (command == "gt") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "D=M-D" << std::endl;
        output << "@T_" << cond_num << std::endl;
        output << "D;JGT" << std::endl;
        output << "D=0" << std::endl;
        output << "@F_" << cond_num << std::endl;
        output << "D;JMP" << std::endl;
        output << "(T_" << cond_num << ")" << std::endl;
        output << "D=-1" << std::endl;
        output << "(F_" << cond_num << ")" << std::endl;
        output << "@SP" << std::endl;
        output << "A=M-1" << std::endl;
        output << "M=D" << std::endl;
        cond_num++;
    } else if (command == "and") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "M=D&M" << std::endl;
    } else if (command == "or") {
        output << "@SP" << std::endl;
        output << "M=M-1" << std::endl;
        output << "A=M" << std::endl;
        output << "D=M" << std::endl;
        output << "A=A-1" << std::endl;
        output << "M=D|M" << std::endl;
    } else if (command == "not") {
        output << "@SP" << std::endl;
        output << "A=M-1" << std::endl;
        output << "M=!M" << std::endl;
    }
}

// local argument this that constant temp pointer static
void code_writer::write_push_pop(cmd_type cmd, std::string segment, int index) {
    switch (cmd) {
        case C_PUSH: {
            output << "// push " << segment << " " << index << std::endl;
            if (segment == "constant") {
                if (index < 2) {
                    output << "@SP" << std::endl;
                    output << "M=M+1" << std::endl;
                    output << "A=M-1" << std::endl;
                    output << "M=" << index << std::endl;
                } else {
                    output << "@" << index << std::endl;
                    output << "D=A" << std::endl;
                    output << "@SP" << std::endl;
                    output << "M=M+1" << std::endl;
                    output << "A=M-1" << std::endl;
                    output << "M=D" << std::endl;
                }
            } else if (segment == "argument") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@ARG" << std::endl;
                output << "A=D+M" << std::endl;

                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "local") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@LCL" << std::endl;
                output << "A=D+M" << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "this") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@THIS" << std::endl;
                output << "A=D+M" << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "that") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@THAT" << std::endl;
                output << "A=D+M" << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "temp") {
                output << "@" << 5 + index << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "pointer") {
                output << "@" << 3 + index << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "static") {
                if (!static_variable_addresses.contains(index)) {
                    static_variable_addresses[index] = num_static_variables;
                    num_static_variables++;
                }
                output << "@" << static_variable_addresses[index] << std::endl;
                output << "D=M" << std::endl;
                output << "@SP" << std::endl;
                output << "M=M+1" << std::endl;
                output << "A=M-1" << std::endl;
                output << "M=D" << std::endl;
            }
            break;
        }
        case C_POP: {
            output << "// pop " << segment << " " << index << std::endl;
            if (segment == "argument") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@ARG" << std::endl;
                output << "D=D+M" << std::endl;
                output << "@R13" << std::endl;
                output << "M=D" << std::endl;

                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;
                output << "@R13" << std::endl;
                output << "A=M" << std::endl;
                output << "M=D" << std::endl;
            }else if (segment == "local") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@LCL" << std::endl;
                output << "D=D+M" << std::endl;
                output << "@R13" << std::endl;
                output << "M=D" << std::endl;

                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;
                output << "@R13" << std::endl;
                output << "A=M" << std::endl;
                output << "M=D" << std::endl;
            }else if (segment == "this") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@THIS" << std::endl;
                output << "D=D+M" << std::endl;
                output << "@R13" << std::endl;
                output << "M=D" << std::endl;

                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;
                output << "@R13" << std::endl;
                output << "A=M" << std::endl;
                output << "M=D" << std::endl;
            }else if (segment == "that") {
                output << "@" << index << std::endl;
                output << "D=A" << std::endl;
                output << "@THAT" << std::endl;
                output << "D=D+M" << std::endl;
                output << "@R13" << std::endl;
                output << "M=D" << std::endl;

                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;
                output << "@R13" << std::endl;
                output << "A=M" << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "temp") {
                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;

                output << "@" << 5 + index << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "pointer") {
                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;

                output << "@" << 3 + index << std::endl;
                output << "M=D" << std::endl;
            } else if (segment == "static") {
                if (!static_variable_addresses.contains(index)) {
                    static_variable_addresses[index] = num_static_variables;
                    num_static_variables++;
                }
                output << "@SP" << std::endl;
                output << "AM=M-1" << std::endl;
                output << "D=M" << std::endl;

                output << "@" << static_variable_addresses[index] << std::endl;
                output << "M=D" << std::endl;
            }
            break;
        }
        default: {
            throw std::runtime_error("Invalid command: " + std::to_string(cmd));
        }
    }
}

void code_writer::set_file_name(std::string file_name) {
    std::replace(file_name.begin(), file_name.end(), '/', '_');
    this->file_name = file_name;
    static_variable_addresses.clear();
}

void code_writer::write_init() {
    output << "@256" << std::endl;
    output << "D=A" << std::endl;
    output << "@SP" << std::endl;
    output << "M=D" << std::endl;
    write_call("Sys.init", 0);

    output << "(DEFAULT_RETURN)" << std::endl;
    output << "@LCL" << std::endl;
    output << "D=M" << std::endl;
    output << "@R13" << std::endl;
    output << "M=D" << std::endl;

    output << "@5" << std::endl;
    output << "D=A" << std::endl;
    output << "@R13" << std::endl;
    output << "A=M-D" << std::endl;
    output << "D=M" << std::endl;
    output << "@R14" << std::endl;
    output << "M=D" << std::endl;

    output << "@SP" << std::endl;
    output << "A=M-1" << std::endl;
    output << "D=M" << std::endl;
    output << "@ARG" << std::endl;
    output << "A=M" << std::endl;
    output << "M=D" << std::endl;

    output << "@ARG" << std::endl;
    output << "D=M+1" << std::endl;
    output << "@SP" << std::endl;
    output << "M=D" << std::endl;

    output << "@R13" << std::endl;
    output << "A=M-1" << std::endl;
    output << "D=M" << std::endl;
    output << "@THAT" << std::endl;
    output << "M=D" << std::endl;

    output << "@R13" << std::endl;
    output << "D=M-1" << std::endl;
    output << "A=D-1" << std::endl;
    output << "D=M" << std::endl;
    output << "@THIS" << std::endl;
    output << "M=D" << std::endl;

    output << "@R13" << std::endl;
    output << "D=M-1" << std::endl;
    output << "D=D-1" << std::endl;
    output << "A=D-1" << std::endl;
    output << "D=M" << std::endl;
    output << "@ARG" << std::endl;
    output << "M=D" << std::endl;

    output << "@4" << std::endl;
    output << "D=A" << std::endl;
    output << "@R13" << std::endl;
    output << "A=M-D" << std::endl;
    output << "D=M" << std::endl;
    output << "@LCL" << std::endl;
    output << "M=D" << std::endl;

    output << "@R14" << std::endl;
    output << "A=M" << std::endl;
    output << "0;JMP" << std::endl;

    output << "(FUNC_CALL)" << std::endl;
    output << "@SP" << std::endl;
    output << "A=M" << std::endl;
    output << "M=D" << std::endl;

    output << "@LCL" << std::endl;
    output << "D=M" << std::endl;
    output << "@SP" << std::endl;
    output << "AM=M+1" << std::endl;
    output << "M=D" << std::endl;

    output << "@ARG" << std::endl;
    output << "D=M" << std::endl;
    output << "@SP" << std::endl;
    output << "AM=M+1" << std::endl;
    output << "M=D" << std::endl;

    output << "@THIS" << std::endl;
    output << "D=M" << std::endl;
    output << "@SP" << std::endl;
    output << "AM=M+1" << std::endl;
    output << "M=D" << std::endl;

    output << "@THAT" << std::endl;
    output << "D=M" << std::endl;
    output << "@SP" << std::endl;
    output << "AM=M+1" << std::endl;
    output << "M=D" << std::endl;

    output << "@R13" << std::endl;
    output << "D=M" << std::endl;
    output << "@SP" << std::endl;
    output << "D=M-D" << std::endl;
    output << "@ARG" << std::endl;
    output << "M=D" << std::endl;

    output << "@SP" << std::endl;
    output << "MD=M+1" << std::endl;
    output << "@LCL" << std::endl;
    output << "M=D" << std::endl;

    output << "@R14" << std::endl;
    output << "A=M" << std::endl;
    output << "0;JMP" << std::endl;
}

void code_writer::write_label(std::string label) {
    output << "// label " << label << std::endl;
    output << "(LABEL_" << file_name << "_" << label << ")" << std::endl;
}

void code_writer::write_goto(std::string label) {
    output << "// goto " << label << std::endl;
    output << "@LABEL_" << file_name << "_" << label << std::endl;
    output << "0;JMP" << std::endl;
}

void code_writer::write_if(std::string label) {
    output << "// if-goto " << label << std::endl;
    output << "@SP" << std::endl;
    output << "AM=M-1" << std::endl;
    output << "D=M" << std::endl;
    output << "@LABEL_" << file_name << "_" << label << std::endl;
    output << "D;JNE" << std::endl;
}

void code_writer::write_function(std::string function_name, int num_vars) {
    output << "// function " << function_name << " " << num_vars << std::endl;
    output << "(FUNCTION_" << function_name << ")" << std::endl;
    if (num_vars > 0) {
        output << "@SP" << std::endl;
        output << "A=M" << std::endl;
        for (int i = 0; i < num_vars; i++) {
            output << "M=0" << std::endl;
            output << "A=A+1" << std::endl;
        }
        output << "D=A" << std::endl;
        output << "@SP" << std::endl;
        output << "M=D" << std::endl;
    }
}

void code_writer::write_call(std::string function_name, int num_args) {
    output << "// call " << function_name << " " << num_args << std::endl;
    output << "@" << (num_args + 4) << std::endl;
    output << "D=A" << std::endl;
    output << "@R13" << std::endl;
    output << "M=D" << std::endl;

    output << "@FUNCTION_" << function_name << std::endl;
    output << "D=A" << std::endl;
    output << "@R14" << std::endl;
    output << "M=D" << std::endl;


    output << "@RETURN_" << call_num << std::endl;
    output << "D=A" << std::endl;

    output << "@FUNC_CALL" << std::endl;
    output << "0;JMP" << std::endl;

    output << "(RETURN_" << call_num << ")" << std::endl;
    call_num++;
}

void code_writer::write_return() {
    output << "// return" << std::endl;
    output << "@DEFAULT_RETURN" << std::endl;
    output << "0;JMP" << std::endl;
}
