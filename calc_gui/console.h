#pragma once
// 计算器界面辅助（Win32）：UTF-8 与 UTF-16 互转。
// 原 calc 的 console.h 负责控制台代码页；GUI 版不再用控制台，改为界面字符串转换。

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace calc {

// UTF-8 -> UTF-16，写入 out，保证 '\0' 结尾。
inline void utf8ToWide(const char* src, wchar_t* out, int cap) {
    if (!out || cap <= 0) return;
    out[0] = L'\0';
    if (!src) return;
#ifdef _WIN32
    MultiByteToWideChar(CP_UTF8, 0, src, -1, out, cap);
#else
    int i = 0;
    while (src[i] && i + 1 < cap) { out[i] = static_cast<wchar_t>(src[i]); ++i; }
    out[i] = L'\0';
#endif
}

// UTF-16 -> UTF-8，写入 out，保证 '\0' 结尾。
inline void wideToUtf8(const wchar_t* src, char* out, int cap) {
    if (!out || cap <= 0) return;
    out[0] = '\0';
    if (!src) return;
#ifdef _WIN32
    WideCharToMultiByte(CP_UTF8, 0, src, -1, out, cap, nullptr, nullptr);
#else
    int i = 0;
    while (src[i] && i + 1 < cap) { out[i] = static_cast<char>(src[i]); ++i; }
    out[i] = '\0';
#endif
}

} // namespace calc
