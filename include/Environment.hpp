#pragma once

#include "Object.hpp"
#include "Token.hpp"
#include "ErrorReporter.hpp"

#include <unordered_map>
#include <string>

namespace lox {

class Environment {
private:
    std::unordered_map<std::string, Object> values;
public:
    void define(const std::string& name, const Object& value);
    Object get(const Token& name);
    void assign(const Token& name, const Object& value);
};
    
}
