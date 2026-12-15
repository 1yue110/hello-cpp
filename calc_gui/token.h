#pragma once
// Token —— 成员 B 负责。
//
// 【约定，改之前先商量】
//   1. 词法只负责切分，不做数值转换。数值原子统一产出 NUM，原文由
//      text + textlen 描述，由 Number::parse(text, textlen) 解释。
//      这样 "4i" 是【一个】token。
//      - text 不保证以 '\0' 结尾，【必须】配合 textlen 使用。
//      - text 指向输入源串的切片，Token 不拥有其内存；源串的生命
//        周期必须覆盖整个解析过程，期间不得释放或修改。
//      - text / textlen 仅对 type == NUM 有效，其余类型为 nullptr / 0。
//   2. pos 是 0 基字符下标。全程序的错误定位都依赖于它准确。

namespace token {

enum class tokentype {
    NUM,      // 数值原子
    OP,       // 运算符
    LPAREN,   // (
    RPAREN,   // )
    END       // 输入结束，token 序列以它收尾
};

// 支持的运算符集合：+ - * / ^ %
inline bool isOpChar(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' ||
           c == '^' || c == '%';
}

struct Token {
    tokentype   type = tokentype::END;
    int         pos  = 0;            // 起始下标
    const char* text = nullptr;      // 原文
    int         textlen = 0;         // 原文长度
    char        op   = '\0';         // type == OP 时有效
};

// 对长度为 len 的 buf 切分，产生的 token 写进 out 数组，最多 max 个，
// 返回实际写入的 token 数量（含结尾 END）。
int tokenize(const char* buf, int len, Token* out, int max);

} // namespace token
