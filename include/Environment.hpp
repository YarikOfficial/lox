#pragma once

#include "Object.hpp"
#include "Token.hpp"
#include "ErrorReporter.hpp"

#include <unordered_map>
#include <string>
#include <memory>

namespace lox {

class Environment {
private:
    std::shared_ptr<Environment> enclosing;
    std::unordered_map<std::string, Object> values;
public:
    Environment() = default;

    explicit Environment(std::shared_ptr<Environment> enclosing) :
        enclosing(enclosing) { }

    void define(const std::string& name, const Object& value);
    Object get(const Token& name);
    void assign(const Token& name, const Object& value);
};
    
}
