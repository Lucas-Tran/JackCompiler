// #include <iostream>
// #include "jack_tokenizer.h"
//
// using namespace std;
//
// int main() {
//     // cout << "Enter File Name: ";
//     // std::string file_name;
//     // cin >> file_name;
//
//     jack_tokenizer tokenizer("Main.jack");
//     while (tokenizer.had_more_tokens()) {
//         tokenizer.advance();
//         token_type type = tokenizer.get_token_type();
//         switch (type) {
//             case KEYWORD: {
//                 std::cout << tokenizer.keyword() << endl;
//                 break;
//             }
//             case SYMBOL: {
//                 std::cout << tokenizer.symbol() << endl;
//                 break;
//             }
//             case INT_CONST: {
//                 std::cout << tokenizer.int_val() << endl;
//                 break;
//             }
//             case IDENTIFIER: {
//                 std::cout << tokenizer.identifier() << endl;
//                 break;
//             }
//             case STRING_CONST: {
//                 std::cout << tokenizer.string_val() << endl;
//                 break;
//             }
//         }
//     }
// }
#include <iostream>
#include "compilation_engine.h"
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    fs::path dir_path = "Square";

    for (const auto& entry : fs::directory_iterator(dir_path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".jack") {
            compilation_engine engine(entry.path().string(), "output/" + entry.path().stem().string() + ".xml");
        }
    }
}