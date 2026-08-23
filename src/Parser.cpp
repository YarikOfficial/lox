#include "Parser.hpp"
#include <iostream>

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
        if (match({TokenType::FUN})) return function("function");
        if (match({TokenType::VAR})) return varDeclaration();

        return statement();
    }
    catch (const ParseError& error) {
        synchronize();
        return nullptr;
    }
}

StmtPtr Parser::function(const std::string& kind) {
    Token name = consume(TokenType::IDENTIFIER, "Expect " + kind + " name.");

    consume(TokenType::LEFT_PAREN, "Expect '(' after " + kind + " name.");
    std::vector<Token> parameters;
    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (parameters.size() >= 255) {
                error(peek(), "Can't have more than 255 parameters.");
            }

            parameters.push_back(
                consume(TokenType::IDENTIFIER, "Expect parameter name.")
            );
        } while (match({TokenType::COMMA}));
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after parameters.");

    consume(TokenType::LEFT_BRACE, "Expect '{' before " + kind + " body.");
    std::vector<StmtPtr> body = block();
    return std::make_unique<StmtFunction>(
        std::move(name), 
        std::move(parameters), 
        std::move(body)
    );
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
    if (match({TokenType::IF}))
        return ifStatement();
    if (match({TokenType::WHILE}))
        return whileStatement();
    if (match({TokenType::FOR}))
        return forStatement();
    if (match({TokenType::PRINT})) 
        return printStatement();
    if (match({TokenType::LEFT_BRACE})) 
        return std::make_unique<StmtBlock>(block());
    if (match({TokenType::RETURN}))
        return returnStatement();

    return expressionStatement();
}

StmtPtr Parser::returnStatement() {
    Token keyword = previous();
    ExprPtr value = nullptr;
    if (!check(TokenType::SEMICOLON)) {
        value = expression();
    }

    consume(TokenType::SEMICOLON, "Expect ';' after return value.");
    return std::make_unique<StmtReturn>(keyword, std::move(value));
}

StmtPtr Parser::ifStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'if'.");
    ExprPtr condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after if condition.");

    StmtPtr thenBranch = statement();
    StmtPtr elseBranch = nullptr;
    if (match({TokenType::ELSE})) {
        elseBranch = statement();
    }

    return std::make_unique<StmtIf>(
        std::move(condition), 
        std::move(thenBranch), 
        std::move(elseBranch)
    );
}

StmtPtr Parser::whileStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'while'.");
    ExprPtr condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after condition.");
    StmtPtr body = statement();

    return std::make_unique<StmtWhile>(
        std::move(condition),
        std::move(body)
    );
}

StmtPtr Parser::forStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'for'.");

    StmtPtr initializer = nullptr;
    if (match({TokenType::SEMICOLON})) {
        initializer = nullptr;
    }
    else if (match({TokenType::VAR})) {
        initializer = varDeclaration();
    }
    else {
        initializer = expressionStatement();
    }

    ExprPtr condition = nullptr;
    if (!check(TokenType::SEMICOLON)) {
        condition = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition.");

    ExprPtr increment = nullptr;
    if (!check(TokenType::RIGHT_PAREN)) {
        increment = expression();
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after for clauses.");

    StmtPtr body = statement();

    if (increment != nullptr) {
        std::vector<StmtPtr> stmts;
        stmts.push_back(std::move(body));
        stmts.push_back(std::make_unique<StmtExpr>(std::move(increment)));
        body = std::make_unique<StmtBlock>(std::move(stmts));
    }

    if (condition == nullptr) {
        condition = std::make_unique<ExprLiteral>(true);
    }
    body = std::make_unique<StmtWhile>(
        std::move(condition), 
        std::move(body)
    );

    if (initializer != nullptr) {
        std::vector<StmtPtr> stmts;
        stmts.push_back(std::move(initializer));
        stmts.push_back(std::move(body));
        body = std::make_unique<StmtBlock>(std::move(stmts));
    }

    return body;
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
    ExprPtr expr = logic_or();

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

ExprPtr Parser::logic_or() {
    ExprPtr expr = logic_and();

    while (match({TokenType::OR})) {
        const Token& op = previous();
        ExprPtr right = logic_and();
        expr = std::make_unique<ExprLogical>(
            std::move(expr), 
            op, 
            std::move(right)
        );
    }

    return expr;
}

ExprPtr Parser::logic_and() {
    ExprPtr expr = equality();

    while (match({TokenType::AND})) {
        const Token& op = previous();
        ExprPtr right = equality();
        expr = std::make_unique<ExprLogical>(
            std::move(expr), 
            op, 
            std::move(right)
        );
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

    return call();
}

ExprPtr Parser::call() {
    ExprPtr expr = primary();

    while (true) {
        if (match({TokenType::LEFT_PAREN})) {
            expr = finishCall(std::move(expr));
        }
        else break;
    }

    return expr;
}

ExprPtr Parser::finishCall(ExprPtr callee) {
    std::vector<ExprPtr> arguments;

    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (arguments.size() >= 255) {
                error(peek(), "Can't have more than 255 arguments.");
            }
            arguments.push_back(std::move(expression()));
        } while (match({TokenType::COMMA}));
    }

    Token paren = consume(TokenType::RIGHT_PAREN,
                          "Expect ')' after arguments.");

    return std::make_unique<ExprCall>(
        std::move(callee), 
        paren, 
        std::move(arguments)
    );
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