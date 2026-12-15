// 总装 / 图形界面 —— 成员 A 负责。
//
// 最小 Win32 GUI：输入框 + 计算/清空 + 随机/文件读取 + 结果/树形显示区。
// 核心不依赖界面；按钮回调把界面文本转成 UTF-8 缓冲区后调用核心。
//
// TODO(成员A): 完善界面（例如树形画图、错误位置高亮），
//   但注意保持：三种输入入口、统一错误出口、不崩溃。

#include "console.h"
#include "error.h"
#include "expr_tree.h"
#include "format.h"
#include "input.h"
#include "lexer.h"
#include "number.h"
#include "token.h"

enum {
    ID_INPUT = 101,
    ID_FILEPATH = 102,
    ID_READ = 103,
    ID_RANDOM = 104,
    ID_CALC = 105,
    ID_CLEAR = 106,
    ID_OUTPUT = 107
};

HWND g_input = nullptr;
HWND g_path = nullptr;
HWND g_output = nullptr;

static HWND createControl(const wchar_t* cls, const wchar_t* text,
                          DWORD style, int x, int y, int w, int h,
                          HWND parent, int id) {
    return CreateWindowExW(0, cls, text, style | WS_CHILD | WS_VISIBLE,
                           x, y, w, h, parent,
                           reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)),
                           GetModuleHandleW(nullptr), nullptr);
}

static int getWindowTextUtf8(HWND hwnd, char* out, int cap) {
    if (!out || cap <= 0) return 0;
    out[0] = '\0';
    if (!hwnd) return 0;
    wchar_t wbuf[512];
    wbuf[0] = L'\0';
    GetWindowTextW(hwnd, wbuf, 512);
    calc::wideToUtf8(wbuf, out, cap);
    int len = 0;
    while (out[len] != '\0') ++len;
    return len;
}

static void setUtf8Text(HWND hwnd, const char* text) {
    if (!hwnd) return;
    wchar_t wbuf[1024];
    calc::utf8ToWide(text, wbuf, 1024);
    SetWindowTextW(hwnd, wbuf);
}

static void showError(const char* src, int srcLen, const Errors::Error& e) {
    char msg[512];
    calc::format::reportError(src, srcLen, e, msg, 512);
    setUtf8Text(g_output, msg);
}

static void doCalculate() {
    char input[256];
    const int len = getWindowTextUtf8(g_input, input, 256);
    try {
        token::Token toks[128];
        token::tokenize(input, len, toks, 128);
        MyTree::ExprTree tree = MyTree::ExprTree::BuildTree(toks);
        Num::Number value = tree.Calcu();

        char out[1024];
        int n = calc::format::resultLine(value, out, 1024);
        if (n < 1023) {
            out[n++] = '\n';
            out[n] = '\0';
        }
        if (n < 1022) {
            const int m = tree.toIndented(out + n, 1024 - n);
            if (m > 0) n += m;
            out[n] = '\0';
        }
        setUtf8Text(g_output, out);
    } catch (const Errors::Error& e) {
        showError(input, len, e);
    } catch (...) {
        setUtf8Text(g_output, "未知错误");
    }
}

static void doRandom() {
    char expr[256];
    try {
        calc::input::randomExpr(3, 10, expr, 256);
        setUtf8Text(g_input, expr);
    } catch (const Errors::Error& e) {
        showError("", 0, e);
    } catch (...) {
        setUtf8Text(g_output, "未知错误");
    }
}

static void doReadFile() {
    char path[256];
    getWindowTextUtf8(g_path, path, 256);
    char expr[256];
    try {
        calc::input::fromFile(path, 0, expr, 256);
        setUtf8Text(g_input, expr);
    } catch (const Errors::Error& e) {
        showError(path, 0, e);
    } catch (...) {
        setUtf8Text(g_output, "未知错误");
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_CALC:
            doCalculate();
            return 0;
        case ID_CLEAR:
            SetWindowTextW(g_input, L"");
            SetWindowTextW(g_output, L"");
            return 0;
        case ID_RANDOM:
            doRandom();
            return 0;
        case ID_READ:
            doReadFile();
            return 0;
        default:
            break;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"CalcGuiWindow";
    if (!RegisterClassExW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"复数计算器（A题）",
                                WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT, 720, 540,
                                nullptr, nullptr, hInstance, nullptr);
    if (!hwnd) return 1;

    g_input = createControl(L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL,
                            10, 10, 680, 30, hwnd, ID_INPUT);
    g_path = createControl(L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL,
                           10, 50, 470, 30, hwnd, ID_FILEPATH);
    createControl(L"BUTTON", L"读取文件", BS_PUSHBUTTON,
                  490, 50, 90, 30, hwnd, ID_READ);
    createControl(L"BUTTON", L"随机", BS_PUSHBUTTON,
                  590, 50, 100, 30, hwnd, ID_RANDOM);
    createControl(L"BUTTON", L"计算", BS_DEFPUSHBUTTON,
                  10, 90, 110, 34, hwnd, ID_CALC);
    createControl(L"BUTTON", L"清空", BS_PUSHBUTTON,
                  130, 90, 90, 34, hwnd, ID_CLEAR);
    g_output = createControl(L"EDIT", L"",
                             WS_BORDER | ES_MULTILINE | ES_READONLY |
                             WS_VSCROLL | ES_AUTOVSCROLL,
                             10, 134, 680, 350, hwnd, ID_OUTPUT);

    HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    SendMessageW(g_input, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    SendMessageW(g_path, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    SendMessageW(g_output, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
