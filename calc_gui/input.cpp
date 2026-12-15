// 输入源实现 —— 成员 B 负责。
//
// TODO(成员B): 实现 fromFile() 与 randomExpr()。
//
// 验收要求（只是要求，不规定做法）：
//   - 文件不存在要给出能看懂的报错；空行跳过
//   - randomExpr 生成的串 100% 合法（能被词法、建树完整接受），且不能出现除以 0
//   - 同样的 maxDepth 不能死循环

#include "input.h"

#include "error.h"
#include <cstdio>

namespace calc {
namespace input {

using Errors::ParseError;

const char* stripUtf8Bom(const char* src, int* len) {
    if (src && len && *len >= 3 &&
        static_cast<unsigned char>(src[0]) == 0xEF &&
        static_cast<unsigned char>(src[1]) == 0xBB &&
        static_cast<unsigned char>(src[2]) == 0xBF) {
        src += 3;
        *len -= 3;
    }
    return src;
}

int fromConsole(char* out, int cap) {
    if (!out || cap <= 0) return 0;
    out[0] = '\0';
    if (!std::fgets(out, cap, stdin)) return -1;
    int n = 0;
    while (out[n] != '\0') ++n;
    if (n > 0 && out[n - 1] != '\n') {
        int ch;
        while ((ch = std::getchar()) != '\n' && ch != EOF) {}
    }
    while (n > 0 && (out[n - 1] == '\n' || out[n - 1] == '\r')) {
        out[--n] = '\0';
    }
    int len = n;
    const char* p = stripUtf8Bom(out, &len);
    if (p != out) {
        for (int i = 0; i < len; ++i) out[i] = p[i];
        out[len] = '\0';
    }
    return len;
}

int fromFile(const char* path, int lineNo, char* out, int cap) {
    (void)path;
    (void)lineNo;
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员B): input::fromFile() 尚未实现", -1);
}

int randomExpr(int maxDepth, int maxVal, char* out, int cap) {
    (void)maxDepth;
    (void)maxVal;
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员B): input::randomExpr() 尚未实现", -1);
}

} // namespace input
} // namespace calc
