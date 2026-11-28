#include "compilation_engine.h"
#include <unordered_set>
#include <unordered_map>
#include <iostream>

std::unordered_map<char, std::string> special_symbols = {
    {'<', "&lt;"},
    {'>', "&gt;"},
    {'"', "&quot;"},
    {'&', "&amp;"}
};

void write_symbol(std::ofstream &output, char symbol) {
    if (special_symbols.contains(symbol)) {
        output << "<symbol> " << special_symbols[symbol] << " </symbol>" << std::endl;
    } else {
        output << "<symbol> " << symbol << " </symbol>" << std::endl;
    }
}

compilation_engine::compilation_engine(std::string input_path, std::string output_path) : tokenizer(input_path),
    writer(output_path), label_num(0) {
    compile_class();
}

void compilation_engine::compile_class() {
    // class
    tokenizer.advance();
    // class_name
    tokenizer.advance();
    class_name = tokenizer.identifier();
    // {
    tokenizer.advance();

    tokenizer.advance();

    while (tokenizer.get_token_type() != SYMBOL && tokenizer.keyword() == "field" || tokenizer.keyword() == "static") {
        compile_class_var_dec();
    }
    while (tokenizer.get_token_type() != SYMBOL) {
        compile_subroutine_dec();
    }
}

void compilation_engine::compile_class_var_dec() {
    // variable kind
    std::string kind = tokenizer.identifier();
    if (kind == "field") {
        kind = "this";
    }
    // variable type
    std::string type;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        type =  tokenizer.keyword();
    } else {
        type =  tokenizer.identifier();
    }
    do {
        tokenizer.advance();
        table.define(tokenizer.identifier(), type, kind);

        tokenizer.advance();
    } while (tokenizer.symbol() == ',');
    tokenizer.advance();
}

void compilation_engine::compile_subroutine_dec() {
    table.start_subroutine();
    // subroutine kind
    std::string subroutine_kind = tokenizer.keyword();
    // subroutine type
    std::string type;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        type = tokenizer.keyword();
    } else {
        type = tokenizer.identifier();
    }
    tokenizer.advance();
    std::string subroutine_name = tokenizer.identifier();

    // (
    tokenizer.advance();

    tokenizer.advance();
    if (subroutine_kind == "method") {
        table.define("this", class_name, "argument");
    }
    compile_parameter_list();

    // )
    tokenizer.advance();

    compile_subroutine_body(subroutine_name, subroutine_kind);
}

void compilation_engine::compile_parameter_list() {
    while (true) {
        if (tokenizer.get_token_type() == SYMBOL) {
            if (tokenizer.symbol() == ')') {
                return;
            }
            tokenizer.advance();
        }
        // parameter type
        std::string type;
        if (tokenizer.get_token_type() == KEYWORD) {
            type = tokenizer.keyword();
        } else {
            type = tokenizer.identifier();
        }
        tokenizer.advance();
        std::string name = tokenizer.identifier();
        table.define(name, type, "argument");
        tokenizer.advance();
    }
}

void compilation_engine::compile_subroutine_body(std::string subroutine_name, std::string subroutine_kind) {
    tokenizer.advance();
    while (true) {
        if (tokenizer.keyword() != "var") {
            break;
        }
        compile_var_dec();
    }
    writer.write_function(class_name + "." + subroutine_name, table.var_count("local"));
    if (subroutine_kind == "constructor") {
        writer.write_push("constant", table.var_count("this"));
        writer.write_call("Memory.alloc", 1);
        writer.write_pop("pointer", 0);
    } else if (subroutine_kind == "method") {
        writer.write_push("argument", 0);
        writer.write_pop("pointer", 0);
    }
    compile_statements();
    tokenizer.advance();
}

void compilation_engine::compile_var_dec() {
    // variable type
    std::string type;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        type =  tokenizer.keyword();
    } else {
        type =  tokenizer.identifier();
    }
    do {
        tokenizer.advance();
        table.define(tokenizer.identifier(), type, "local");

        tokenizer.advance();
    } while (tokenizer.symbol() == ',');
    tokenizer.advance();
}

