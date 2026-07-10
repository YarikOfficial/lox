#pragma once

#include "ErrorReporter.hpp"

#include <string>

namespace kalt {

class Kalt {
private:
    ErrorReporter reporter;
public:
    void run(const std::string& source);
    bool runFile(const std::string& path);
    void runPrompt();
};

}