#pragma once
// 数值类型 —— 成员 C 负责。
//
// 题目要求"具有计算整数和复数四则运算的功能"。整数要精确、要能检出溢出，
// 复数是 (实部, 虚部)。怎么在内部表示由 C 决定，只要下面的公有接口语义不变。
//
// 【约定】Number::parse 收到的原文形如 "42" / "-3.5" / "4i" / "i"，
//         格式非法时抛 ParseError。

#include <string>
#include <string_view>

namespace calc {

class Number {
public:
    Number() = default;

    static Number fromInt(long long v);

    // 解析词法给出的原文
    static Number parse(std::string_view s);

    bool   isInt()  const;      // 是否处于整数模式
    bool   isZero() const;
    double real()   const;      // 实部（整数模式返回整数值）
    double imag()   const;      // 虚部（整数模式返回 0）

    // 结果转字符串。输出格式由 C 决定，但要求：
    //   虚部为 0 时不出现虚部；整数结果不出现小数点后的 0；不能出现 "3+-2i" 这种形式
    std::string toString() const;

    // 四则运算。除数为 0、整数溢出都要抛 EvalError。
    Number operator+(const Number& rhs) const;
    Number operator-(const Number& rhs) const;
    Number operator*(const Number& rhs) const;
    Number operator/(const Number& rhs) const;
    Number operator-() const;                  // 一元取负
    bool   operator==(const Number& rhs) const;

private:
    // ↓ 以下是初始建议，C 可以整个换掉，只要不动上面的公有接口
    bool      isInt_ = true;
    long long i_     = 0;
    double    re_    = 0.0;
    double    im_    = 0.0;
};

} // namespace calc
