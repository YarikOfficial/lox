#pragma once

#include "Token.hpp"
#include "Object.hpp"

#include <variant>
#include <memory>

namespace kalt {

struct Expr;

struct Binary {
    std::unique_ptr<Expr> left;
    Token oper;
    std::unique_ptr<Expr> right;
};

struct Grouping {
    std::unique_ptr<Expr> expression;
};

struct Literal {
    Object value;
};

struct Unary {
    Token oper;
    std::unique_ptr<Expr> right;
};

struct Expr
{
    std::variant<Binary, Grouping, Literal, Unary> value;
};

}
