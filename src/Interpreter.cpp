#include "Interpreter.hpp"
#include <print>

namespace lox {

void Interpreter::interpret(const Expr& expr) {
    try {
        Object value = interpretExpr(expr);
        std::println("{}", stringify(value));
    }
    catch (RuntimeError error) {
        reporter.runtimeError(error);
    }
}

std::string Interpreter::stringify(const Object& object) {
    if (std::holds_alternative<std::monostate>(object)) return "nil";

    if (std::holds_alternative<double>(object)) {
        std::string text = std::to_string(std::get<double>(object));
        if (text.ends_with(".000000")) {
            text = text.substr(0, text.length() - 7);
        }
        return text;
    }

    if (std::holds_alternative<std::string>(object)) 
        return std::get<std::string>(object);

    if (std::holds_alternative<bool>(object))
        return std::to_string(std::get<bool>(object));

    std::unreachable();
}

Object Interpreter::interpretLiteral(const ExprLiteral& expr) {
    return expr.value;
}
Object Interpreter::interpretGrouping(const ExprGrouping& expr) {
    return interpretExpr(*expr.expression);
}
Object Interpreter::interpretUnary(const ExprUnary& expr) {
    Object right = interpretExpr(*expr.right);

    switch (expr.oper.type) {
        case TokenType::MINUS:
            checkNumberOperand(expr.oper, right);
            return -get<double>(right);
        case TokenType::BANG:
            return !isTruthy(right);
    }

    std::unreachable();
}
Object Interpreter::interpretBinary(const ExprBinary& expr) {
    Object left = interpretExpr(*expr.left);
    Object right = interpretExpr(*expr.right);

    switch (expr.oper.type) {
        case TokenType::GREATER:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) > get<double>(right);
        case TokenType::GREATER_EQUAL:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) >= get<double>(right);
        case TokenType::LESS:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) < get<double>(right);
        case TokenType::LESS_EQUAL:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) <= get<double>(right);
        case TokenType::BANG_EQUAL:
            return !isEqual(left, right);
        case TokenType::EQUAL:
            return isEqual(left, right);
        case TokenType::MINUS:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) - get<double>(right);
        case TokenType::PLUS:
            if (std::holds_alternative<double>(left) &&
                std::holds_alternative<double>(right))
                return get<double>(left) + get<double>(right);
            if (std::holds_alternative<std::string>(left) &&
                std::holds_alternative<std::string>(right))
                return get<std::string>(left) + get<std::string>(right);
            throw RuntimeError(expr.oper,
                    "Operands must be two numbers or two strings.");
        case TokenType::SLASH:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) / get<double>(right);
        case TokenType::STAR:
            checkNumberOperands(expr.oper, left, right);
            return get<double>(left) * get<double>(right);
    }

    std::unreachable();
}
Object Interpreter::interpretExpr(const Expr& expr) {
    switch (expr.type)
    {
    case ExprType::BINARY: 
        return interpretBinary(static_cast<const ExprBinary&>(expr)); 
        break;
    case ExprType::GROUPING:
        return interpretGrouping(static_cast<const ExprGrouping&>(expr)); 
        break;
    case ExprType::LITERAL:
        return interpretLiteral(static_cast<const ExprLiteral&>(expr)); 
        break;
    case ExprType::UNARY:
        return interpretUnary(static_cast<const ExprUnary&>(expr)); 
        break;
    }

    std::unreachable();
}

bool Interpreter::isTruthy(const Object& object) {
    if (std::holds_alternative<std::monostate>(object)) return false;
    if (std::holds_alternative<bool>(object)) return std::get<bool>(object);
    return true;
}

bool Interpreter::isEqual(const Object& a, const Object& b) {
    return a == b; // NaN != NaN (IEEE 754) это несоответствует Lox
}

void Interpreter::checkNumberOperand(const Token& oper, 
                                     const Object& operand) {
    if (std::holds_alternative<double>(operand)) return;
    
    throw RuntimeError(oper, "Operand must be a number.");
}

void Interpreter::checkNumberOperands(const Token& oper, 
                                     const Object& left,
                                     const Object& right) {
    if (std::holds_alternative<double>(left) &&
        std::holds_alternative<double>(left)) 
        return;
    
    throw RuntimeError(oper, "Operands must be numbers.");
}

}