// 数值类型实现 —— 成员 C 负责。
//
// TODO(成员C): 实现 Number 的 parse / isInt / isZero / real / imag /
//              toString / 四则运算 / 一元负号 / operator==。
//
// 验收要求（只是要求，不规定做法）：
//   - 整数运算精确，溢出要检出并抛 EvalError
//   - 除数为 0 抛 EvalError
//   - (3+4i)*(2-i) = 10+5i,  (1+i)/(1-i) = i,  2i*3i = -6
//   - toString 不出现 "3+-2i"、不出现 "10.000000"

#include "number.h"

#include "error.h"

namespace Num {

using Errors::EvalError;
using Errors::ParseError;

Number Number::fromInt(long long v) {
    Number n;
    n.isInt_ = true;
    n.i_ = v;
    return n;
}

Number Number::parse(const char* text, int textlen) {
    (void)text;
    (void)textlen;
    throw ParseError("TODO(成员C): Number::parse() 尚未实现", 0);
}

bool Number::isInt() const { return isInt_; }

bool Number::isZero() const {
    throw EvalError("TODO(成员C): Number::isZero() 尚未实现", -1);
}

double Number::real() const { return isInt_ ? static_cast<double>(i_) : re_; }

double Number::imag() const { return isInt_ ? 0.0 : im_; }

int Number::toString(char* out, int cap) const {
    (void)out;
    (void)cap;
    throw EvalError("TODO(成员C): Number::toString() 尚未实现", -1);
}

Number Number::operator+(const Number& rhs) const {
    (void)rhs;
    throw EvalError("TODO(成员C): Number::operator+ 尚未实现", -1);
}

Number Number::operator-(const Number& rhs) const {
    (void)rhs;
    throw EvalError("TODO(成员C): Number::operator- 尚未实现", -1);
}

Number Number::operator*(const Number& rhs) const {
    (void)rhs;
    throw EvalError("TODO(成员C): Number::operator* 尚未实现", -1);
}

Number Number::operator/(const Number& rhs) const {
    (void)rhs;
    throw EvalError("TODO(成员C): Number::operator/ 尚未实现", -1);
}

Number Number::operator-() const {
    throw EvalError("TODO(成员C): Number::operator-() 尚未实现", -1);
}

bool Number::operator==(const Number& rhs) const {
    (void)rhs;
    throw EvalError("TODO(成员C): Number::operator== 尚未实现", -1);
}

} // namespace Num
