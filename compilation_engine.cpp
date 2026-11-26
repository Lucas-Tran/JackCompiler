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

compilation_engine::compilation_engine(std::string inputPath, std::string outputPath) : tokenizer(inputPath),
    output(outputPath) {
    compile_class();
}

compilation_engine::~compilation_engine() {
    output.close();
}

void compilation_engine::compile_class() {
    output << "<class>" << std::endl;
    tokenizer.advance();
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());

    while (true) {
        tokenizer.advance();
        if (tokenizer.get_token_type() == SYMBOL) {
            write_symbol(output, tokenizer.symbol());
            output << "</class>" << std::endl;
            return;
        }
        std::string keyword = tokenizer.keyword();
        if (keyword == "field" || keyword == "static") {
            compile_class_var_dec();
        } else if (keyword == "constructor" || keyword == "function" || keyword == "method") {
            compile_subroutine_dec();
        }
    }
}

void compilation_engine::compile_class_var_dec() {
    output << "<classVarDec>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        output << "<keyword> " << tokenizer.keyword() << " </keyword> " << std::endl;
    } else {
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;
    }
    char symbol;
    do {
        tokenizer.advance();
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;

        tokenizer.advance();
        symbol = tokenizer.symbol();
        write_symbol(output, symbol);
    } while (symbol == ',');
    output << "</classVarDec> " << std::endl;
}

void compilation_engine::compile_subroutine_dec() {
    output << "<subroutineDec>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        output << "<keyword> " << tokenizer.keyword() << " </keyword> " << std::endl;
    } else {
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;
    }
    tokenizer.advance();
    output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;

    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());

    compile_parameter_list();

    write_symbol(output, tokenizer.symbol());

    tokenizer.advance();
    compile_subroutine_body();

    output << "</subroutineDec>" << std::endl;
}

void compilation_engine::compile_parameter_list() {
    output << "<parameterList>" << std::endl;
    while (true) {
        tokenizer.advance();
        if (tokenizer.get_token_type() == SYMBOL) {
            char symbol = tokenizer.symbol();
            if (symbol == ')') {
                output << "</parameterList>" << std::endl;
                return;
            }
            write_symbol(output, symbol);
            tokenizer.advance();
        }
        if (tokenizer.get_token_type() == KEYWORD) {
            output << "<keyword> " << tokenizer.keyword() << " </keyword> " << std::endl;
        } else {
            output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;
        }
        tokenizer.advance();
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;
    }
}

void compilation_engine::compile_subroutine_body() {
    output << "<subroutineBody>" << std::endl;
    write_symbol(output, tokenizer.symbol());
    while (true) {
        tokenizer.advance();
        if (tokenizer.keyword() != "var") {
            break;
        }
        compile_var_dec();
    }
    compile_statements();
    write_symbol(output, tokenizer.symbol());
    output << "</subroutineBody>" << std::endl;
}

void compilation_engine::compile_var_dec() {
    output << "<varDec>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD) {
        output << "<keyword> " << tokenizer.keyword() << " </keyword> " << std::endl;
    } else {
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;
    }
    char symbol;
    do {
        tokenizer.advance();
        output << "<identifier> " << tokenizer.identifier() << " </identifier> " << std::endl;

        tokenizer.advance();
        symbol = tokenizer.symbol();
        write_symbol(output, symbol);
    } while (symbol == ',');
    output << "</varDec> " << std::endl;
}

void compilation_engine::compile_statements() {
    output << "<statements>" << std::endl;
    while (tokenizer.get_token_type() != SYMBOL || tokenizer.symbol() != '}') {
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
    output << "</statements>" << std::endl;
}

void compilation_engine::compile_let() {
    output << "<letStatement>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    if (tokenizer.symbol() == '[') {
        tokenizer.advance();
        compile_expression();
        write_symbol(output, tokenizer.symbol());
        tokenizer.advance();
        write_symbol(output, tokenizer.symbol());
    }
    tokenizer.advance();
    compile_expression();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    output << "</letStatement>" << std::endl;
}

