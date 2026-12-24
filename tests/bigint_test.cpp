// bigint_test.cpp —— 大数亮点（A1）：BigInt 高精度整数 + ExprTree<BigInt> 演示与对拍。
//
// 三部分：
//   1) 单元对拍：随机小整数，BigInt 的 + - * / % 与 long long 结果逐条比对；
//   2) 大数演示：2^200、100!、大数加减乘除模（golden 值校验）；
//   3) 树集成：同一套 ExprTree<T> 用 BigInt 后端求值，并与 double 后端（Number）对比失真。
//
// 不引入 STL。
//
// 编译（在 hello-cpp 目录下）：
//   g++ -std=c++17 -Wall -Wextra -I. tests/bigint_test.cpp lexer.cpp expr_tree.cpp number.cpp -o tests/bigint_test.exe
// 运行：
//   tests/bigint_test.exe

#include "expr_tree.h"
#include "token.h"
#include "number.h"
#include "error.h"
#include "bigint.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    int g_pass = 0, g_fail = 0;

    void record(bool ok, const char* what){
        if (ok) ++g_pass;
        else { ++g_fail; std::printf("  [失败] %s\n", what); }
    }

    bool eqLL(const Big::BigInt& v, long long want){
        char* s = v.toString();
        char w[32];
        std::snprintf(w, sizeof(w), "%lld", want);
        bool eq = (std::strcmp(s, w) == 0);
        delete[] s;
        return eq;
    }

    // 用 ExprTree<BigInt> 求值表达式，返回结果字符串（调用方 delete[]）
    char* evalBig(const char* expr){
        token::Token toks[256];
        token::tokenize(expr, static_cast<int>(std::strlen(expr)), toks, 256);
        MyTree::ExprTree<Big::BigInt> tree = MyTree::ExprTree<Big::BigInt>::BuildTree(toks);
        Big::BigInt v = tree.Calcu();
        return v.toString();
    }

    // 用 ExprTree<Number>（double 后端）求值
    char* evalNum(const char* expr){
        token::Token toks[256];
        token::tokenize(expr, static_cast<int>(std::strlen(expr)), toks, 256);
        MyTree::ExprTree<> tree = MyTree::ExprTree<>::BuildTree(toks);
        Num::Number v = tree.Calcu();
        return v.toString();
    }

    // ---------- 1. 单元对拍 ----------
    void unitCross(){
        std::printf("[1] BigInt 单元对拍（随机小整数 vs long long）\n");
        std::srand(777);
        const int N = 20000;
        int f = 0;
        for (int i = 0; i < N; ++i) {
            // 组合两个 rand()：Windows 下 RAND_MAX=32767，单个 rand()%200000 只会落在负数段
            long long a = static_cast<long long>(((rand() << 15) ^ rand()) % 200000) - 100000;
            long long b = static_cast<long long>(((rand() << 15) ^ rand()) % 200000) - 100000;
            if (b == 0) b = 7;
            Big::BigInt A = Big::BigInt::fromLong(a);
            Big::BigInt B = Big::BigInt::fromLong(b);
            if (!eqLL(A + B, a + b)) ++f;
            if (!eqLL(A - B, a - b)) ++f;
            if (!eqLL(A * B, a * b)) ++f;
            if (!eqLL(A / B, a / b)) ++f;
            if (!eqLL(A % B, a % b)) ++f;
        }
        std::printf("  随机 %d 组，共 %d 次运算，失败 %d 次\n", N, N * 5, f);
        record(f == 0, "单元对拍");
    }

    // ---------- 2. 大数演示（golden 校验） ----------
    void demo1(const char* expr, const char* expect){
        char* s = evalBig(expr);
        std::printf("  %-46s = %s\n", expr, s);
        record(std::strcmp(s, expect) == 0, expr);
        if (std::strcmp(s, expect) != 0) std::printf("      期望: %s\n", expect);
        delete[] s;
    }

    void bigDemos(){
        std::printf("\n[2] 大数演示（ExprTree<BigInt>，golden 校验）\n");
        demo1("2^200",
              "1606938044258990275541962092341162602522202993782792835301376");
        demo1("12345678901234567890+1",
              "12345678901234567891");
        demo1("10000000000000000000-1",
              "9999999999999999999");
        demo1("99999999999999999999*99999999999999999999",
              "9999999999999999999800000000000000000001");
        demo1("100000000000000000000/3",
              "33333333333333333333");
        demo1("100000000000000000000%3",
              "1");

        // 100!：直接循环乘（表达式无法写阶乘）
        {
            Big::BigInt f = Big::BigInt::fromLong(1);
            for (int i = 2; i <= 100; ++i) f = f * Big::BigInt::fromLong(i);
            char* s = f.toString();
            std::printf("  100!                                     = %s\n", s);
            record(std::strcmp(s,
                "93326215443944152681699238856266700490715968264381621468592963895217"
                "599993229915608941463976156518286253697920827223758251185210916864"
                "000000000000000000000000") == 0, "100!");
            delete[] s;
        }

        // 除零行为与 Number 后端一致（抛 EvalError）
        {
            bool threw = false;
            try {
                char* s = evalBig("5/0");
                delete[] s;
            } catch (const Errors::Error&) { threw = true; }
            record(threw, "大数除零抛错");
        }
    }

    // ---------- 3. 树集成：两种后端对比 ----------
    void treeCompare(){
        std::printf("\n[3] 同一套 ExprTree<T>，两种数值后端对比\n");
        const char* exprs[] = {
            "2^200",
            "12345678901234567890+1"
        };
        for (int k = 0; k < 2; ++k) {
            char* sb = evalBig(exprs[k]);
            std::printf("  %-24s BigInt: %s\n", exprs[k], sb);
            delete[] sb;

            try {
                char* sn = evalNum(exprs[k]);
                std::printf("  %-24s double: %s\n", "", sn);
                delete[] sn;
            } catch (const Errors::Error& e) {
                std::printf("  %-24s double: 抛错: %s\n", "", e.what());
            }
        }
        std::printf("  （double 后端超过 2^53 即报整数溢出，BigInt 精确）\n");
    }
} // namespace

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出 UTF-8，避免乱码
    SetConsoleCP(CP_UTF8);
#endif
    std::printf("=== 大数亮点（A1）：BigInt + ExprTree<T> 多后端 ===\n\n");

    unitCross();
    bigDemos();
    treeCompare();

    std::printf("\n== 结果：通过 %d 项，失败 %d 项 ==\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
