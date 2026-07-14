#pragma once

#include "Token.hpp"

#include <string>
#include <stdexcept>

namespace lox {

// Error Handling
class RuntimeError : public std::runtime_error {
public:
    Token token;

    RuntimeError(Token token, std::string message)
                : std::runtime_error(message), token(token) { }
};

class ErrorReporter {
private:
    void report(int line, const std::string& where, const std::string& message);

public:
    bool hadError{false};
    bool hadRuntimeError{false};
    void error(int line, const std::string& message);
    void error(const Token& token, const std::string& message);
    void runtimeError(RuntimeError error);
};

}
