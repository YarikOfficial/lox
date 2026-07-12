from pathlib import Path
from io import TextIOWrapper

BASE_CLASS_TEXT = """\
#pragma once

#include "Token.hpp"
#include "Object.hpp"

namespace kalt {{

class {baseName}
{{
 
}};
"""

AST_CLASS_TEXT = """
class {className} : public {baseName} 
{{
public:
    {className}({constructorParameters}) : 
{constructorText} 
    {{ }}

{variables}
}};
"""

class AstGenerator:
    def defineAst(self, dir: Path, baseName: str, exprs: dict):
        path = dir / (baseName + ".hpp")
        
        with open(path, "w", encoding="UTF-8") as file:
            # Base class
            file.write(BASE_CLASS_TEXT.format(baseName=baseName))

            # AST classes
            for className in exprs.keys():
                fields = exprs[className]
                self.defineType(file, baseName, className, fields)
            file.write("\n}\n")

    def defineType(self, file: TextIOWrapper, baseName: str, className: str, fields: list):
        cPars = str()
        cText = str()
        vars = str()

        for field in fields:
            vars += "    " + field + ";\n"
            cPars += field + ', '
            
            name = field.split()[-1]
            cText += f"        {name}({name}),\n"
        cPars = cPars[:-2]
        cText = cText[:-2]
        vars = vars[:-1]

        file.write( AST_CLASS_TEXT.format(
                baseName=baseName, 
                className=className,
                constructorParameters=cPars,
                constructorText=cText,
                variables=vars
            ))


if __name__ == "__main__":
    # Entrance
    import sys
    argv = sys.argv[1:]
    if (len(argv) != 1):
        print("Usage: generate_ast <output directory>")
        exit(64)

    # Vars
    exprs = {
        "Binary":   ["Expr left", "Token oper", "Expr right"],
        "Grouping": ["Expr expression"],
        "Literal":  ["Object value"],
        "Unary":    ["Token oper", "Expr right"]
    }
    dirOutput = Path(argv[0])
    baseName = "Expr"

    # Gen
    gen = AstGenerator()
    gen.defineAst(dirOutput, baseName, exprs)