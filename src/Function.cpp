#include "Function.hpp"
#include "Interpreter.hpp"

namespace lox {

int Function::arity() {
    return declaration.params.size();
}

Object Function::call(Interpreter& interpreter, 
                      const std::vector<Object>& arguments)
{
    auto environment = std::make_shared<Environment>(closure);
    for (std::size_t i = 0; i < declaration.params.size(); ++i) {
        environment->define(
            declaration.params.at(i).lexeme,
            arguments.at(i)
        );
    }

    try {
        interpreter.interpretBlock(declaration.body, environment);
    }
    catch (Return returnValue) {
        return returnValue.value;
    }

    return std::monostate{};
}

std::string Function::toString() {
    return "<fn " + declaration.name.lexeme + ">";
}

}