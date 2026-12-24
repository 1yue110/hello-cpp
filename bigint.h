#pragma once
// bigint.h —— 高精度整数（大数后端，A1 扩展）。不引入 STL。
//
// 存储：十进制数位动态数组（大端，d_[0] 为最高位，每格 0..9）+ 符号位。
// 位数随数值增长、无溢出：2^200 约 61 位、100! 约 158 位，本方案规模足够。
// 复杂度：加法 O(n)、乘法 O(n*m)（竖式）、除法 O(n^2)（长除法），可作性能评价素材。
//
// 实现 ExprTree<T> 的数值后端契约：
//   parse / + - * / 一元- / == / Power / Mod / 拷贝 / 默认构造。
// 除零抛 Errors::EvalError，与 Number 后端行为一致。

#include "error.h"

namespace Big {

class BigInt {
public:
    BigInt();                                       // 0
    BigInt(const BigInt& other);                    // 深拷贝
    BigInt& operator=(const BigInt& other);
    ~BigInt();

    static BigInt parse(const char* text, int textlen);   // 纯数字原子（词法已把负号拆走）
    static BigInt fromLong(long long v);

    char* toString() const;                         // 十进制字符串，调用方 delete[]

    BigInt operator-() const;
    BigInt operator+(const BigInt& rhs) const;
    BigInt operator-(const BigInt& rhs) const;
    BigInt operator*(const BigInt& rhs) const;
    BigInt operator/(const BigInt& rhs) const;      // 截断除法（向 0），除零抛 EvalError
    BigInt operator%(const BigInt& rhs) const;      // 余数（符号同被除数），除零抛 EvalError
    bool   operator==(const BigInt& rhs) const;
    bool   operator<(const BigInt& rhs) const;

    bool isZero() const;

    // ExprTree<T> 的求值接口（^ 与 %）
    static BigInt Power(const BigInt& base, const BigInt& exp, int pos);
    static BigInt Mod(const BigInt& a, const BigInt& b, int pos);

private:
    bool  neg_;      // 符号（零恒为非负）
    int   len_;      // 位数
    char* d_;        // 十进制数位，d_[0] 为最高位

    BigInt(bool neg, int len, char* d);             // 接管 d_（要求已是新建数组）
    void normalize();                               // 去前导 0；零时 neg_=false
    int  absCmp(const BigInt& rhs) const;           // 绝对值比较：1 / 0 / -1

