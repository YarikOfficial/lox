#include "ErrorReporter.hpp"

#include <print>
#include <iostream>

namespace lox {

void ErrorReporter::report(int line, const std::string& where, const std::string& message) {
    std::println(std::cerr, "[line {}] Error{}: {}", line, where, message);
    hadError = true;
}

void ErrorReporter::error(int line, const std::string& message) {
    report(line, "", message);
}

void ErrorReporter::error(const Token& token, const std::string& message) {
    if (token.type == TokenType::END_OF_FILE) {
        report(token.line, " at end", message);
    } else {
        report(token.line, " at '" + token.lexeme + "'", message);
    }
}

void ErrorReporter::runtimeError(RuntimeError error) {
    std::cerr << "[line " 
              << error.token.line
              << "] "
              << error.what()
              << std::endl;
    hadRuntimeError = true;
}

}