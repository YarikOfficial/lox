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

    ExprPtr expression = parser.parse();

    // Stop if there was a syntax error
    if (reporter.hadError) return;

    interpreter.interpret(*expression);
}

void Lox::runFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Could not open file");

    std::stringstream buffer;
    buffer << file.rdbuf();

    run(buffer.str());

    if (reporter.hadError) return;
    if (reporter.hadRuntimeError) return;
}

void Lox::runPrompt() {
    std::string input;

    while(std::print("> "), std::getline(std::cin, input)) {
        run(input);
        reporter.hadError = false;
    }
}

}