#pragma once

#include "Token.hpp"

#include <string>

namespace kalt {

class ErrorReporter {
private:
    void report(int line, const std::string& where, const std::string& message);

public:
    bool hadError{false};
    void error(int line, const std::string& message);
    void error(const Token& token, const std::string& message);
};

}
