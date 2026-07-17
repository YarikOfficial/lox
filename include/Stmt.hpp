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
};

struct Stmt
{
    StmtType type;
    Stmt(StmtType type) : type(type) {}
    virtual ~Stmt() = default;
};

using StmtPtr = std::unique_ptr<Stmt>;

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
