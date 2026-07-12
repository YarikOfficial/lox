from pathlib import Path
from io import TextIOWrapper

AST_START = """\
#pragma once

#include "Token.hpp"
#include "Object.hpp"

#include <variant>
#include <memory>

namespace kalt {{

struct {baseName};
"""

AST_EXPR_TEXT = """
struct {baseName}{exprHead} {{
{exprVars}
}};
"""

AST_END = """
struct {baseName}
{{
    std::variant<{exprHeads}> value;
}};

}}
"""

class AstGenerator:
    def defineAst(self, dir: Path, baseName: str, exprs: dict):
        path = dir / (baseName + ".hpp")
        
        with open(path, "w", encoding="UTF-8") as file:
            # Base class
            file.write(AST_START.format(baseName=baseName))

            # AST classes
            for exprHead in exprs.keys():
                exprSymbols = exprs[exprHead]
                self.defineType(file, baseName, exprHead, exprSymbols)

            exprHeads = str()
            for exprHead in exprs.keys():
                exprHeads += f"{baseName}{exprHead}, "
            exprHeads = exprHeads[:-2]
            file.write(AST_END.format(baseName=baseName, exprHeads=exprHeads))

    def defineType(self, 
                   file: TextIOWrapper, 
                   baseName: str,
                   exprHead: str, 
                   exprSymbols: list):

        exprVars = str()
        for exprSymbol in exprSymbols:
            exprVars += f"    {exprSymbol};\n"
        exprVars = exprVars[:-1]

        file.write(AST_EXPR_TEXT.format(exprHead=exprHead,
                                        baseName=baseName, 
                                        exprVars=exprVars))


if __name__ == "__main__":
    # Entrance
    import sys
    argv = sys.argv[1:]
    if (len(argv) != 1):
        print("Usage: generate_ast <output directory>")
        exit(64)

    # Vars
    exprs = {
        "Binary":   ["std::unique_ptr<Expr> left", "Token oper", "std::unique_ptr<Expr> right"],
        "Grouping": ["std::unique_ptr<Expr> expression"],
        "Literal":  ["Object value"],
        "Unary":    ["Token oper", "std::unique_ptr<Expr> right"]
    }
    dirOutput = Path(argv[0])
    baseName = "Expr"

    # Gen
    gen = AstGenerator()
    gen.defineAst(dirOutput, baseName, exprs)