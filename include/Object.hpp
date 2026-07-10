#pragma once

#include <variant>
#include <string>

namespace kalt {

using Object = std::variant<
    std::monostate,
    double,
    std::string,
    bool
>;

}