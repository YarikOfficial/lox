#pragma once

#include "Expr.hpp"

#include <string>
#include <vector>
#include <ostream>
#include <variant>

namespace kalt {

inline std::string visitExpr(const Expr& expr);

inline std::string paranthesize(
        const std::string& name, 
        const std::vector<Expr*>& exprs) {
    std::string s = "(" + name;
    for (Expr* expr : exprs) {
        s.append(" ");
        s.append(visitExpr(*expr));
    }
    s.append(")");

    return s;
}

inline std::string visitBinaryExpr(const ExprBinary& expr) {
    return paranthesize(expr.oper.lexeme, std::vector<Expr*>{expr.left.get(), expr.right.get()});
}

inline std::string visitGroupingExpr(const ExprGrouping& expr) {
    return paranthesize("group", std::vector<Expr*>{expr.expression.get()});
}

inline std::string visitLiteralExpr(const ExprLiteral& expr) {
    if (std::holds_alternative<std::monostate>(expr.value))
        return "nil";

    if (auto p = std::get_if<double>(&expr.value))
        return std::to_string(*p);

    if (auto p = std::get_if<std::string>(&expr.value))
        return *p;

    if (auto p = std::get_if<bool>(&expr.value))
        return *p ? "true" : "false";

    return "?";
}

inline std::string visitUnaryExpr(const ExprUnary& expr) {
    return paranthesize(expr.oper.lexeme, std::vector<Expr*>{expr.right.get()});
}

inline std::string visitExprNode(const ExprBinary& expr) {
    return visitBinaryExpr(expr);
}

inline std::string visitExprNode(const ExprGrouping& expr) {
    return visitGroupingExpr(expr);
}

inline std::string visitExprNode(const ExprLiteral& expr) {
    return visitLiteralExpr(expr);
}

inline std::string visitExprNode(const ExprUnary& expr) {
    return visitUnaryExpr(expr);
}

inline std::string visitExpr(const Expr& expr) {
    switch (expr.type) {
        case ExprType::BINARY:
            return visitBinaryExpr(static_cast<const ExprBinary&>(expr));
        case ExprType::GROUPING:
            return visitGroupingExpr(static_cast<const ExprGrouping&>(expr));
        case ExprType::LITERAL:
            return visitLiteralExpr(static_cast<const ExprLiteral&>(expr));
        case ExprType::UNARY:
            return visitUnaryExpr(static_cast<const ExprUnary&>(expr));
    };
    return "";
}

}
