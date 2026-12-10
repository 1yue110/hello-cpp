// 用户可见文案实现 —— 成员 C 负责。
//
// TODO(成员C): reportError 的版式由你设计。
//   当前是占位实现，只保证"不会崩"，没有对齐、没有原文、没有 ^ 指示。

#include "format.h"

namespace calc {
namespace format {

std::string reportError(const std::string& src, const Errors::Error& e) {
    (void)src;
    return std::string("[") + e.kind() + "] " + e.what();
}

std::string resultLine(const Number& v) {
    return "= " + v.toString();
}

} // namespace format
} // namespace calc
