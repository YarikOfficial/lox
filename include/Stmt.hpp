#pragma once

#include "Expr.hpp"

#include <vector>

namespace lox {

enum class StmtType
{
    EXPRESSION,
    PRINT,
    VAR,
    BLOCK,
    IF,
    WHILE,
    FUNCTION,
    RETURN,
};

struct Stmt
{
    StmtType type;
    Stmt(StmtType type) : type(type) {}
    virtual ~Stmt() = default;
};

using StmtPtr = std::unique_ptr<Stmt>;

struct StmtFunction : public Stmt {
    Token name;
    std::vector<Token> params;
    std::vector<StmtPtr> body;

    StmtFunction(Token name, std::vector<Token> params,
                 std::vector<StmtPtr> body) :
        Stmt(StmtType::FUNCTION),
        name(std::move(name)),
        params(std::move(params)),
        body(std::move(body))
    { }
};

struct StmtReturn : public Stmt {
    Token keyword;
    ExprPtr value;

    StmtReturn(Token keyword, ExprPtr value) :
        Stmt(StmtType::RETURN),
        keyword(keyword), 
        value(std::move(value))
    { }
};

struct StmtWhile : public Stmt {
    ExprPtr condition;
    StmtPtr body;

    StmtWhile(ExprPtr condition, StmtPtr body) : 
        Stmt(StmtType::WHILE),
        condition(std::move(condition)),
        body(std::move(body))
    { }
};

struct StmtIf : public Stmt {
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;

    StmtIf(ExprPtr condition, StmtPtr thenBranch, StmtPtr elseBranch) :
            Stmt(StmtType::IF),
            condition(std::move(condition)),
            thenBranch(std::move(thenBranch)),
            elseBranch(std::move(elseBranch)) 
        { }
};

struct StmtBlock : public Stmt {
    std::vector<StmtPtr> statements;

    StmtBlock(std::vector<StmtPtr> statements) : 
        Stmt(StmtType::BLOCK),
        statements(std::move(statements)) 
    { }
};

struct StmtExpr : public Stmt {
    ExprPtr expression;

    StmtExpr(ExprPtr expression) : 
        Stmt(StmtType::EXPRESSION),
        expression(std::move(expression)) 
        {}
};

struct StmtPrint : public Stmt {
    ExprPtr expression;

    StmtPrint(ExprPtr expression) : 
        Stmt(StmtType::PRINT),
        expression(std::move(expression)) 
        {}
};

struct StmtVar : public Stmt {
    Token name;
    ExprPtr initializer;

    StmtVar(const Token& name, ExprPtr expression) : 
        Stmt(StmtType::VAR),
        name(name),
        initializer(std::move(expression)) 
        {}
};

}
