#pragma once

#include "ErrorReporter.hpp"
#include "Scanner.hpp"
#include "Parser.hpp"
#include "Interpreter.hpp"

#include <string>

namespace lox {

class Lox {
private:
    ErrorReporter reporter;
    Interpreter interpreter;

    std::vector<StmtPtr> ast;

public:
    Lox() : reporter(), interpreter(reporter) {}
    void run(const std::string& source);
    void runFile(const std::string& path);
    void runPrompt();

    bool hadError() const { return reporter.hadError; }
    bool hadRuntimeError() const { return reporter.hadRuntimeError; }
};

}