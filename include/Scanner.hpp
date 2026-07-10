#pragma once

#include "ErrorReporter.hpp"
#include "Token.hpp"

#include <vector>

namespace kalt {

class Scanner {
private:
    ErrorReporter& reporter;
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 1;

    bool isAtEnd();

    void scanToken();
    void identifier();
    void number();
    void string();
    bool match(char expected);
    char peek();
    char peekNext();
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);
    bool isDigit(char c);
    char advance();
    void addToken(TokenType type);
    void addToken(TokenType type, const Object& literal);

public:
    Scanner(const std::string& source, ErrorReporter& reporter): 
        source(source),
        reporter(reporter)
    { }

    std::vector<Token> scanTokens();
};

}