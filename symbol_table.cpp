#include "symbol_table.h"

symbol_table::symbol_table() = default;

void symbol_table::start_subroutine() {
    subroutine_table.clear();
    count["local"] = 0;
    count["argument"] = 0;
}

void symbol_table::define(std::string name, std::string type, std::string kind) {
    if (kind == "this" || kind == "static") {
        class_table.try_emplace(name, type, kind, 0);
    } else {
        subroutine_table.try_emplace(name, type, kind, 0);
    }
    count[kind]++;
}

int symbol_table::var_count(std::string kind) {
    return count[kind];
}

std::string symbol_table::type_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].type;
    return class_table[name].type;
}

std::string symbol_table::kind_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].kind;
    return class_table[name].kind;
}

int symbol_table::index_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].index;
    return class_table[name].index;
}