void compilation_engine::compile_statements() {
    while (tokenizer.get_token_type() != SYMBOL) {
        if (tokenizer.keyword() == "if") {
            compile_if();
        } else if (tokenizer.keyword() == "let") {
            compile_let();
        } else if (tokenizer.keyword() == "while") {
            compile_while();
        } else if (tokenizer.keyword() == "do") {
            compile_do();
        } else if (tokenizer.keyword() == "return") {
            compile_return();
        }
    }
}

void compilation_engine::compile_let() {
    tokenizer.advance();
    std::string identifier = tokenizer.identifier();
    tokenizer.advance();
    if (tokenizer.symbol() == '[') {
        tokenizer.advance();
        writer.write_push(table.kind_of(identifier), table.index_of(identifier));
        compile_expression();
        writer.write_arithmetic("add");
        tokenizer.advance();
        tokenizer.advance();
        compile_expression();
        writer.write_pop("temp", 0);
        writer.write_pop("pointer", 1);
        writer.write_push("temp", 0);
        writer.write_pop("that", 0);
    } else {
        tokenizer.advance();
        compile_expression();
        writer.write_pop(table.kind_of(identifier), table.index_of(identifier));
    }
    tokenizer.advance();
}

void compilation_engine::compile_if() {
    int cur_label_num = label_num;
    label_num++;
    tokenizer.advance();
    tokenizer.advance();
    compile_expression();
    writer.write_arithmetic("not");
    tokenizer.advance();
    tokenizer.advance();
    writer.write_ifgoto("LABEL" + std::to_string(cur_label_num));
    compile_statements();

    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD && tokenizer.keyword() == "else") {
        writer.write_goto("LABEL_ALT" + std::to_string(cur_label_num));
        writer.write_label("LABEL" + std::to_string(cur_label_num));
        tokenizer.advance();
        tokenizer.advance();
        compile_statements();
        tokenizer.advance();
        writer.write_label("LABEL_ALT" + std::to_string(cur_label_num));
    } else {
        writer.write_label("LABEL" + std::to_string(cur_label_num));
    }
}

void compilation_engine::compile_while() {
    int cur_label_num = label_num;
    label_num++;
    tokenizer.advance();
    tokenizer.advance();
    writer.write_label("LABEL" + std::to_string(cur_label_num));
    compile_expression();
    writer.write_arithmetic("not");
    writer.write_ifgoto("LABEL_ALT" + std::to_string(cur_label_num));
    tokenizer.advance();
    tokenizer.advance();
    compile_statements();
    writer.write_goto("LABEL" + std::to_string(cur_label_num));
    writer.write_label("LABEL_ALT" + std::to_string(cur_label_num));
    tokenizer.advance();
}

void compilation_engine::compile_do() {
    tokenizer.advance();
    std::string identifier = tokenizer.identifier();
    tokenizer.advance();
    if (tokenizer.symbol() == '(') {
        writer.write_push("pointer", 0);
        tokenizer.advance();
        int n_args = compile_expression_list() + 1;
        writer.write_call(class_name + "." + identifier, n_args);
        tokenizer.advance();
    } else if (tokenizer.symbol() == '.') {
        try {
            std::string function_name = table.type_of(identifier);
            tokenizer.advance();
            function_name += "." + tokenizer.identifier();
            writer.write_push(table.kind_of(identifier), table.index_of(identifier));
            tokenizer.advance();
            tokenizer.advance();
            int n_args = compile_expression_list() + 1;
            writer.write_call(function_name, n_args);
            tokenizer.advance();
        } catch (std::runtime_error &e) {
            tokenizer.advance();
            std::string function_name = identifier + "." + tokenizer.identifier();
            tokenizer.advance();
            tokenizer.advance();
            int n_args = compile_expression_list();
            writer.write_call(function_name, n_args);
            tokenizer.advance();
        }
    }
    writer.write_pop("temp", 0);
    tokenizer.advance();
}

void compilation_engine::compile_return() {
    tokenizer.advance();
    if (tokenizer.symbol() != ';') {
        compile_expression();
    }
    writer.write_return();
    tokenizer.advance();
}

std::unordered_map<char, std::string> operator_arithmetic_map = {
    {'+', "add"},
    {'-', "sub"},
    {'&', "and"},
    {'|', "or"},
    {'<', "lt"},
    {'>', "gt"},
    {'=', "eq"}
};

