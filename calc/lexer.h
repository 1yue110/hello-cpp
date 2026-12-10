#pragma once
// 词法分析 —— 成员 B 负责实现（lexer.cpp）。

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "token.h"

namespace calc {

class Lexer {
public:
    explicit Lexer(std::string_view src);

    // 返回下一个 token；到末尾时返回 type == END 的 token（可重复调用）。
    // 遇到非法字符 / 数字格式错误时抛 ParseError，必须带上正确的位置。
    Token next();

    // 一次取完所有 token（含结尾的 END）。已实现，B 不用改。
    std::vector<Token> tokenize();

    bool atEnd() const { return i_ >= src_.size(); }
    std::size_t position() const { return i_; }

private:
    std::string_view src_;
    std::size_t      i_ = 0;
};

} // namespace calc
