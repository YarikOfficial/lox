#include "Kalt.hpp"
#include "Scanner.hpp"
#include "Token.hpp"
#include "Parser.hpp"
#include "AstPrinter.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <print>
#include <list>

namespace kalt {

void Kalt::run(const std::string& source) {
    Scanner scanner(source, reporter);
    std::vector<Token> tokens = scanner.scanTokens();

    Parser parser(tokens, reporter);

    ExprPtr expression = parser.parse();

    // Stop if there was a syntax error
    if (reporter.hadError) return;

    std::println("{}", visitExpr(*expression.get()));
}

bool Kalt::runFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Could not open file");

    std::stringstream buffer;
    buffer << file.rdbuf();

    run(buffer.str());

    return !reporter.hadError;
}

void Kalt::runPrompt() {
    std::string input;

    while(std::print("> "), std::getline(std::cin, input)) {
        run(input);
        reporter.hadError = false;
    }
}

}