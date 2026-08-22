#pragma once

#include <memory>
#include <variant>
#include <string>

namespace lox {

class Callable;

using Object = std::variant<
    std::monostate,
    double,
    std::string,
    bool,
    std::shared_ptr<Callable>
>;

}