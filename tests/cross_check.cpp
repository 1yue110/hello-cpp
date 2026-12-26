// cross_check.cpp 对拍部分：随机表达式对拍（树法 vs 双栈参考）。
//
// 用两个互相独立的实现计算同一个表达式，比对结果：
//   1) 被测：tokenize → BuildTree → Calcu（表达式二叉树 + 后序求值）
//   2) 参考：双栈直接求值（运算符栈 + 操作数栈，不建树）
// 两者共享词法（tokenize）与数值类型（Number），唯一区别是"树 vs 栈"，
// 因此一旦结果不一致，就能定位到建树 / 后序求值的问题。
//
// 不引入 STL。
//
// 编译（在 hello-cpp 目录下）：
//   g++ -std=c++17 -Wall -Wextra -I. tests/cross_check.cpp lexer.cpp expr_tree.cpp number.cpp -o tests/cross_check.exe
// 运行：
//   tests/cross_check.exe

#include "expr_tree.h"
#include "token.h"
#include "number.h"
#include "error.h"

#include <cstdio>
#include <cstdlib>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

// ---------- 参考求值器：双栈直接求值（不建树） ----------

int prec(char op){
    switch(op){
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 2;
        case '^': return 4;
        default: return 0;
    }
}

// 复刻 expr_tree.cpp 里的 Power / Mod（内部函数不对外，这里重写一份，逻辑一致）。
Num::Number refPower(Num::Number base, const Num::Number& exp){
    if(!exp.isInt()) throw Errors::EvalError("乘方指数必须是整数" , 0);
    if(std::fabs(exp.real()) >= 9007199254740992.0) throw Errors::EvalError("乘方指数过大" , 0);
    long long e = static_cast<long long>(exp.real());
    if(e < 0) throw Errors::EvalError("暂不支持负指数" , 0);
    Num::Number r = Num::Number::fromInt(1);
    while(e > 0){ if(e & 1) r = r * base; base = base * base; e >>= 1; }
    if(!std::isfinite(r.real()) || !std::isfinite(r.imag()) ||
       std::fabs(r.real()) >= 9007199254740992.0 ||
       std::fabs(r.imag()) >= 9007199254740992.0)
        throw Errors::EvalError("整数溢出" , 0);
    return r;
}
Num::Number refMod(const Num::Number& a, const Num::Number& b){
    if(!a.isInt() || !b.isInt()) throw Errors::EvalError("取余只支持整数" , 0);
    if(b.isZero()) throw Errors::EvalError("取余除数为零" , 0);
    if(std::fabs(a.real()) >= 9007199254740992.0 || std::fabs(b.real()) >= 9007199254740992.0)
        throw Errors::EvalError("取余数值过大" , 0);
    return Num::Number::fromInt(static_cast<long long>(a.real()) % static_cast<long long>(b.real()));
}
Num::Number refApply(char op, const Num::Number& a, const Num::Number& b){
    switch(op){
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return refPower(a, b);
        case '%': return refMod(a, b);
        default: throw Errors::EvalError("未知运算符" , 0);
    }
}

struct OpEnt { char op; bool unary; };

// 弹出栈顶运算符并作用到操作数栈（static 以便在循环里重复调用）。
struct Apply {
    static void go(Num::Number* num, int& ntop, OpEnt* ops, int& otop){
        if(otop <= 0) throw Errors::ParseError("缺少运算符" , 0);
        OpEnt cur = ops[--otop];
        if(cur.unary){
            if(ntop < 1) throw Errors::ParseError("一元负号缺少操作数" , 0);
            num[ntop - 1] = -num[ntop - 1];
        } else {
            if(ntop < 2) throw Errors::ParseError("二元运算符缺少操作数" , 0);
            Num::Number b = num[--ntop];
            Num::Number a = num[--ntop];
            num[ntop++] = refApply(cur.op, a, b);
        }
    }
};

// 双栈求值：读 token 序列（以 END 收尾），返回结果；错误抛 Errors::Error。
Num::Number refEval(const token::Token* arr){
    const int MAX = 512;
    Num::Number num[MAX]; int ntop = 0;
    OpEnt ops[MAX];       int otop = 0;
    bool now = true;   // true = 期望操作数（用于区分一元负号）

    for(int i = 0; i < MAX; ++i){
        const token::Token& t = arr[i];
        if(t.type == token::tokentype::NUM){
            if(!now) throw Errors::ParseError("缺少运算符" , t.pos);
            num[ntop++] = Num::Number::parse(t.text, t.textlen);
            now = false;
        }
        else if(t.type == token::tokentype::OP){
            if(now){
                if(t.op != '-') throw Errors::ParseError("此处需要数字、左括号或一元负号" , t.pos);
                ops[otop++] = OpEnt{' ', true};
            } else {
                const int cp = prec(t.op);
                const bool ra = (t.op == '^');
                while(otop > 0 && ops[otop - 1].op != '('){
                    const int tp = ops[otop - 1].unary ? 3 : prec(ops[otop - 1].op);
                    if(tp > cp || (!ra && tp == cp)) Apply::go(num, ntop, ops, otop);
                    else break;
                }
                ops[otop++] = OpEnt{t.op, false};
                now = true;
            }
        }
        else if(t.type == token::tokentype::LPAREN){
            if(!now) throw Errors::ParseError("左括号前缺少运算符" , t.pos);
            ops[otop++] = OpEnt{'(', false};
            now = true;
        }
        else if(t.type == token::tokentype::RPAREN){
            if(now) throw Errors::ParseError("括号内缺少操作数" , t.pos);
            while(otop > 0 && ops[otop - 1].op != '(') Apply::go(num, ntop, ops, otop);
            if(otop == 0) throw Errors::ParseError("右括号没有匹配的左括号" , t.pos);
            otop--;
            now = false;
        }
        else if(t.type == token::tokentype::END){
            if(now) throw Errors::ParseError("表达式不完整" , t.pos);
            break;
        }
        else throw Errors::ParseError("无法识别token" , t.pos);
    }

    while(otop > 0){
        if(ops[otop - 1].op == '(') throw Errors::ParseError("括号不匹配" , 0);
        Apply::go(num, ntop, ops, otop);
    }
    if(ntop != 1) throw Errors::ParseError("表达式无效" , 0);
    return num[0];
}