void compilation_engine::compile_if() {
    output << "<ifStatement>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    compile_expression();
    write_symbol(output, tokenizer.symbol());

    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    compile_statements();
    write_symbol(output, tokenizer.symbol());

    tokenizer.advance();
    if (tokenizer.get_token_type() == KEYWORD && tokenizer.keyword() == "else") {
        output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
        tokenizer.advance();
        write_symbol(output, tokenizer.symbol());
        tokenizer.advance();
        compile_statements();
        write_symbol(output, tokenizer.symbol());
        tokenizer.advance();
    }

    output << "</ifStatement>" << std::endl;
}

void compilation_engine::compile_while() {
    output << "<whileStatement>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    compile_expression();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    compile_statements();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    output << "</whileStatement>" << std::endl;
}

#include <stdexcept>

void compilation_engine::compile_do() {
    output << "<doStatement>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
    tokenizer.advance();
    if (tokenizer.symbol() == '.') {
        write_symbol(output, tokenizer.symbol());
        tokenizer.advance();
        output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
        tokenizer.advance();
    }
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    compile_expression_list();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    output << "</doStatement>" << std::endl;
}

void compilation_engine::compile_return() {
    output << "<returnStatement>" << std::endl;
    output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
    tokenizer.advance();
    if (tokenizer.symbol() != ';') {
        compile_expression();
    }
    write_symbol(output, tokenizer.symbol());
    tokenizer.advance();
    output << "</returnStatement>" << std::endl;
}

std::unordered_set<char> operators = {
    '+', '-', '*', '/', '&', '|', '<', '>', '='
};

void compilation_engine::compile_expression() {
    output << "<expression>" << std::endl;
    // char symbol;
    while (true) {
        compile_term();
        char symbol = tokenizer.symbol();
        if (!operators.contains(symbol)) {
            output << "</expression>" << std::endl;
            return;
        }
        write_symbol(output, tokenizer.symbol());
        tokenizer.advance();
    }
}

std::unordered_set<char> symbolsFollowingIdentifier = {'.', '(', '['};

void compilation_engine::compile_term() {
    output << "<term>" << std::endl;
    switch (tokenizer.get_token_type()) {
        case SYMBOL: {
            write_symbol(output, tokenizer.symbol());
            if (tokenizer.symbol() == '(') {
                tokenizer.advance();
                compile_expression();
                write_symbol(output, tokenizer.symbol());
                tokenizer.advance();
            } else if (tokenizer.symbol() == '-' || tokenizer.symbol() == '~') {
                tokenizer.advance();
                compile_term();
            }
            break;
        }
        case INT_CONST: {
            output << "<integerConstant> " << tokenizer.int_val() << " </integerConstant>" << std::endl;
            tokenizer.advance();
            break;
        }
        case KEYWORD: {
            output << "<keyword> " << tokenizer.keyword() << " </keyword>" << std::endl;
            tokenizer.advance();
            break;
        }
        case IDENTIFIER: {
            output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
            tokenizer.advance();
            if (tokenizer.get_token_type() == SYMBOL && symbolsFollowingIdentifier.contains(tokenizer.symbol())) {
                char symbol = tokenizer.symbol();
                write_symbol(output, tokenizer.symbol());
                if (symbol == '[') {
                    tokenizer.advance();
                    compile_expression();
                }
                if (symbol == '.') {
                    tokenizer.advance();
                    output << "<identifier> " << tokenizer.identifier() << " </identifier>" << std::endl;
                    tokenizer.advance();
                    write_symbol(output, tokenizer.symbol());
                    tokenizer.advance();
                    compile_expression_list();
                }
                if (symbol == '(') {
                    tokenizer.advance();
                    compile_expression_list();
                }
                write_symbol(output, tokenizer.symbol());
                tokenizer.advance();
            }
            break;
        }
        case STRING_CONST: {
            output << "<stringConstant> " << tokenizer.string_val() << " </stringConstant>" << std::endl;
            tokenizer.advance();
            break;
        }
    }
    output << "</term>" << std::endl;
}

void compilation_engine::compile_expression_list() {
    output << "<expressionList>" << std::endl;
    while (true) {
        if (tokenizer.get_token_type() == SYMBOL) {
            if (tokenizer.symbol() == ')') {
                output << "</expressionList>" << std::endl;
                return;
            } else if (tokenizer.symbol() == ',') {
                std::cout << tokenizer.symbol() << std::endl;
                write_symbol(output, tokenizer.symbol());
                tokenizer.advance();
            }
        }
        compile_expression();
    }
}
