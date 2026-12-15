#pragma once
// 词法分析 —— 成员 B 负责实现（lexer.cpp）。
// GUI 版无 STL：输入为 (buf, len)，输出写进调用方数组。

#include "token.h"

namespace calc {

class Lexer {
public:
    Lexer(const char* src, int len);

    // 返回下一个 token；到末尾时返回 type == END 的 token（可重复调用）。
    // 遇到非法字符 / 数字格式错误时抛 Errors::ParseError，必须带上正确的位置。
    token::Token next();

    // 一次取完所有 token（含结尾的 END），写入 out[0..max-1]，返回写入数量。
    int tokenize(token::Token* out, int max);

    bool atEnd() const { return i_ >= len_; }
    int position() const { return i_; }

private:
    const char* src_;
    int len_;
    int i_ = 0;
};

} // namespace calc
