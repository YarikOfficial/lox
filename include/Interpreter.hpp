#pragma once

#include "Object.hpp"
#include "Expr.hpp"
#include "ErrorReporter.hpp"

namespace lox {

class Interpreter {
private:
    // Interpreter State
    ErrorReporter& reporter;

    // Interpreter Helpers
    bool isTruthy(const Object& object);
    bool isEqual(const Object& a, const Object& b);
    void checkNumberOperand(const Token& oper, const Object& operand);
    void checkNumberOperands(const Token& oper, 
                             const Object& right,
                             const Object& left);
    std::string stringify(const Object& object);

    // Interpreter
    Object interpretLiteral(const ExprLiteral& expr);
    Object interpretGrouping(const ExprGrouping& expr);
    Object interpretUnary(const ExprUnary& expr);
    Object interpretBinary(const ExprBinary& expr);
    Object interpretExpr(const Expr& expr);

public:
    Interpreter(ErrorReporter& reporter) : reporter(reporter) 
        {}
    void interpret(const Expr& expr);
};

}
