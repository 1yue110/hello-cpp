// 用户可见文案实现 —— 成员 C 负责。
//
// TODO(成员C): reportError 的版式由你设计。
//   当前是占位实现，只保证"不会崩"，没有对齐、没有 ^ 指示。

#include "format.h"

namespace calc {
namespace format {

namespace {

void appendStr(char* out, int cap, int& n, const char* s) {
    if (!s) return;
    while (*s != '\0' && n < cap - 1) {
        out[n++] = *s++;
    }
}

void appendInt(char* out, int cap, int& n, int value) {
    char buf[16];
    int k = 0;
    unsigned int u;
    if (value < 0) {
        appendStr(out, cap, n, "-");
        u = static_cast<unsigned int>(-(value + 1)) + 1u;
    } else {
        u = static_cast<unsigned int>(value);
    }
    do {
        buf[k++] = static_cast<char>('0' + static_cast<int>(u % 10u));
        u /= 10u;
    } while (u != 0u && k < 16);
    while (k > 0) {
        const char c = buf[--k];
        if (n < cap - 1) out[n++] = c;
    }
}

} // namespace

int reportError(const char* src, int srcLen,
                const Errors::Error& e, char* out, int cap) {
    (void)src;
    (void)srcLen;
    if (!out || cap <= 0) return 0;
    int n = 0;
    appendStr(out, cap, n, "[");
    appendStr(out, cap, n, e.kind());
    appendStr(out, cap, n, "] ");
    appendStr(out, cap, n, e.what());
    appendStr(out, cap, n, "（位置 ");
    appendInt(out, cap, n, e.pos());
    appendStr(out, cap, n, "）");
    out[n] = '\0';
    return n;
}

int resultLine(const Num::Number& v, char* out, int cap) {
    if (!out || cap <= 2) {
        if (out && cap > 0) out[0] = '\0';
        return 0;
    }
    out[0] = '=';
    out[1] = ' ';
    int n = v.toString(out + 2, cap - 2);
    if (n < 0) n = 0;
    int total = 2 + n;
    if (total > cap - 1) total = cap - 1;
    out[total] = '\0';
    return total;
}

} // namespace format
} // namespace calc