// ---------- 随机表达式生成 ----------
void putCh(char* buf, int cap, int& len, char c){ if(len < cap - 1) buf[len++] = c; }

void genNumber(char* buf, int cap, int& len){
    int v = rand() % 100;               // 0..99
    char tmp[4]; int t = 0;
    if(v == 0){ tmp[t++] = '0'; }
    else { while(v){ tmp[t++] = static_cast<char>('0' + v % 10); v /= 10; } }
    while(t > 0) putCh(buf, cap, len, tmp[--t]);
    if(rand() % 4 == 0) putCh(buf, cap, len, 'i');   // 1/4 概率复数
}

void genExpr(char* buf, int cap, int& len, int depth);
void genFactor(char* buf, int cap, int& len, int depth){
    if(len >= cap - 16){ genNumber(buf, cap, len); return; }   // 安全兜底
    int r = rand() % 10;
    if(depth > 0 && r < 3){                       // 30% 加括号
        putCh(buf, cap, len, '(');
        genExpr(buf, cap, len, depth - 1);
        putCh(buf, cap, len, ')');
    } else if(r == 3){                            // 一元负号
        putCh(buf, cap, len, '-');
        genFactor(buf, cap, len, depth > 0 ? depth - 1 : 0);
    } else {
        genNumber(buf, cap, len);
    }
}
void genExpr(char* buf, int cap, int& len, int depth){
    genFactor(buf, cap, len, depth);
    static const char ops[] = "+-*/^%";   // isInt() 修复后 % 对复数会正确抛错，不再崩溃
    int terms = rand() % 3;
    for(int k = 0; k < terms; ++k){
        if(len >= cap - 16) return;
        putCh(buf, cap, len, ops[rand() % 6]);
        genFactor(buf, cap, len, depth);
    }
}

} // namespace

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出用 UTF-8，和源文件编码一致，避免乱码
    SetConsoleCP(CP_UTF8);
#endif
    std::printf("=== 表达式求值 对拍（树法 vs 双栈参考）===\n");
    std::srand(20241224);
    const int N = 20000;
    int total = 0, mismatch = 0, bothErr = 0;

    for(int i = 0; i < N; ++i){
        char expr[128]; int len = 0;
        genExpr(expr, static_cast<int>(sizeof(expr)), len, 4);
        if(len == 0){ --i; continue; }
        expr[len] = '\0';

        token::Token toks[512];
        token::tokenize(expr, len, toks, 512);

        bool treeOk = false, refOk = false;
        Num::Number a, b;
        try { MyTree::ExprTree<> t = MyTree::ExprTree<>::BuildTree(toks); a = t.Calcu(); treeOk = true; }
        catch(const Errors::Error&){ treeOk = false; }
        catch(...){ treeOk = false; }
        try { b = refEval(toks); refOk = true; }
        catch(const Errors::Error&){ refOk = false; }
        catch(...){ refOk = false; }

        ++total;
        if(!treeOk && !refOk){ ++bothErr; continue; }        // 都报错 → 一致
        if(treeOk != refOk){                                   // 一成一败 → 不一致
            ++mismatch;
            if(mismatch <= 10)
                std::printf("  [不一致:成/败] %s  (树:%s 参考:%s)\n",
                            expr, treeOk ? "成" : "败", refOk ? "成" : "败");
            continue;
        }
        double dr = std::fabs(a.real() - b.real());            // 都成功 → 比数值
        double di = std::fabs(a.imag() - b.imag());
        if(dr > 1e-6 || di > 1e-6){
            ++mismatch;
            if(mismatch <= 10)
                std::printf("  [不一致:值] %s  树=(%.6f,%.6f) 参考=(%.6f,%.6f)\n",
                            expr, a.real(), a.imag(), b.real(), b.imag());
        }
    }
    std::printf("  共 %d 条：一致 %d，不一致 %d（其中双方都报错 %d 条）\n",
                total, total - mismatch, mismatch, bothErr);
    return mismatch == 0 ? 0 : 1;
}
