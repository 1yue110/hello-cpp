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

Lexer::Lexer(const char* src, int len) : src_(src), len_(len), i_(0) {}

token::Token Lexer::next() {
    (void)src_;
    (void)len_;
    throw ParseError("TODO(成员B): Lexer::next() 尚未实现", i_);
}

int Lexer::tokenize(token::Token* out, int max) {
    int n = 0;
    for (;;) {
        token::Token t = next();
        const bool end = (t.type == token::tokentype::END);
        if (!out || max <= 0 || n >= max) {
            throw ParseError("表达式过长，token 缓冲区不足", i_);
        }
        out[n++] = t;
        if (end) break;
    }
    return n;
}

} // namespace calc

namespace token {

int tokenize(const char* buf, int len, Token* out, int max) {
    calc::Lexer lx(buf, len);
    return lx.tokenize(out, max);
}

} // namespace token
