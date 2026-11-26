#ifndef COMPILER_JACK_TOKENIZER_H
#define COMPILER_JACK_TOKENIZER_H

#include <fstream>
#include <string>

enum token_type {
    KEYWORD,
    SYMBOL,
    IDENTIFIER,
    INT_CONST,
    STRING_CONST
};

class jack_tokenizer {
public:
    jack_tokenizer(std::string inputPath);
    ~jack_tokenizer();

    bool had_more_tokens();
    void advance();
    token_type get_token_type();
    std::string keyword();
    char symbol();
    std::string identifier();
    int int_val();
    std::string string_val();
private:
    std::ifstream input;
    std::string token;
};


#endif
