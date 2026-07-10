#include "ErrorReporter.hpp"

#include <print>
#include <iostream>

namespace kalt {

void ErrorReporter::report(int line, const std::string& where, const std::string& message) {
    std::println(std::cerr, "[line {}] Error{}: {}", line, where, message);
    hadError = true;
}

void ErrorReporter::error(int line, const std::string& message) {
    report(line, "", message);
}

}