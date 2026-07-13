#pragma once

#include <variant>
#include <string>

namespace lox {

using Object = std::variant<
    std::monostate,
    double,
    std::string,
    bool
>;

}