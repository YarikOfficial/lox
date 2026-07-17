#pragma once

#include "Expr.hpp"

namespace lox {

enum class StmtType
{
    EXPRESSION,
    PRINT,
};

struct Stmt
{
    StmtType type;
    Stmt(StmtType type) : type(type) {}
    virtual ~Stmt() = default;
};

using StmtPtr = std::unique_ptr<Stmt>;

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

}
