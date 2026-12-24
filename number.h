#pragma once
// 数值类型 —— 成员 C 负责。
//
// 题目要求"具有计算整数和复数四则运算的功能"。整数要精确、要能检出溢出，
// 复数是 (实部, 虚部)。怎么在内部表示由 C 决定，只要下面的公有接口语义不变。
//
// 【约定】Number::parse 收到的原文形如 "42" / "-3.5" / "4i" / "i"，
//         格式非法时抛 ParseError。

namespace Num {

class Number {
public:
    Number() = default;
    Number(bool isS,bool issD,bool isxD, double ss,double xx):isS_(isS),isSD_(issD),isXD_(isxD),s_(ss),x_(xx){}

    static Number fromInt(double v);
    static Number parse(const char* text, int textlen);
    static bool isNum(char c);
    static bool isFu(char c);

    // 供 ExprTree<T> 的求值接口调用（^ 与 %；BigInt 后端也实现同名静态方法）。
    static Number Power(const Number& base, const Number& exp, int pos);
    static Number Mod(const Number& a, const Number& b, int pos);

    bool isInt() const;

    bool   isReal()  const;      // 是否处于实数模式
    bool   isSDouble() const;     //实部是否处于小数模式
    bool   isXDouble() const;     //虚部是否处于小数模式
    bool   isZero() const;
    double real()   const;      // 实部（整数模式返回整数值）
    double imag()   const;      // 虚部（整数模式返回 0）

    // 结果转字符串。输出格式由 C 决定，但要求：
    //   虚部为 0 时不出现虚部；整数结果不出现小数点后的 0；不能出现 "3+-2i" 这种形式
    char* toString() const;

    // 四则运算。除数为 0、整数溢出都要抛 EvalError。
    Number operator+(const Number& rhs) const;
    Number operator-(const Number& rhs) const;
    Number operator*(const Number& rhs) const;
    Number operator/(const Number& rhs) const;
    Number operator-() const;                  // 一元取负
    bool   operator==(const Number& rhs) const;

private:
    // ↓ 以下是初始建议，C 可以整个换掉，只要不动上面的公有接口
    bool      isS_=true;
    bool      isSD_ =false;
    bool      isXD_ =false;   
    double      s_ =0;
    double      x_ =0;
};

} 