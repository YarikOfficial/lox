#pragma once

#include "Token.hpp"
#include "Expr.hpp"
#include "ErrorReporter.hpp"

#include <vector>
#include <memory>

namespace kalt {

class Parser {
private:
    class ParseError : public std::runtime_error {
    public:
        ParseError() : std::runtime_error("") {}   
    };
    ErrorReporter& reporter;
    const std::vector<Token>& tokens;
    int current;

    bool match(std::initializer_list<TokenType> types);
    const Token& consume(TokenType type, std::string message);
    bool check(TokenType type);
    const Token& advance();
    bool isAtEnd();
    const Token& peek();
    const Token& previous();

public:
    Parser(const std::vector<Token>& tokens, ErrorReporter& reporter) : 
            tokens(tokens),
            reporter(reporter)
    { };
    // Syntax Grammar
    ExprPtr expression();
    ExprPtr equality();     // != ==
    ExprPtr comparison();   // > >= < <=
    ExprPtr term();         // - +
    ExprPtr factor();       // / *
    ExprPtr unary();        // ! -
    ExprPtr primary();      // num str true false nil

    ParseError error(
            const Token& token,
            const std::string& message) {
        reporter.error(token, message);
        return ParseError{};
    }
};

}