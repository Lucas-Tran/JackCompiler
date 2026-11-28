#include "symbol_table.h"
#include <stdexcept>

symbol_table::symbol_table() = default;

void symbol_table::start_subroutine() {
    subroutine_table.clear();
    count["local"] = 0;
    count["argument"] = 0;
}

void symbol_table::define(std::string name, std::string type, std::string kind) {
    if (kind == "this" || kind == "static") {
        class_table.try_emplace(name, type, kind, var_count(kind));
    } else {
        subroutine_table.try_emplace(name, type, kind, var_count(kind));
    }
    count[kind]++;
}

int symbol_table::var_count(std::string kind) {
    return count[kind];
}

std::string symbol_table::type_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].type;
    if (class_table.contains(name)) return class_table[name].type;
    throw std::runtime_error("Variable " + name + "does not exist");
}

std::string symbol_table::kind_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].kind;
    if (class_table.contains(name)) return class_table[name].kind;
    throw std::runtime_error("Variable " + name + "does not exist");
}

int symbol_table::index_of(std::string name) {
    if (subroutine_table.contains(name)) return subroutine_table[name].index;
    if (class_table.contains(name)) return class_table[name].index;
    throw std::runtime_error("Variable " + name + "does not exist");
}