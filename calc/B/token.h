#pragma once
// Token —— 成员 B 负责。
//
// 【约定，改之前先商量】
//   1. 词法只负责切分，不做数值转换。数值原子统一产出 NUM，原文放进 text，
//      由 Number::parse(text) 解释。这样 "4i" 是【一个】token。
//   2. pos 是 0 基字符下标。全程序的错误定位都依赖于它准确。

#include <string>

namespace calc {

enum class TokType {
    NUM,      // 数值原子
    OP,       // 运算符
    LPAREN,   // (
    RPAREN,   // )
    END       // 输入结束，token 序列以它收尾
};

// 本程序支持的运算符集合：+ - * / ^ %
inline bool isBinaryOpChar(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '%';
}

struct Token {
    TokType     type = TokType::END;
    int         pos  = 0;    // 起始下标
    std::string text;        // 原文，NUM 时交给 Number::parse
    char        op   = '\0'; // type == OP 时有效
};

} // namespace calc
