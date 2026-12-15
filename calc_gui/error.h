#pragma once
// 错误类型 —— 成员 A 负责。无 STL、无系统头文件。
// 原 calc 继承 std::runtime_error；GUI 版自管消息缓冲区，避免引入 <stdexcept>/<string>。

namespace Errors {

class Error {
public:
    Error(const char* msg, int pos) : pos_(pos) {
        int i = 0;
        if (msg) {
            while (msg[i] != '\0' && i < kMaxMsg - 1) {
                msg_[i] = msg[i];
                ++i;
            }
        }
        msg_[i] = '\0';
    }

    virtual ~Error() {}

    int pos() const noexcept { return pos_; }

    virtual const char* kind() const noexcept { return "错误"; }

    const char* what() const noexcept { return msg_; }

private:
    enum { kMaxMsg = 160 };
    char msg_[kMaxMsg];
    int pos_;
};

class ParseError : public Error {
public:
    ParseError(const char* msg, int pos) : Error(msg, pos) {}

    const char* kind() const noexcept override { return "语法错误"; }
};

class EvalError : public Error {
public:
    EvalError(const char* msg, int pos) : Error(msg, pos) {}

    const char* kind() const noexcept override { return "求值错误"; }
};

} // namespace Errors
