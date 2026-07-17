#include "Environment.hpp"

namespace lox {

void Environment::define(const std::string& name, const Object& value) {
    values[name] = value;
}

Object Environment::get(const Token& name) {
    auto it = values.find(name.lexeme);
    if (it != values.end()) {
        return it->second;
    }

    throw RuntimeError(name, 
        "Undefined variable '" + name.lexeme + "'.");
}

}