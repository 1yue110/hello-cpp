#pragma once
// 表达式二叉树（二叉链表）—— 成员 A 负责。
//
// 题目 A 禁用 STL：本文件只用 token.h 与 number.h，
// 不引入 <memory>/<string>/<vector> 等任何头文件。

#include "token.h"
#include "number.h"

namespace MyTree {

class ExprTree {
public:
    struct Node {
        bool leaf = false;        // true: 数值原子；false: 运算符
        Num::Number value;        // leaf 为 true 时有效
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

    // 后序遍历求值。空树、除数为零、整数溢出抛 Errors::EvalError。
    Num::Number Calcu();

    const Node* root() const { return root_; }
    bool empty() const { return root_ == nullptr; }
    int nodeCount() const;
    bool equalTree(const ExprTree& other) const;

private:
    Node* root_ = nullptr;

    static void Destroy(Node* n);
};

} // namespace MyTree
