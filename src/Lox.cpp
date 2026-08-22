#include "Lox.hpp"
#include "Token.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <print>
#include <list>

namespace lox {

void Lox::run(const std::string& source) {
    Scanner scanner(source, reporter);
    std::vector<Token> tokens = scanner.scanTokens();

    Parser parser(tokens, reporter);

    std::vector<StmtPtr> statements = parser.parse();

    // Stop if there was a syntax error
    if (reporter.hadError) return;

    // ast takes ownership to preserve data between REPL commands
    for (StmtPtr& statement : statements) {
        interpreter.interpret(statements);
        ast.push_back(std::move(statement));
    }
}

void Lox::runFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Could not open file");

    std::stringstream buffer;
    buffer << file.rdbuf();

    run(buffer.str());
}

void Lox::runPrompt() {
    std::string input;

    while(std::print("> "), std::getline(std::cin, input)) {
        run(input);
        reporter.hadError = false;
    }
}

}