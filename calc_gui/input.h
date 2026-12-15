#pragma once
// 输入源 —— 成员 B 负责。
// GUI 版：手工输入由界面输入框负责；文件/随机把结果写进调用方缓冲区。

namespace calc {
namespace input {

// 去掉 UTF-8 BOM（已实现，不用改），返回去掉后的起始指针并更新 len。
const char* stripUtf8Bom(const char* src, int* len);

// 从文件读取第 lineNo 个非空行（0 基）到 out；成功返回写入长度。
// 文件打不开 / 行不存在抛 Errors::ParseError。
int fromFile(const char* path, int lineNo, char* out, int cap);

// 随机生成一个【语法合法】的表达式写入 out；成功返回写入长度。
// maxDepth 控嵌套，maxVal 控数值范围；生成结果必须能被建树完整接受。
int randomExpr(int maxDepth, int maxVal, char* out, int cap);

} // namespace input
} // namespace calc
