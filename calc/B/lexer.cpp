// 词法分析 —— 成员 B 负责。
//
// TODO(成员B): 实现 Lexer::next()。
//
// 验收要求（只是要求，不规定做法）：
//   - 能切出 NUM / OP / LPAREN / RPAREN / END
//   - 非法字符、数字格式错误都要抛 ParseError，且位置准确
//   - "(3+4i)*(2-i)" 里 "4i" 必须是【一个】NUM

#include "lexer.h"

#include "error.h"

namespace calc {

using Errors::ParseError;

Lexer::Lexer(std::string_view src) : src_(src), i_(0) {}

Token Lexer::next() {
    throw ParseError("TODO(成员B): Lexer::next() 尚未实现", static_cast<int>(i_));
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> out;
    for (;;) {
        Token t = next();
        const bool end = (t.type == TokType::END);
        out.push_back(std::move(t));
        if (end) break;
    }
    return out;
}

} // namespace calc
