#pragma once
// 用户可见文案 —— 成员 C 负责。
// 全程序对用户的输出都从这里走，措辞和版式由 C 统一决定。

#include <string>

#include "error.h"
#include "number.h"

namespace calc {
namespace format {

// 把异常渲染成能看懂的提示（至少要有：错误类别、位置、出错的原文）
std::string reportError(const std::string& src, const Errors::Error& e);

// 计算结果的统一输出
std::string resultLine(const Number& v);

} // namespace format
} // namespace calc
