#pragma once

#include "Object.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "ErrorReporter.hpp"
#include "Environment.hpp"
#include "Callable.hpp"
#include "Function.hpp"
#include "Return.hpp"

#include <vector>
#include <ctime>

namespace lox {

class Clock : public Callable {
public:
    int arity() override { return 0; }

    Object call(Interpreter& interpreter,
                const std::vector<Object>& arguments) override
    {
        return static_cast<double>(std::time(nullptr));
    }

    std::string toString() override { return "<native fn>"; }
};

class Interpreter {
private:
    // Interpreter Helpers
    bool isTruthy(const Object& object);
    bool isEqual(const Object& a, const Object& b);
    void checkNumberOperand(const Token& oper, const Object& operand);
    void checkNumberOperands(const Token& oper, 
                             const Object& right,
                             const Object& left);
    std::string stringify(const Object& object);
public:
    // Interpreter State
    ErrorReporter& reporter;
    std::shared_ptr<Environment> globals = std::make_shared<Environment>();
    std::shared_ptr<Environment> environment = globals;

    Interpreter(ErrorReporter& reporter) : reporter(reporter) { 
        globals->define("clock", std::make_shared<Clock>());
    }

    void interpret(const std::vector<StmtPtr>& statements);

    // Statements
    void interpretStmt(const Stmt& stmt);
    void interpretFunction(const StmtFunction& stmt);
    void interpretVar(const StmtVar& stmt);
    void interpretPrint(const StmtPrint& stmt);
    void interpretExpr(const StmtExpr& stmt);
    void interpretIf(const StmtIf& stmt);
    void interpretWhile(const StmtWhile& stmt);
    void interpretBlock(const std::vector<StmtPtr>& statements,
                        const std::shared_ptr<Environment>& environment);
    void interpretReturn(const StmtReturn& stmt);

    // Expressions
    Object evaluateExpr(const Expr& expr);
    Object evaluateAssign(const ExprAssign& expr);
    Object evaluateLiteral(const ExprLiteral& expr);
    Object evaluateGrouping(const ExprGrouping& expr);
    Object evaluateUnary(const ExprUnary& expr);
    Object evaluateVariable(const ExprVariable& expr);
    Object evaluateLogical(const ExprLogical& expr);
    Object evaluateBinary(const ExprBinary& expr);
    Object evaluateCall(const ExprCall& expr);
};

}
