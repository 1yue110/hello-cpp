#pragma once
// 三种输入源 —— 成员 B 负责。
// 题目要求：可以随机、文件及人工输入数据。

#include <string>
#include <vector>

namespace calc {
namespace input {

// 去掉 UTF-8 BOM（已实现，不用改）。
// 记事本保存的文件、以及管道喂进来的输入都可能带 BOM，
// 不剥掉的话第一个字符会被判成"非法字符"。
std::string stripUtf8Bom(std::string s);

// 从控制台读一行（已实现）
std::string fromConsole();

// 从文件逐行读取表达式；文件打不开抛 ParseError
std::vector<std::string> fromFile(const std::string& path);

// 随机生成一个【语法合法】的表达式：maxDepth 控嵌套，maxVal 控数值范围。
// 它同时是随机对拍的数据源，所以生成的串必须能被建树完整接受。
std::string randomExpr(int maxDepth, int maxVal);

} // namespace input
} // namespace calc
