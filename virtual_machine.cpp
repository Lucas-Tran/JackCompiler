#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>
#include <map>

using namespace std;

namespace VM {

    unordered_map<int, int> static_variable_addresses;
    unordered_map<string, int> num_local_vars;
    int next_static_variable;
    int call_number;
    int condition_number;
    namespace Write {
        namespace Push {
            void get_data_from_location(ofstream &writer, int location) {
                writer << "@" << location << endl;
                writer << "D=M" << endl;
            }

            void get_data_from_segment(ofstream &writer, string segment, int index) {
                writer << "@" << index << endl;
                writer << "D=A" << endl;
                writer << "@" << segment << endl;
                writer << "A=D+M" << endl;
                writer << "D=M" << endl;
            }

            void push_d_to_stack(ofstream &writer) {
                writer << "@SP" << endl;
                writer << "A=M" << endl;
                writer << "M=D" << endl;
                writer << "@SP" << endl;
                writer << "M=M+1" << endl;
            }

            void push_location_to_stack(ofstream &writer, string location) {
                writer << "@" << location << endl;
                writer << "D=M" << endl;
                push_d_to_stack(writer);
            }

            void push(ofstream &writer, string segment, int index) {
                if (segment == "constant") {
                    writer << "@" << index << endl;
                    writer << "D=A" << endl;
                } else if (segment == "local") {
                    get_data_from_segment(writer, "LCL", index);
                } else if (segment == "argument") {
                    get_data_from_segment(writer, "ARG", index);
                } else if (segment == "this") {
                    get_data_from_segment(writer, "THIS", index);
                } else if (segment == "that") {
                    get_data_from_segment(writer, "THAT", index);
                } else {
                    int data_location = index;
                    if (segment == "temp") {
                        constexpr int temp_base_index = 5;
                        data_location += temp_base_index;
                    } else if (segment == "static") {
                        if (!static_variable_addresses.contains(index)) {
                            static_variable_addresses[index] = next_static_variable;
                            next_static_variable++;
                        }
                        data_location = static_variable_addresses[index];
                    } else if (segment == "pointer") {
                        constexpr int pointer_base_index = 3;
                        data_location += pointer_base_index;
                    } else {
                        throw std::invalid_argument("There is no segment named: " + segment);
                    }
                    get_data_from_location(writer, data_location);
                }


                push_d_to_stack(writer);
            }
        }
        namespace Pop {
            void set_d_to(ofstream& writer, int value) {
                writer << "@" << value << endl;
                writer << "D=A" << endl;
            }

            void get_location_from_segment(ofstream &writer, string segment, int index) {
                writer << "@" << index << endl;
                writer << "D=A" << endl;
                writer << "@" << segment << endl;
                writer << "D=D+M" << endl;
            }

            void pop_into_location_d(ofstream &writer) {
                writer << "@R15" << endl;
                writer << "M=D" << endl;
                writer << "@SP" << endl;
                writer << "M=M-1" << endl;
                writer << "A=M" << endl;
                writer << "D=M" << endl;

                writer << "@R15" << endl;
                writer << "A=M" << endl;
                writer << "M=D" << endl;
            }

            void pop_into_location(ofstream &writer, string location) {
                writer << "@" << location << endl;
                writer << "D=A" << endl;
                pop_into_location_d(writer);
            }

            void pop(ofstream& writer, string segment, int index) {
                if (segment == "local") {
                    get_location_from_segment(writer, "LCL", index);
                } else if (segment == "argument") {
                    get_location_from_segment(writer, "ARG", index);
                } else if (segment == "this") {
                    get_location_from_segment(writer, "THIS", index);
                } else if (segment == "that") {
                    get_location_from_segment(writer, "THAT", index);
                } else {
                    int data_location = index;
                    if (segment == "temp") {
                        constexpr int temp_base_index = 5;
                        data_location += temp_base_index;
                    } else if (segment == "static") {
                        if (!static_variable_addresses.contains(index)) {
                            static_variable_addresses[index] = next_static_variable;
                            next_static_variable++;
                        }
                        data_location = static_variable_addresses[index];
                    } else if (segment == "pointer") {
                        constexpr int pointer_base_index = 3;
                        data_location += pointer_base_index;
                    } else {
                        throw std::invalid_argument("There is no segment named: " + segment);
                    }
                    set_d_to(writer, data_location);
                }


                pop_into_location_d(writer);
            }
        }

