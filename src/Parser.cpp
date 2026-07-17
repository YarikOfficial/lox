#include "Parser.hpp"

namespace lox {

std::vector<StmtPtr> Parser::parse() {
    std::vector<StmtPtr> statements;

    while (!isAtEnd()) {
        statements.push_back(declaration());
    }

    return statements;
}

StmtPtr Parser::declaration() {
    try {
        if (match({TokenType::VAR})) return varDeclaration();

        return statement();
    }
    catch (const ParseError& error) {
        synchronize();
        return nullptr;
    }
}

StmtPtr Parser::varDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");

    ExprPtr initializer = nullptr;
    if (match({TokenType::EQUAL})) {
        initializer = expression();
    }

    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    return std::make_unique<StmtVar>(name, std::move(initializer));
}

StmtPtr Parser::statement() {
    if (match({TokenType::PRINT})) 
        return printStatement();
    if (match({TokenType::LEFT_BRACE})) 
        return std::make_unique<StmtBlock>(block());

    return expressionStatement();
}

StmtPtr Parser::expressionStatement() {
    ExprPtr expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_unique<StmtExpr>(std::move(expr));
}

StmtPtr Parser::printStatement() {
    ExprPtr value = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_unique<StmtPrint>(std::move(value));
}

std::vector<StmtPtr> Parser::block() {
    std::vector<StmtPtr> statements;

    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd()) {
        statements.push_back(declaration());
    }

    consume(TokenType::RIGHT_BRACE, "Expect '}' after block.");
    return statements;
}

ExprPtr Parser::expression() {
    return assignment();
}

ExprPtr Parser::assignment() {
    ExprPtr expr = equality();

    if (match({TokenType::EQUAL})) {
        const Token& equals = previous();
        ExprPtr value = assignment();

        if (expr->type == ExprType::VARIABLE) {
            const Token& name = static_cast<ExprVariable*>(expr.get())->name;
            return std::make_unique<ExprAssign>(name, std::move(value));
        }

        error(equals, "Invalid assignment target.");
    }

    return expr;
}

ExprPtr Parser::equality() {
    ExprPtr expr = comparison();

    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
        const Token& op = previous();
        ExprPtr right = comparison();

        expr = std::make_unique<ExprBinary>(
            std::move(expr), 
            op, 
            std::move(right)
        );
    }

    return expr;
}

ExprPtr Parser::comparison() {
    ExprPtr expr = term();

    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL,
                  TokenType::LESS, TokenType::LESS_EQUAL})) {
        const Token& op = previous();
        ExprPtr right = term();

        expr = std::make_unique<ExprBinary>(
            std::move(expr),
            op,
            std::move(right)
        );
    }

    return expr;
}

ExprPtr Parser::term() {
    ExprPtr expr = factor();

    while (match({TokenType::PLUS, TokenType::MINUS})) {
        const Token& op = previous();
        ExprPtr right = factor();
        expr = std::make_unique<ExprBinary>(
            std::move(expr),
            op,
            std::move(right)
        );
    }

    return expr;
}

ExprPtr Parser::factor() {
    ExprPtr expr = unary();

    while (match({TokenType::SLASH, TokenType::STAR})) {
        const Token& op = previous();
        ExprPtr right = unary();
        expr = std::make_unique<ExprBinary>(
            std::move(expr),
            op,
            std::move(right)
        );
    }

    return expr;
}

ExprPtr Parser::unary() {
    if (match({TokenType::BANG, TokenType::MINUS})) {
        const Token& op = previous();
        ExprPtr right = unary();
        return std::make_unique<ExprUnary>(op, std::move(right));
    }

    return primary();
}

ExprPtr Parser::primary() {
    if (match({TokenType::FALSE}))
        return std::make_unique<ExprLiteral>(false);
    if (match({TokenType::TRUE}))
        return std::make_unique<ExprLiteral>(true);
    if (match({TokenType::NIL}))
        return std::make_unique<ExprLiteral>(std::monostate{});
    if (match({TokenType::NUMBER, TokenType::STRING}))
        return std::make_unique<ExprLiteral>(previous().literal);
    if (match({TokenType::IDENTIFIER}))
        return std::make_unique<ExprVariable>(previous());
    if (match({TokenType::LEFT_PAREN})) {
        ExprPtr expr = expression();
        consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
        return std::make_unique<ExprGrouping>(std::move(expr));
    }

    throw error(peek(), "Expect expression.");
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }

    return false;
}

const Token& Parser::consume(TokenType type, std::string message) {
    if (check(type)) return advance();

    throw error(peek(), message);
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().type == type;
}

const Token& Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() {
    return peek().type == TokenType::END_OF_FILE;
}

const Token& Parser::peek() {
    return tokens.at(current);
}

const Token& Parser::previous() {
    return tokens.at(current - 1);
}

void Parser::synchronize() {
    advance();

    while (!isAtEnd()) {
        if (previous().type == TokenType::SEMICOLON ) return;

        switch (peek().type) {
            case TokenType::CLASS:
            case TokenType::FUN:
            case TokenType::VAR:
            case TokenType::FOR:
            case TokenType::IF:
            case TokenType::WHILE:
            case TokenType::PRINT:
            case TokenType::RETURN:
                return;
        }

        advance();
    }
}
    
}