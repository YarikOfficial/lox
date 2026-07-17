#pragma once

#include "Object.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "ErrorReporter.hpp"
#include "Environment.hpp"

#include <vector>

namespace lox {

class Interpreter {
private:
    // Interpreter State
    ErrorReporter& reporter;
    Environment environment;

    // Interpreter Helpers
    bool isTruthy(const Object& object);
    bool isEqual(const Object& a, const Object& b);
    void checkNumberOperand(const Token& oper, const Object& operand);
    void checkNumberOperands(const Token& oper, 
                             const Object& right,
                             const Object& left);
    std::string stringify(const Object& object);

    // Interpreter
    void interpretStmt(const Stmt& stmt);
    void interpretVar(const StmtVar& stmt);
    void interpretPrint(const StmtPrint& stmt);
    void interpretExpr(const StmtExpr& stmt);

    Object evaluateExpr(const Expr& expr);
    Object evaluateAssign(const ExprAssign& expr);
    Object evaluateLiteral(const ExprLiteral& expr);
    Object evaluateGrouping(const ExprGrouping& expr);
    Object evaluateUnary(const ExprUnary& expr);
    Object evaluateVariable(const ExprVariable& expr);
    Object evaluateBinary(const ExprBinary& expr);

public:
    Interpreter(ErrorReporter& reporter) : reporter(reporter) 
        {}
    void interpret(const std::vector<StmtPtr>& statements);
};

}
