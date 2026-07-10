#include "Kalt.hpp"

#include <string>
#include <vector>
#include <print>

int main(int argc, char **argv) {
    std::vector<std::string> args(argv + 1, argv + argc);

    kalt::Kalt kalt;
    try {
        if (args.size() > 1) {
            std::println(stderr, "Usage: jlox [script]");
            exit(64);
        }
        else if (args.size() == 1) {
            if (!kalt.runFile(args[0])) exit(64);
        }
        else {
            kalt.runPrompt();
        }
    }
    catch(const std::runtime_error& e) {
        std::println("Error: {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}