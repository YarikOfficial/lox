#pragma once

#include "Token.hpp"
#include "Object.hpp"

#include <variant>
#include <memory>
#include <utility>

namespace kalt {

enum class ExprType
{
    BINARY,
    GROUPING,
    LITERAL,
    UNARY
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

    ExprBinary(ExprPtr left, Token oper, ExprPtr right) : 
        Expr(ExprType::BINARY), left(std::move(left)), 
        oper(std::move(oper)), right(std::move(right)) 
        {}
};

struct ExprGrouping : public Expr {
    ExprPtr expression;

    ExprGrouping(ExprPtr expression) : 
        Expr(ExprType::GROUPING), expression(std::move(expression)) {}
};

struct ExprLiteral : public Expr {
    Object value;

    ExprLiteral(Object value) : 
        Expr(ExprType::LITERAL), value(value) {}
};

struct ExprUnary : public Expr {
    Token oper;
    ExprPtr right;

    ExprUnary(Token oper, ExprPtr right) : 
        Expr(ExprType::UNARY), oper(std::move(oper)), 
        right(std::move(right)) {}
};

}
