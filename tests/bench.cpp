// bench.cpp —— 性能基准部分：建树 / 后序求值计时。
//
// 生成不同长度的链式表达式，测 建树时间、后序求值时间，并统计节点数与深度，
// 用于报告里的"时间 / 空间性能评价"。
//
// 不引入 STL。
//
// 编译（在 hello-cpp 目录下）：
//   g++ -std=c++17 -Wall -Wextra -I. tests/bench.cpp lexer.cpp expr_tree.cpp number.cpp -o tests/bench.exe
// 运行：
//   tests/bench.exe

#include "expr_tree.h"
#include "token.h"
#include "number.h"
#include "error.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

// ---------- 高精度计时（Windows 用 QPC，其它用 clock） ----------
double nowSec(){
#ifdef _WIN32
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) / static_cast<double>(f.QuadPart);
#else
    return static_cast<double>(std::clock()) / static_cast<double>(CLOCKS_PER_SEC);
#endif
}

void putCh(char* buf, int cap, int& len, char c){ if(len < cap - 1) buf[len++] = c; }

void genNumber(char* buf, int cap, int& len){
    int v = rand() % 100;               // 0..99（纯整数，便于计时）
    char tmp[4]; int t = 0;
    if(v == 0){ tmp[t++] = '0'; }
    else { while(v){ tmp[t++] = static_cast<char>('0' + v % 10); v /= 10; } }
    while(t > 0) putCh(buf, cap, len, tmp[--t]);
}

// 链式表达式（无括号，只有 + - *，保证不抛错），控制长度。
int genChain(char* buf, int cap, int targetLen){
    int len = 0;
    genNumber(buf, cap, len);
    static const char ops[] = "+-*";
    while(len < targetLen && len < cap - 8){
        putCh(buf, cap, len, ops[rand() % 3]);
        genNumber(buf, cap, len);
    }
    return len;
}

// ---------- 树深度 ----------
int depthOf(const MyTree::ExprTree<>::Node* n){
    if(n == nullptr) return 0;
    int dl = depthOf(n->lchild);
    int dr = depthOf(n->rchild);
    return 1 + (dl > dr ? dl : dr);
}

} // namespace

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出用 UTF-8，和源文件编码一致，避免乱码
    SetConsoleCP(CP_UTF8);
#endif
    std::printf("=== 表达式求值 性能基准（建树 + 后序求值）===\n");
    std::printf("%-8s %-8s %-8s %-8s %-12s %-12s\n",
                "长度", "token数", "节点数", "深度", "建树(μs)", "求值(μs)");
    std::srand(7);

    const int sizes[] = {10, 50, 100, 150, 200, 250};
    const int ITER = 20000;

    for(int si = 0; si < 6; ++si){
        char expr[512];
        int len = genChain(expr, static_cast<int>(sizeof(expr)), sizes[si]);
        expr[len] = '\0';

        token::Token toks[512];
        int nt = token::tokenize(expr, len, toks, 512);   // 含 END

        MyTree::ExprTree<> tree = MyTree::ExprTree<>::BuildTree(toks);
        int nodes = tree.nodeCount();
        int depth = depthOf(tree.root());

        double t0 = nowSec();
        for(int it = 0; it < ITER; ++it){ MyTree::ExprTree<> t = MyTree::ExprTree<>::BuildTree(toks); }
        double t1 = nowSec();
        double buildUs = (t1 - t0) / ITER * 1e6;

        t0 = nowSec();
        for(int it = 0; it < ITER; ++it){ tree.Calcu(); }
        t1 = nowSec();
        double evalUs = (t1 - t0) / ITER * 1e6;

        std::printf("%-8d %-8d %-8d %-8d %-12.3f %-12.3f\n",
                    len, nt - 1, nodes, depth, buildUs, evalUs);
    }

    std::printf("\n（注：当前实现 token 上限约 255，更长的表达式会报“表达式过长”。）\n");
    return 0;
}
