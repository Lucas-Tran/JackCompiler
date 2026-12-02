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
//     if (argc != 3) {
//         throw runtime_error("Must have 2 arguments");
//     }
//     std::string asm_dir = argv[1];
//     std::string bin_file = argv[2];
//
//     ASM::process_file(asm_dir, bin_file);
// }