        void stack_operator_2in(ofstream& writer, char operatorChar) {
            Write::Pop::pop_into_location(writer, "R13");
            Write::Pop::pop_into_location(writer, "R14");
            writer << "@R14" << endl;
            writer << "D=M" << endl;
            writer << "@R13" << endl;
            writer << "M=D" << operatorChar << "M" << endl;
            Write::Push::push_location_to_stack(writer, "R13");
        }

        void stack_operator_1in(ofstream& writer, char operatorChar) {
            Write::Pop::pop_into_location(writer, "R13");
            writer << "@R13" << endl;
            writer << "M=" << operatorChar << "M" << endl;
            Write::Push::push_location_to_stack(writer, "R13");
        }

        void stack_compare(ofstream& writer, string compareType) {
            Write::Pop::pop_into_location(writer, "R13");
            Write::Pop::pop_into_location(writer, "R14");
            writer << "@R14" << endl;
            writer << "D=M" << endl;
            writer << "@R13" << endl;
            writer << "D=D-M" << endl;
            writer << "@TRUE" << condition_number << endl;
            writer << "D;" << compareType << endl;

            // DO IF FALSE
            writer << "@R13" << endl;
            writer << "M=0" << endl;

            writer << "@FALSE" << condition_number << endl;
            writer << "0;JMP" << endl;

            writer << "(TRUE" << condition_number << ")" << endl;

            // DO IF TRUE
            writer << "@R13" << endl;
            writer << "M=-1" << endl;

            writer << "(FALSE" << condition_number << ")" << endl;

            Write::Push::push_location_to_stack(writer, "R13");
            condition_number++;
        }

        void call_function(ofstream& writer, string function_name, int num_args) {
            writer << "@ENDCALL" << call_number << endl;
            writer << "D=A" << endl;
            Write::Push::push_d_to_stack(writer);
            Write::Push::push_location_to_stack(writer, "LCL");
            Write::Push::push_location_to_stack(writer, "ARG");
            Write::Push::push_location_to_stack(writer, "THIS");
            Write::Push::push_location_to_stack(writer, "THAT");
            writer << "@SP" << endl;
            writer << "D=M" << endl;
            writer << "@" << (5 + num_args) << endl;
            writer << "D=D-A" << endl;
            writer << "@ARG" << endl;
            writer << "M=D" << endl;

            writer << "@SP" << endl;
            writer << "D=M" << endl;
            writer << "@LCL" << endl;
            writer << "M=D" << endl;

            int lclVars = num_local_vars[function_name];
            for (int i = 0; i < lclVars; i++) {
                Write::Push::push(writer, "constant", 0);
            }

            writer << "@FUNC" << function_name << endl;
            writer << "D;JMP" << endl;
            writer << "(ENDCALL" << call_number << ")" << endl;
            call_number++;
        }
    }

    void get_num_local_vars(ifstream& reader) {
        while (!reader.eof()) {
            string line;
            getline(reader, line);
            stringstream stream(line);

            string command;
            stream >> command;

            if (command == "function") {
                string function_name;
                int num_args;
                stream >> function_name >> num_args;
                num_local_vars[function_name] = num_args;
            }
        }
    }

