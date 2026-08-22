#pragma once

#include "Callable.hpp"
#include "Stmt.hpp"
#include "Environment.hpp"

namespace lox {

class Function : public Callable {
private:
public:
    const StmtFunction& declaration;
    Function(const StmtFunction& declaration) :
        declaration(declaration)
    { }

    int arity() override;

    Object call(Interpreter& interpreter, 
                const std::vector<Object>& arguments) override;

    std::string toString() override;
};

}