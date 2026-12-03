// #include <filesystem>
// #include <iostream>
// #include <stdexcept>
// #include <string>
// #include "compilation_engine.h"
//
// namespace fs = std::filesystem;
//
// int main(int argc, char* argv[]) {
//     try {
//         if (argc <= 1) {
//             throw std::runtime_error("Expecting at least 1 argument!");
//         }
//
//         fs::path targetPath(argv[1]);
//         std::error_code ec;
//
//         if (!fs::exists(targetPath, ec)) {
//             throw std::runtime_error("Path does not exist");
//         }
//
//         if (fs::is_regular_file(targetPath, ec)) {
//             if (argc != 2) {
//                 throw std::runtime_error("Must have exactly 1 argument! Usage: <program> <path>");
//             }
//             if (targetPath.extension() != ".jack") {
//                 throw std::runtime_error("File must be a .jack file!");
//             }
//             compilation_engine engine(targetPath, targetPath.stem().string() + ".out");
//         } else if (fs::is_directory(targetPath, ec)) {
//             if (argc != 3) {
//                 throw std::runtime_error("Must have exactly 2 argument! Usage: <program> <path> <output>");
//             }
//             fs::path output_path(argv[2]);
//
//             if (!fs::create_directory(output_path, ec)) {
//                 if (ec) {
//                     throw std::runtime_error("Error creating directory: " + ec.message());
//                 }
//             }
//
//
//             for (const auto& entry : fs::directory_iterator(targetPath, ec)) {
//                 if (entry.is_regular_file(ec) && entry.path().extension() == ".jack") {
//                     compilation_engine engine(entry.path(), output_path.string() + "/" + entry.path().stem().string() + ".vm");
//                 }
//             }
//         } else {
//             throw std::runtime_error("Argument is another type (e.g., symlink, socket).");
//         }
//
//         return 0;
//     } catch (const std::exception& e) {
//         std::cerr << "Error: " << e.what() << "\n";
//         return 1;
//     }
// }

// #include <string>
// #include <stdexcept>
// using namespace std;
//
// namespace VM {
//     void process_directory(string dir_path, string assem_file_stem);
// }
//
// int main(int argc, char* argv[]) {
//     if (argc != 3) {
//         throw runtime_error("Must have 2 arguments");
//     }
//     std::string VM_dir = argv[1];
//     std::string asm_file = argv[2];
//
//     VM::process_directory(VM_dir, asm_file);
// }

// #include <string>
//
// using namespace std;
//
// namespace ASM {
//     void process_file(string input_file_name, string output_file_name);
// }
//
// int main(int argc, char* argv[]) {
//     ASM::process_file("Pong.asm", "pong.hack");
// }


#include "parser.h"
#include "code_writer.h"

namespace ASM {
    void process_file(std::string input_file_name, std::string output_file_name);
}

namespace fs = std::filesystem;

void process_vm_file(fs::path path, code_writer& w) {
    if (path.extension() != ".vm") {
        return;
    }
    parser p(path);
    w.set_file_name(path);
    while (p.has_more_commands()) {
        p.advance();
        switch (p.command_type()) {
            case C_ARITHMETIC: {
                w.write_arithmetic(p.arg1());
                break;
            }
            case C_PUSH:
            case C_POP: {
                w.write_push_pop(p.command_type(), p.arg1(), p.arg2());
                break;
            }
            case C_LABEL: {
                w.write_label(p.arg1());
                break;
            }
            case C_GOTO: {
                w.write_goto(p.arg1());
                break;
            }
            case C_IF: {
                w.write_if(p.arg1());
                break;
            }
            case C_FUNCTION: {
                w.write_function(p.arg1(), p.arg2());
                break;
            }
            case C_RETURN: {
                w.write_return();
                break;
            }
            case C_CALL: {
                w.write_call(p.arg1(), p.arg2());
                break;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    fs::path path = argv[1];
    std::error_code ec;

    code_writer w("tmp.asm");
    if (fs::is_regular_file(path, ec)) {
        process_vm_file(path, w);
    } else if (fs::is_directory(path, ec)) {
        w.write_init();
        for (const auto& entry : fs::directory_iterator(path)) {
            process_vm_file(entry.path(), w);
        }

        if (const char* home = std::getenv("HOME")) {
            fs::path os_dir = fs::path(home) / ".nand2tetris" / "os";
            if (fs::is_directory(os_dir, ec)) {
                for (const auto& entry : fs::directory_iterator(os_dir)) {
                    if (entry.is_regular_file() && entry.path().extension() == ".vm") {
                        process_vm_file(entry.path(), w);
                    }
                }
            }
        }
    }

    ASM::process_file("tmp.asm", path.stem().string() + ".hack");
    fs::remove("tmp.asm");
}