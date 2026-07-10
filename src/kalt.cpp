#include <kalt.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <print>

class Kalt {
private:
    int a;

public:
    Kalt(std::vector<std::string> args) {
        if (args.size() > 1) {
            std::println("Usage: jlox [script]");
            exit(EXIT_SUCCESS);
        }
        else if (args.size() == 1) {
            runFile(args[0]);
        }
        else {
            runPrompt();
        }
    }
};

int main() {
    Kalt k = Kalt(std::vector<std::string>{"Hello", "World"});
}