    void translate(ifstream& reader, ofstream& writer) {
        // Reset
        reader.clear();
        reader.seekg(0, std::ios::beg);



        while (!reader.eof()) {
            string line;
            getline(reader, line);
            stringstream stream(line);

            string command;
            stream >> command;

            if (command == "" || command == "//") {
                continue;
            }

            writer << "// " << line << endl;

            if (command == "push") {
                string segment;
                int index;
                stream >> segment >> index;
                Write::Push::push(writer, segment, index);
            } else if (command == "pop") {
                string segment;
                int index;
                stream >> segment >> index;
                Write::Pop::pop(writer, segment, index);
            } else if (command == "add") {
                Write::stack_operator_2in(writer, '+');
            } else if (command == "sub") {
                Write::stack_operator_2in(writer, '-');
            } else if (command == "neg") {
                Write::stack_operator_1in(writer, '-');
            } else if (command == "eq") {
                Write::stack_compare(writer, "JEQ");
            } else if (command == "gt") {
                Write::stack_compare(writer, "JGT");
            } else if (command == "lt") {
                Write::stack_compare(writer, "JLT");
            } else if (command == "and") {
                Write::stack_operator_2in(writer, '&');
            } else if (command == "or") {
                Write::stack_operator_2in(writer, '|');
            } else if (command == "not") {
                Write::stack_operator_1in(writer, '!');
            } else if (command == "label") {
                string labelName;
                stream >> labelName;
                writer << "(LABEL" << labelName << ")" << endl;
            } else if (command == "if-goto") {
                string labelName;
                stream >> labelName;

                Write::Pop::pop_into_location(writer, "R13");
                writer << "@R13" << endl;
                writer << "D=M" << endl;
                writer << "@LABEL" << labelName << endl;
                writer << "D;JNE" << endl;
            } else if (command == "goto") {
                string labelName;
                stream >> labelName;

                writer << "@LABEL" << labelName << endl;
                writer << "D;JMP" << endl;
            } else if (command == "function") {
                string functionName;
                stream >> functionName;
                writer << "(FUNC" << functionName << ")" << endl;
            } else if (command == "call") {
                string functionName;
                int num_args;
                stream >> functionName >> num_args;

                Write::call_function(writer, functionName, num_args);

            } else if (command == "return") {
                // Retrieve return value
                Write::Pop::pop_into_location(writer, "R13");

                // Set stack pointer to the position after the frame
                writer << "@LCL" << endl;
                writer << "D=M" << endl;
                writer << "@SP" << endl;
                writer << "M=D" << endl;

                // Save the return position in R14
                writer << "@5" << endl;
                writer << "D=A" << endl;
                writer << "@SP" << endl;
                writer << "A=M-D" << endl;
                writer << "D=M" << endl;
                writer << "@R14" << endl;
                writer << "M=D" << endl;

                // Set return value
                writer << "@R13" << endl;
                writer << "D=M" << endl;
                writer << "@ARG" << endl;
                writer << "A=M" << endl;
                writer << "M=D" << endl;

                // Save stack pointer as ARG + 1 in R13
                writer << "@ARG" << endl;
                writer << "D=M+1" << endl;
                writer << "@R13" << endl;
                writer << "M=D" << endl;

                // Retrieve frame
                Write::Pop::pop_into_location(writer, "THAT");
                Write::Pop::pop_into_location(writer, "THIS");
                writer << "// AARG: " << endl;
                Write::Pop::pop_into_location(writer, "ARG");
                Write::Pop::pop_into_location(writer, "LCL");

                // Set stack pointer to the position saved in R13
                writer << "@R13" << endl;
                writer << "D=M" << endl;
                writer << "@SP" << endl;
                writer << "M=D" << endl;

                // Jump to the return position saved in R14
                writer << "@R14" << endl;
                writer << "A=M" << endl;
                writer << "0;JMP" << endl;
            }
        }
    }

    void process_directory(string dir_path, string assem_file_stem) {
        num_local_vars.clear();
        for (filesystem::path entry : filesystem::recursive_directory_iterator(dir_path)) {
            if (entry.extension() == ".vm") {
                ifstream reader(entry);
                get_num_local_vars(reader);
            }
        }
        ofstream writer(assem_file_stem + ".asm");

        int next_static_variable = 16;
        int call_number = 0;
        int condition_number = 0;

        if (num_local_vars.contains("Sys.init")) {
            writer << "@256" << endl;
            writer << "D=A" << endl;
            writer << "@SP" << endl;
            writer << "M=D" << endl;
            Write::call_function(writer, "Sys.init", 0);
        }

        for (filesystem::path entry : filesystem::recursive_directory_iterator(dir_path)) {
            if (entry.extension() == ".vm") {
                ifstream reader(entry);
                static_variable_addresses.clear();
                translate(reader, writer);
                reader.close();
            }
        }
        writer.close();
    }
}
