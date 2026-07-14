#include "Lox.hpp"

#include <string>
#include <vector>
#include <print>

int main(int argc, char **argv) {
    std::vector<std::string> args(argv + 1, argv + argc);

    lox::Lox lox;
    try {
        if (args.size() > 1) {
            std::println(stderr, "Usage: jlox [script]");
            exit(64);
        }
        else if (args.size() == 1) {
            lox.runFile(args[0]); 

            if (lox.hadError()) return 65;
            if (lox.hadRuntimeError()) return 70;
        }
        else {
            lox.runPrompt();
        }
    }
    catch(const std::runtime_error& e) {
        std::println("Error: {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}