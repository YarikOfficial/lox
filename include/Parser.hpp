#pragma once

#include "Token.hpp"
#include "Expr.hpp"
#include "ErrorReporter.hpp"

#include <vector>
#include <memory>

namespace lox {

class Parser {
private:
    // Parser State
    ErrorReporter& reporter;
    const std::vector<Token>& tokens;
    int current = 0;

    // Parse Helpers
    bool match(std::initializer_list<TokenType> types);
    const Token& consume(TokenType type, std::string message);
    bool check(TokenType type);
    const Token& advance();
    bool isAtEnd();
    const Token& peek();
    const Token& previous();

    // Syntax Grammar
    ExprPtr expression();
    ExprPtr equality();     // != ==
    ExprPtr comparison();   // > >= < <=
    ExprPtr term();         // - +
    ExprPtr factor();       // / *
    ExprPtr unary();        // ! -
    ExprPtr primary();      // num str true false nil

    // Syntax Error Handling
    struct ParseError {};

    ParseError error(
            const Token& token,
            const std::string& message) {
        reporter.error(token, message);
        return ParseError{};
    }

public:
    Parser(const std::vector<Token>& tokens, ErrorReporter& reporter) : 
            tokens(tokens),
            reporter(reporter)
    { };

    ExprPtr parse();
    void synchronize(); // Panic Mode
};

}