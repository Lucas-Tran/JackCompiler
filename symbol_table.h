#ifndef COMPILER_SYMBOL_TABLE_H
#define COMPILER_SYMBOL_TABLE_H

#include <unordered_map>
#include <string>

struct var_info {
    std::string type;
    std::string kind;
    int index;
};

class symbol_table {
public:
    symbol_table();

    void start_subroutine();
    void define(std::string name, std::string type, std::string kind);
    int var_count(std::string kind);
    std::string type_of(std::string name);
    std::string kind_of(std::string name);
    int index_of(std::string name);
private:
    std::unordered_map<std::string, var_info> class_table;
    std::unordered_map<std::string, var_info> subroutine_table;
    std::unordered_map<std::string, int> count;
};


#endif //COMPILER_SYMBOL_TABLE_H
