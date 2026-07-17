#pragma once

#include "Token.hpp"
#include "Object.hpp"

#include <variant>
#include <memory>
#include <utility>

namespace lox {

enum class ExprType
{
    BINARY,
    GROUPING,
    LITERAL,
    UNARY,
    VARIABLE
};

struct Expr
{
    ExprType type;
    Expr(ExprType type) : type(type) {}
    virtual ~Expr() = default;
};

using ExprPtr = std::unique_ptr<Expr>;

struct ExprBinary : public Expr {
    ExprPtr left;
    Token oper;
    ExprPtr right;

    ExprBinary(ExprPtr left, const Token& oper, ExprPtr right) : 
        Expr(ExprType::BINARY), left(std::move(left)), 
        oper(oper), right(std::move(right)) 
        {}
};

struct ExprGrouping : public Expr {
    ExprPtr expression;

    ExprGrouping(ExprPtr expression) : 
        Expr(ExprType::GROUPING), expression(std::move(expression)) {}
};

struct ExprLiteral : public Expr {
    Object value;

    ExprLiteral(const Object& value) : 
        Expr(ExprType::LITERAL), value(value) {}
};

struct ExprUnary : public Expr {
    Token oper;
    ExprPtr right;

    ExprUnary(const Token& oper, ExprPtr right) : 
        Expr(ExprType::UNARY), oper(oper), 
        right(std::move(right)) {}
};

struct ExprVariable : public Expr {
    Token name;

    ExprVariable(const Token& name) : 
        Expr(ExprType::VARIABLE),
        name(name) {}
};

}
