// 总装 / 主程序 —— 成员 A 负责。
//
// 控制台版入口：三种输入（手动 / 文件 / 随机）+ 统一错误出口 + 结果/树形显示。
// 核心不依赖界面；所有错误在 evaluate() 中统一 catch 后交给 reportError()。
// 本文件不引入 STL：

#include "console.h"
#include "error.h"
#include "expr_tree.h"
#include "format.h"
#include "input.h"
#include "lexer.h"
#include "number.h"
#include "token.h"

#include <cstdio>

static int parseLineNo(const char* s) {
    int v = 0;
    bool any = false;
    while (*s == ' ' || *s == '\t') ++s;
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        any = true;
        ++s;
    }
    return any ? v : 0;
}

static void printPostOrder(const MyTree::ExprTree& tree) {
    const MyTree::ExprTree::Node* nodes[256];
    const int count = tree.postOrder(nodes, 256);
    const int shown = count < 256 ? count : 256;
    std::printf("后序序列: ");
    for (int i = 0; i < shown; ++i) {
        char buf[64];
        if (nodes[i]->leaf) {
            nodes[i]->value.toString(buf, static_cast<int>(sizeof(buf)));
        } else {
            buf[0] = nodes[i]->op;
            buf[1] = '\0';
        }
        std::printf("%s%s", i > 0 ? " " : "", buf);
    }
    std::printf("\n");
}

static void evaluate(const char* expr, int len) {
    try {
        token::Token toks[256];
        token::tokenize(expr, len, toks, 256);
        MyTree::ExprTree tree = MyTree::ExprTree::BuildTree(toks);
        Num::Number value = tree.Calcu();

        char out[4096];
        int n = calc::format::resultLine(value, out,
                                        static_cast<int>(sizeof(out)));
        if (n > 0) std::printf("%s\n", out);

        printPostOrder(tree);

        n = tree.toIndented(out, static_cast<int>(sizeof(out)));
        if (n > 0) {
            std::printf("树形（凹入表）:\n%s\n", out);
        }
    } catch (const Errors::Error& e) {
        char msg[512];
        int n = calc::format::reportError(expr, len, e, msg,
                                         static_cast<int>(sizeof(msg)));
        if (n > 0) std::printf("%s\n", msg);
    } catch (...) {
        std::printf("未知错误\n");
    }
}

int main() {
    calc::setupConsole();

    char menu[32];
    for (;;) {
        std::printf("\n=== 复数计算器（A题）===\n"
                    "1. 手动输入\n"
                    "2. 文件输入\n"
                    "3. 随机输入\n"
                    "0. 退出\n"
                    "请选择: ");
        if (calc::input::fromConsole(menu, static_cast<int>(sizeof(menu))) < 0) {
            break;
        }
        const char choice = menu[0];
        if (choice == '0') break;

        char expr[256];
        int len = 0;

        if (choice == '1') {
            std::printf("请输入表达式: ");
            len = calc::input::fromConsole(expr, static_cast<int>(sizeof(expr)));
            if (len < 0) break;
        } else if (choice == '2') {
            char path[256];
            std::printf("请输入文件路径: ");
            if (calc::input::fromConsole(path, static_cast<int>(sizeof(path))) < 0) {
                break;
            }
            std::printf("请输入行号（从 0 开始，直接回车=0）: ");
            char lineBuf[32];
            if (calc::input::fromConsole(lineBuf,
                                         static_cast<int>(sizeof(lineBuf))) < 0) {
                break;
            }
            const int lineNo = parseLineNo(lineBuf);
            try {
                len = calc::input::fromFile(path, lineNo, expr,
                                            static_cast<int>(sizeof(expr)));
            } catch (const Errors::Error& e) {
                char msg[512];
                calc::format::reportError(path, 0, e, msg,
                                          static_cast<int>(sizeof(msg)));
                std::printf("%s\n", msg);
                continue;
            } catch (...) {
                std::printf("未知错误\n");
                continue;
            }
        } else if (choice == '3') {
            try {
                len = calc::input::randomExpr(3, 10, expr,
                                              static_cast<int>(sizeof(expr)));
            } catch (const Errors::Error& e) {
                char msg[512];
                calc::format::reportError("", 0, e, msg,
                                          static_cast<int>(sizeof(msg)));
                std::printf("%s\n", msg);
                continue;
            } catch (...) {
                std::printf("未知错误\n");
                continue;
            }
            std::printf("随机表达式: %s\n", expr);
        } else {
            std::printf("无效选择\n");
            continue;
        }

        evaluate(expr, len);
    }
    return 0;
}
