#pragma once
// 用户可见文案 —— 成员 C 负责。GUI 版写入调用方缓冲区。

#include "error.h"
#include "number.h"

namespace calc {
namespace format {

// 把错误渲染成能看懂的提示，写入 out，返回写入长度（不含 '\0'）。
// src/srcLen 是出错原文（可为 nullptr/0）。
int reportError(const char* src, int srcLen,
                const Errors::Error& e, char* out, int cap);

// 计算结果的统一输出，写入 out，返回写入长度（不含 '\0'）。
int resultLine(const Num::Number& v, char* out, int cap);

} // namespace format
} // namespace calc
