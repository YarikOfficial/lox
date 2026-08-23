#pragma once

#include "Callable.hpp"
#include "Stmt.hpp"
#include "Environment.hpp"

namespace lox {

class Function : public Callable {
private:
    const StmtFunction& declaration;
    std::shared_ptr<Environment> closure;
public:
    Function(const StmtFunction& declaration,
             std::shared_ptr<Environment> closure) :
        declaration(declaration),
        closure(closure)
    { }

    int arity() override;

    Object call(Interpreter& interpreter, 
                const std::vector<Object>& arguments) override;

    std::string toString() override;
};

}