std::unordered_map<char, std::string> operator_function_map = {
    {'*', "Math.multiply"},
    {'/', "Math.divide"}
};

void compilation_engine::compile_expression() {
    compile_term();
    while (true) {
        char symbol = tokenizer.symbol();
        if (!(operator_arithmetic_map.contains(symbol) || operator_function_map.contains(symbol))) return;
        tokenizer.advance();
        compile_term();
        if (operator_arithmetic_map.contains(symbol)) {
            writer.write_arithmetic(operator_arithmetic_map[symbol]);
        } else {
            writer.write_call(operator_function_map[symbol], 2);
        }
    }
}

void compilation_engine::compile_term() {
    switch (tokenizer.get_token_type()) {
        case SYMBOL: {
            if (tokenizer.symbol() == '(') {
                tokenizer.advance();
                compile_expression();
                tokenizer.advance();
            } else if (tokenizer.symbol() == '-') {
                tokenizer.advance();
                compile_term();
                writer.write_arithmetic("neg");
            } else if (tokenizer.symbol() == '~') {
                tokenizer.advance();
                compile_term();
                writer.write_arithmetic("not");
            }
            break;
        }
        case INT_CONST: {
            writer.write_push("constant", tokenizer.int_val());
            tokenizer.advance();
            break;
        }
        case KEYWORD: {
            if (tokenizer.keyword() == "true") {
                writer.write_push("constant", 1);
                writer.write_arithmetic("neg");
            } else if (tokenizer.keyword() == "false" || tokenizer.keyword() == "null") {
                writer.write_push("constant", 0);
            } else if (tokenizer.keyword() == "this") {
                writer.write_push("pointer", 0);
            }
            tokenizer.advance();
            break;
        }
        case IDENTIFIER: {
            std::string identifier = tokenizer.identifier();
            tokenizer.advance();
            if (tokenizer.get_token_type() == SYMBOL) {
                if (tokenizer.symbol() == '[') {
                    writer.write_push(table.kind_of(identifier), table.index_of(identifier));
                    tokenizer.advance();
                    compile_expression();
                    tokenizer.advance();
                    writer.write_arithmetic("add");
                    writer.write_pop("pointer", 1);
                    writer.write_push("that", 0);
                } else if (tokenizer.symbol() == '(') {
                    writer.write_push("pointer", 0);
                    tokenizer.advance();
                    int n_args = compile_expression_list() + 1;
                    writer.write_call(class_name + "." + identifier, n_args);
                    tokenizer.advance();
                } else if (tokenizer.symbol() == '.') {
                    try {
                        std::string function_name = table.type_of(identifier);
                        tokenizer.advance();
                        function_name += "." + tokenizer.identifier();
                        writer.write_push(table.kind_of(identifier), table.index_of(identifier));
                        tokenizer.advance();
                        tokenizer.advance();
                        int n_args = compile_expression_list() + 1;
                        writer.write_call(function_name, n_args);
                        tokenizer.advance();
                    } catch (std::runtime_error &e) {
                        tokenizer.advance();
                        std::string function_name = identifier + "." + tokenizer.identifier();
                        tokenizer.advance();
                        tokenizer.advance();
                        int n_args = compile_expression_list();
                        writer.write_call(function_name, n_args);
                        tokenizer.advance();
                    }
                } else {
                    writer.write_push(table.kind_of(identifier), table.index_of(identifier));
                }
            }
            break;
        }
        case STRING_CONST: {
            std::string string_val = tokenizer.string_val();
            writer.write_push("constant", string_val.size());
            writer.write_call("String.new", 1);
            for (int i = 0; i < string_val.size(); i++) {
                writer.write_push("constant", string_val[i]);
                writer.write_call("String.appendChar", 2);
            }
            tokenizer.advance();
            break;
        }
    }
}

int compilation_engine::compile_expression_list() {
    int count = 0;
    while (true) {
        if (tokenizer.get_token_type() == SYMBOL) {
            if (tokenizer.symbol() == ',') {
                tokenizer.advance();
            }
            if (tokenizer.symbol() == ')') {
                return count;
            }
        }
        compile_expression();
        count++;
    }
}