    static BigInt addMag(const BigInt& a, const BigInt& b, bool neg);   // |a|+|b|
    static BigInt subMag(const BigInt& a, const BigInt& b, bool neg);   // |a|-|b|（要求 |a|>=|b|）
    static void divModMag(const BigInt& a, const BigInt& b, BigInt& q, BigInt& r);  // 长除法，b!=0
    long long toLongLongSafe(int pos) const;        // 非负且 ≤100000 才可安全转换
};

// ---------------- 内联实现 ----------------

inline BigInt::BigInt() : neg_(false), len_(1), d_(nullptr) {
    d_ = new char[1];
    d_[0] = 0;
}

inline BigInt::BigInt(bool neg, int len, char* d) : neg_(neg), len_(len), d_(d) {}

inline BigInt::BigInt(const BigInt& other) : neg_(other.neg_), len_(other.len_), d_(nullptr) {
    d_ = new char[len_];
    for (int i = 0; i < len_; ++i) d_[i] = other.d_[i];
}

inline BigInt& BigInt::operator=(const BigInt& other) {
    if (this != &other) {
        char* nd = new char[other.len_];
        for (int i = 0; i < other.len_; ++i) nd[i] = other.d_[i];
        delete[] d_;
        d_ = nd;
        neg_ = other.neg_;
        len_ = other.len_;
    }
    return *this;
}

inline BigInt::~BigInt() { delete[] d_; }

inline bool BigInt::isZero() const { return len_ == 1 && d_[0] == 0; }

inline BigInt BigInt::parse(const char* text, int textlen) {
    if (textlen <= 0) throw Errors::ParseError("空数字" , 0);
    for (int i = 0; i < textlen; ++i) {
        if (text[i] < '0' || text[i] > '9') throw Errors::ParseError("大数只支持十进制数字" , i);
    }
    char* d = new char[textlen];
    for (int i = 0; i < textlen; ++i) d[i] = static_cast<char>(text[i] - '0');
    BigInt r(false, textlen, d);
    r.normalize();
    return r;
}

inline BigInt BigInt::fromLong(long long v) {
    if (v == 0) return BigInt();
    bool neg = v < 0;
    unsigned long long u = neg
        ? static_cast<unsigned long long>(-(v + 1)) + 1ULL
        : static_cast<unsigned long long>(v);
    char tmp[24];
    int t = 0;
    while (u > 0) {
        tmp[t++] = static_cast<char>(u % 10ULL);
        u /= 10ULL;
    }
    char* d = new char[t];
    for (int i = 0; i < t; ++i) d[i] = tmp[t - 1 - i];
    return BigInt(neg, t, d);
}

inline char* BigInt::toString() const {
    const int sign = (neg_ && !isZero()) ? 1 : 0;
    char* s = new char[sign + len_ + 1];
    int p = 0;
    if (sign) s[p++] = '-';
    for (int i = 0; i < len_; ++i) s[p++] = static_cast<char>('0' + d_[i]);
    s[p] = '\0';
    return s;
}

inline BigInt BigInt::operator-() const {
    BigInt r = *this;
    if (!r.isZero()) r.neg_ = !r.neg_;
    return r;
}

inline void BigInt::normalize() {
    int i = 0;
    while (i < len_ - 1 && d_[i] == 0) ++i;   // 去前导 0，至少保留 1 位
    if (i > 0) {
        char* nd = new char[len_ - i];
        for (int j = 0; j < len_ - i; ++j) nd[j] = d_[i + j];
        delete[] d_;
        d_ = nd;
        len_ -= i;
    }
    if (isZero()) neg_ = false;
}

inline int BigInt::absCmp(const BigInt& rhs) const {
    if (len_ != rhs.len_) return len_ > rhs.len_ ? 1 : -1;
    for (int i = 0; i < len_; ++i) {
        if (d_[i] != rhs.d_[i]) return d_[i] > rhs.d_[i] ? 1 : -1;
    }
    return 0;
}

inline bool BigInt::operator==(const BigInt& rhs) const {
    return neg_ == rhs.neg_ && absCmp(rhs) == 0;
}

inline bool BigInt::operator<(const BigInt& rhs) const {
    if (neg_ != rhs.neg_) return neg_;
    const int c = absCmp(rhs);
    return neg_ ? c > 0 : c < 0;
}

inline BigInt BigInt::addMag(const BigInt& a, const BigInt& b, bool neg) {
    const int m = a.len_ > b.len_ ? a.len_ : b.len_;
    char* tmp = new char[m + 1];      // 小端存放
    int carry = 0, i = a.len_ - 1, j = b.len_ - 1, k = 0;
    while (i >= 0 || j >= 0) {
        int s = carry;
        if (i >= 0) s += a.d_[i--];
        if (j >= 0) s += b.d_[j--];
        tmp[k++] = static_cast<char>(s % 10);
        carry = s / 10;
    }
    if (carry) tmp[k++] = static_cast<char>(carry);
    char* d = new char[k];
    for (int x = 0; x < k; ++x) d[x] = tmp[k - 1 - x];   // 反转为大端
    delete[] tmp;
    return BigInt(neg, k, d);
}

inline BigInt BigInt::subMag(const BigInt& a, const BigInt& b, bool neg) {
    char* tmp = new char[a.len_];     // 小端存放
    int borrow = 0, i = a.len_ - 1, j = b.len_ - 1, k = 0;
    while (i >= 0) {
        int s = a.d_[i--] - borrow;
        if (j >= 0) s -= b.d_[j--];
        if (s < 0) { s += 10; borrow = 1; }
        else borrow = 0;
        tmp[k++] = static_cast<char>(s);
    }
    char* d = new char[k];
    for (int x = 0; x < k; ++x) d[x] = tmp[k - 1 - x];   // 反转为大端
    delete[] tmp;
    BigInt r(neg, k, d);
    r.normalize();
    return r;
}

inline BigInt BigInt::operator+(const BigInt& rhs) const {
    if (neg_ == rhs.neg_) return addMag(*this, rhs, neg_);
    const int c = absCmp(rhs);
    if (c == 0) return BigInt();
    if (c > 0) return subMag(*this, rhs, neg_);
    return subMag(rhs, *this, rhs.neg_);
}

inline BigInt BigInt::operator-(const BigInt& rhs) const {
    return *this + (-rhs);
}

inline BigInt BigInt::operator*(const BigInt& rhs) const {
    if (isZero() || rhs.isZero()) return BigInt();
    const int n = len_ + rhs.len_;
    long long* acc = new long long[n];  // 小端累加，中途可达 81*n，用 long long 防溢出
    for (int t = 0; t < n; ++t) acc[t] = 0;
    for (int i = len_ - 1; i >= 0; --i) {
        for (int j = rhs.len_ - 1; j >= 0; --j) {
            acc[(len_ - 1 - i) + (rhs.len_ - 1 - j)] += d_[i] * rhs.d_[j];
        }
    }
    long long carry = 0;
    for (int t = 0; t < n; ++t) {
        const long long s = acc[t] + carry;
        acc[t] = s % 10;
        carry = s / 10;
    }
    int len = n;
    while (len > 1 && acc[len - 1] == 0) --len;
    char* d = new char[len];
    for (int x = 0; x < len; ++x) d[x] = static_cast<char>(acc[len - 1 - x]);
    delete[] acc;
    return BigInt(neg_ != rhs.neg_, len, d);
}

inline void BigInt::divModMag(const BigInt& a, const BigInt& b, BigInt& q, BigInt& r) {
    q = BigInt();
    r = BigInt();
    char* qd = new char[a.len_];      // 商的大端数位
    int qlen = 0;
    for (int i = 0; i < a.len_; ++i) {
        // r = r*10 + a.d_[i]
        char* nd = new char[r.len_ + 1];
        for (int t = 0; t < r.len_; ++t) nd[t] = r.d_[t];
        nd[r.len_] = a.d_[i];
        delete[] r.d_;
        r.d_ = nd;
        r.len_ += 1;
        r.normalize();
        // 试商：逐次减去除数（不变量保证每步商 ≤ 9）
        int c = 0;
        while (r.absCmp(b) >= 0) {
            r = subMag(r, b, false);
            ++c;
        }
        qd[qlen++] = static_cast<char>(c);
    }
    char* qq = new char[qlen];
    for (int t = 0; t < qlen; ++t) qq[t] = qd[t];
    delete[] qd;
    q = BigInt(false, qlen, qq);
    q.normalize();
    r.neg_ = false;
}

inline BigInt BigInt::operator/(const BigInt& rhs) const {
    if (rhs.isZero()) throw Errors::EvalError("大数除数为零" , 0);
    BigInt q, r;
    divModMag(*this, rhs, q, r);
    if (!q.isZero()) q.neg_ = (neg_ != rhs.neg_);
    return q;
}

inline BigInt BigInt::operator%(const BigInt& rhs) const {
    if (rhs.isZero()) throw Errors::EvalError("大数除数为零" , 0);
    BigInt q, r;
    divModMag(*this, rhs, q, r);
    if (!r.isZero()) r.neg_ = neg_;
    return r;
}

inline long long BigInt::toLongLongSafe(int pos) const {
    if (neg_) throw Errors::EvalError("大数指数不能为负" , pos);
    if (len_ > 6) throw Errors::EvalError("大数指数过大（上限 100000）" , pos);
    long long v = 0;
    for (int i = 0; i < len_; ++i) v = v * 10 + d_[i];
    if (v > 100000) throw Errors::EvalError("大数指数过大（上限 100000）" , pos);
    return v;
}

inline BigInt BigInt::Power(const BigInt& base, const BigInt& exp, int pos) {
    long long x = exp.toLongLongSafe(pos);
    BigInt result = BigInt::fromLong(1);
    BigInt b = base;
    while (x > 0) {
        if (x & 1) result = result * b;
        b = b * b;
        x >>= 1;
    }
    return result;
}

inline BigInt BigInt::Mod(const BigInt& a, const BigInt& b, int pos) {
    if (b.isZero()) throw Errors::EvalError("大数除数为零" , pos);
    return a % b;
}

} // namespace Big
