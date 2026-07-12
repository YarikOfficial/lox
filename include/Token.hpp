#pragma once

#include "TokenType.hpp"
#include "Object.hpp"

#include <string>

namespace kalt {

class Token {
public:
    TokenType type;
    std::string lexeme;
    Object literal;
    int line; 

    Token(TokenType type, 
        const std::string& lexeme, 
        const Object& literal, 
        int line):

        type(type),
        lexeme(lexeme),
        literal(literal),
        line(line)
    { }

    std::string toString() const {
        return std::to_string(static_cast<int>(type)) + " " + lexeme;
    }
};

}