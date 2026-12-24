#pragma once
// 表达式二叉树（二叉链表）—— 成员 A 负责。
//
// 模板化：T 是数值后端，需提供：
//   static T parse(const char* text, int textlen)
//   运算符 + - * / 、一元 - 、==
//   static T Power(const T& base, const T& exp, int pos)   // 非负整数指数
//   static T Mod(const T& a, const T& b, int pos)          // 整数取余
//   默认构造、拷贝构造、赋值
// 默认 T = Num::Number（整数/复数模式）；T = Big::BigInt 即大数模式。
// 同一套建树/求值代码支持多种数值后端，体现扩展性。
//
// 题目 A 禁用 STL：本文件只用 token.h 与 number.h，
// 不引入 <memory>/<string>/<vector> 等任何头文件。

#include "token.h"
#include "number.h"

namespace MyTree {

template<class T = Num::Number>
class ExprTree {
public:
    struct Node {
        bool leaf = false;        // true: 数值原子；false: 运算符
        T value;                  // leaf 为 true 时有效
        char op = '\0';           // leaf 为 false 时有效
        Node* lchild = nullptr;
        Node* rchild = nullptr;
        int index = -1;

        bool visited = false;

        Node(bool l = false, char o = '\0',
             Node* lc = nullptr, Node* rc = nullptr, int i = -1)
            : leaf(l), op(o), lchild(lc), rchild(rc), index(i) {}
    };

    ExprTree() = default;
    ~ExprTree();

    ExprTree(const ExprTree&) = delete;
    ExprTree& operator=(const ExprTree&) = delete;
    ExprTree(ExprTree&& other) noexcept;
    ExprTree& operator=(ExprTree&& other) noexcept;

    // 由 token 数组建树（数组以 tokentype::END 收尾）。
    // 语法错误抛 Errors::ParseError。
    static ExprTree BuildTree(const token::Token arr[]);

    // 后序遍历求值。空树、除数为零等抛 Errors::EvalError。
    T Calcu();

    const Node* root() const { return root_; }
    bool empty() const { return root_ == nullptr; }
    int nodeCount() const;
    bool equalTree(const ExprTree& other) const;

private:
    Node* root_ = nullptr;

    static void Destroy(Node* n);
};

} // namespace MyTree
