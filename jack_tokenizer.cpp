#include "jack_tokenizer.h"
#include <unordered_set>
#include <algorithm>
#include <iostream>

std::unordered_set<std::string> keywords = {
    "class",
    "constructor",
    "function",
    "method",
    "field",
    "static",
    "var",
    "int",
    "char",
    "boolean",
    "void",
    "true",
    "false",
    "null",
    "this",
    "let",
    "do",
    "if",
    "else",
    "while",
    "return",
};

std::unordered_set<char> symbols = {
    '{', '}', '(', ')', '[', ']',
    '.', ',', ';', '+', '-', '*',
    '/', '&', '|', '<', '>', '=', '~'
};

jack_tokenizer::jack_tokenizer(std::string inputPath): input(inputPath) {}

jack_tokenizer::~jack_tokenizer() {
    input.close();
}

bool jack_tokenizer::had_more_tokens() {
    while (true) {
        input >> std::ws;
        if (!input.eof() && input.peek() == '/') {
            char tmp;
            input >> tmp;
            if (input.peek() == '/') {
                input.ignore(256, '\n');
            } else if (input.peek() == '*') {
                while (true) {
                    input.get(tmp);
                    if (tmp == '*') {
                        input >> tmp;
                        if (tmp == '/') {
                            break;
                        }
                    }
                }
            } else {
                input.putback(tmp);
                break;
            }
        } else {
            break;
        }
    }
    return !input.eof();
}

void jack_tokenizer::advance() {
    if (!had_more_tokens()) return;
    char nextChar;
    input.get(nextChar);
    token = nextChar;
    if (symbols.contains(nextChar)) {
        return;
    }
    if (nextChar == '"') {
        while (!input.eof()) {
            input.get(nextChar);
            if (nextChar == '"') {
                return;
            }
            token += nextChar;
        }
    }
    while (!input.eof() && !std::isspace(input.peek()) && !symbols.contains(input.peek())) {
        input >> nextChar;
        token += nextChar;
    }
}

token_type jack_tokenizer::get_token_type() {
    bool isdigit = std::all_of(token.begin(), token.end(), [](unsigned char c) {
        return std::isdigit(c);
    });
    if (isdigit) {
        return INT_CONST;
    }
    if (token[0] == '"') {
        return STRING_CONST;
    }
    if (token.size() == 1 && symbols.contains(token[0])) {
        return SYMBOL;
    }
    if (keywords.contains(token)) {
        return KEYWORD;
    }
    return IDENTIFIER;
}

std::string jack_tokenizer::keyword() {
    return token;
}

char jack_tokenizer::symbol() {
    return token[0];
}

std::string jack_tokenizer::identifier() {
    return token;
}

int jack_tokenizer::int_val() {
    return std::stoi(token);
}

std::string jack_tokenizer::string_val() {
    return token.substr(1, token.size() - 1);
}
