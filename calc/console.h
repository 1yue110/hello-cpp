#pragma once
// 控制台 UTF-8 设置。Windows 终端默认是 GBK，不设置会把中文打成乱码。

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

inline void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出 UTF-8
    SetConsoleCP(CP_UTF8);         // 输入 UTF-8
#endif
}

} // namespace calc
