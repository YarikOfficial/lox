#pragma once

#include "Object.hpp"

#include <stdexcept>
#include <utility>

namespace lox {

class Return : public std::exception {
public:
    Object value;

    explicit Return(Object value) : value(value) { }

    const char* what() const noexcept override {
        return "return";
    }

};

}