// 三种输入源实现 —— 成员 B 负责。
//
// TODO(成员B): 实现 fromFile() 与 randomExpr()。
//
// 验收要求（只是要求，不规定做法）：
//   - 文件不存在要给出能看懂的报错；空行跳过；每行读入后过一遍 stripUtf8Bom()
//   - randomExpr 生成的串 100% 合法（能被词法、建树完整接受），且不能出现除以 0
//   - 同样的 maxDepth 不能死循环

#include "input.h"

#include <fstream>
#include <iostream>

#include "error.h"

namespace calc {

using Errors::ParseError;

namespace input {

std::string stripUtf8Bom(std::string s) {
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        s.erase(0, 3);
    }
    return s;
}

std::string fromConsole() {
    std::string line;
    std::getline(std::cin, line);
    return stripUtf8Bom(line);
}

std::vector<std::string> fromFile(const std::string& path) {
    (void)path;
    throw ParseError("TODO(成员B): input::fromFile() 尚未实现", -1);
}

std::string randomExpr(int maxDepth, int maxVal) {
    (void)maxDepth;
    (void)maxVal;
    throw ParseError("TODO(成员B): input::randomExpr() 尚未实现", -1);
}

} // namespace input
} // namespace calc
