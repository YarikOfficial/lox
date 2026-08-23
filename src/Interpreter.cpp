#include "Interpreter.hpp"
#include <print>

namespace lox {

void Interpreter::interpret(const std::vector<StmtPtr>& statements) {
    try {
        for (const StmtPtr& statement : statements) {
            interpretStmt(*statement);
        }
    }
    catch (const RuntimeError& error) {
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

    if (std::holds_alternative<std::shared_ptr<Callable>>(object)) {
        return std::get<std::shared_ptr<Callable>>(object)->toString();
    }

    std::unreachable();
}

void Interpreter::interpretStmt(const Stmt& stmt) {
    switch (stmt.type) 
    {
    case StmtType::FUNCTION:
        interpretFunction(static_cast<const StmtFunction&>(stmt));
        break;
    case StmtType::VAR: 
        interpretVar(static_cast<const StmtVar&>(stmt));   
        break;
    case StmtType::EXPRESSION: 
        interpretExpr(static_cast<const StmtExpr&>(stmt));   
        break;
    case StmtType::IF:
        interpretIf(static_cast<const StmtIf&>(stmt));
        break;
    case StmtType::WHILE:
        interpretWhile(static_cast<const StmtWhile&>(stmt));
        break;
    case StmtType::PRINT:
        interpretPrint(static_cast<const StmtPrint&>(stmt));   
        break;
    case StmtType::BLOCK:
        interpretBlock(static_cast<const StmtBlock&>(stmt).statements,
                       environment);   
        break;
    case StmtType::RETURN:
        interpretReturn(static_cast<const StmtReturn&>(stmt));
        break;
    }
}

void Interpreter::interpretReturn(const StmtReturn& stmt) {
    Object value = std::monostate{};
    if (stmt.value != nullptr) value = evaluateExpr(*stmt.value);

    throw Return(value);
}

void Interpreter::interpretFunction(const StmtFunction& stmt) {
    auto function = std::make_shared<Function>(stmt, environment);
    environment->define(stmt.name.lexeme, function);
}

void Interpreter::interpretBlock(const std::vector<StmtPtr>& statements,
                                const std::shared_ptr<Environment>& environment) {
    std::shared_ptr<Environment> previous = this->environment;

    try {
        this->environment = environment;

        for (const StmtPtr& statement : statements) {
            interpretStmt(*statement);
        }
    }
    catch (...) {
        this->environment = previous;    
        throw;
    }

    this->environment = previous;    
}

void Interpreter::interpretVar(const StmtVar& stmt) {
    Object value = std::monostate{};
    if (stmt.initializer != nullptr) {
        value = evaluateExpr(*stmt.initializer);
    }

    environment->define(stmt.name.lexeme, value);
}

void Interpreter::interpretPrint(const StmtPrint& stmt) {
    Object value = evaluateExpr(*stmt.expression);

    std::println("{}", stringify(value));
}

void Interpreter::interpretExpr(const StmtExpr& stmt) {
    evaluateExpr(*stmt.expression);   
}

void Interpreter::interpretIf(const StmtIf& stmt) {
    if (isTruthy(evaluateExpr(*stmt.condition))) {
        interpretStmt(*stmt.thenBranch);
    }
    else if (stmt.elseBranch != nullptr) {
        interpretStmt(*stmt.elseBranch);
    }
}

void Interpreter::interpretWhile(const StmtWhile& stmt) {
    while (isTruthy(evaluateExpr(*stmt.condition))) {
        interpretStmt(*stmt.body);
    }
}

Object Interpreter::evaluateExpr(const Expr& expr) {
    switch (expr.type)
    {
    case ExprType::CALL:
        return evaluateCall(static_cast<const ExprCall&>(expr));
        break;
    case ExprType::BINARY: 
        return evaluateBinary(static_cast<const ExprBinary&>(expr)); 
        break;
    case ExprType::LOGICAL: 
        return evaluateLogical(static_cast<const ExprLogical&>(expr)); 
        break;
    case ExprType::GROUPING:
        return evaluateGrouping(static_cast<const ExprGrouping&>(expr)); 
        break;
    case ExprType::LITERAL:
        return evaluateLiteral(static_cast<const ExprLiteral&>(expr)); 
        break;
    case ExprType::UNARY:
        return evaluateUnary(static_cast<const ExprUnary&>(expr)); 
        break;
    case ExprType::VARIABLE:
        return evaluateVariable(static_cast<const ExprVariable&>(expr));
    case ExprType::ASSIGN: 
        return evaluateAssign(static_cast<const ExprAssign&>(expr)); 
        break;
    }

    std::unreachable();
}

Object Interpreter::evaluateLiteral(const ExprLiteral& expr) {
    return expr.value;
}

Object Interpreter::evaluateGrouping(const ExprGrouping& expr) {
    return evaluateExpr(*expr.expression);
}

Object Interpreter::evaluateUnary(const ExprUnary& expr) {
    Object right = evaluateExpr(*expr.right);

    switch (expr.oper.type) {
        case TokenType::MINUS:
            checkNumberOperand(expr.oper, right);
            return -get<double>(right);
        case TokenType::BANG:
            return !isTruthy(right);
    }

    std::unreachable();
}

Object Interpreter::evaluateVariable(const ExprVariable& expr) {
    return environment->get(expr.name);
}

Object Interpreter::evaluateAssign(const ExprAssign& expr) {
    Object value = evaluateExpr(*expr.value);
    environment->assign(expr.name, value);
    return value;
}

Object Interpreter::evaluateLogical(const ExprLogical& expr) {
    Object left = evaluateExpr(*expr.left);
    
    if (expr.oper.type == TokenType::OR) {
        if (isTruthy(left)) return left;
    }
    else {
        if (!isTruthy(left)) return left;
    }

    return evaluateExpr(*expr.right);
}

Object Interpreter::evaluateCall(const ExprCall& expr) {
    Object callee = evaluateExpr(*expr.callee);

    std::vector<Object> arguments;
    for (const ExprPtr& argument : expr.arguments) {
        arguments.push_back(evaluateExpr(*argument));
    }

    if (!std::holds_alternative<std::shared_ptr<Callable>>(callee)) {
        throw RuntimeError(
            expr.paren, "Can only call functions and classes."
        );
    }

    auto function = std::get<std::shared_ptr<Callable>>(callee);

    if (arguments.size() != function->arity()) {
        throw RuntimeError(
            expr.paren,
            "Expected " + std::to_string(function->arity()) +
            " arguments but got " +
            std::to_string(arguments.size()) + "."
        );
    }

    return function->call(*this, arguments);
}

Object Interpreter::evaluateBinary(const ExprBinary& expr) {
    Object left = evaluateExpr(*expr.left);
    Object right = evaluateExpr(*expr.right);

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
        case TokenType::EQUAL_EQUAL:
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