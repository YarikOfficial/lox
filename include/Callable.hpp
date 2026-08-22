#pragma once

#include "Object.hpp"

#include <string>
#include <vector>

namespace lox {

class Interpreter;

class Callable {
public:
    virtual int arity() = 0;

    virtual Object call(
        Interpreter& interpreter, 
        const std::vector<Object>& arguments
    ) = 0;

    virtual std::string toString() = 0;

    virtual ~Callable() = default;
};

}
