#pragma once

#include "Token.hpp"
#include "Object.hpp"

namespace kalt {

class Expr
{
 
};

class Binary : public Expr 
{
public:
    Binary(Expr left, Token oper, Expr right) : 
        left(left),
        oper(oper),
        right(right) 
    { }

    Expr left;
    Token oper;
    Expr right;
};

class Grouping : public Expr 
{
public:
    Grouping(Expr expression) : 
        expression(expression) 
    { }

    Expr expression;
};

class Literal : public Expr 
{
public:
    Literal(Object value) : 
        value(value) 
    { }

    Object value;
};

class Unary : public Expr 
{
public:
    Unary(Token oper, Expr right) : 
        oper(oper),
        right(right) 
    { }

    Token oper;
    Expr right;
};

}
