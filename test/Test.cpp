#include "Kalt.hpp"
#include "Expr.hpp"
#include "AstPrinter.hpp"
#include <print>
#include <cassert>

using namespace kalt;

void TestPrinter() {
    std::println("TEST PRINTER");
    ExprPtr expression = std::make_unique<ExprBinary>(
        std::make_unique<ExprUnary>(
            Token(TokenType::MINUS, "-", {}, 1),
            std::make_unique<ExprLiteral>(123.0)
        ),
        Token(TokenType::STAR, "*", {}, 1),
        std::make_unique<ExprGrouping>(
            std::make_unique<ExprLiteral>(45.67)
        )
    );
    std::string s = visitExpr(*expression.get());
    assert(s == "(* (- 123.000000) (group 45.670000))");
    std::println("{}", s);
}

int main() {
    TestPrinter();
}