#pragma once
// 表达式二叉树（二叉链表）—— 成员 A 负责。
//
// 题目 A 禁用 STL：本文件只用 token.h 与 number.h，
// 不引入 <memory>/<string>/<vector> 等任何头文件。
//
// 【界面接入须知（GUI 版）】
//   - 核心代码不向屏幕输出、不调用 exit()；所有错误通过抛
//     Errors::ParseError / Errors::EvalError 交给界面，由按钮回调统一 catch。
//   - 文本结果（中序、凹入表、DOT）全部写进调用方 char 缓冲区，不动态分配。
//   - 界面粘贴的长表达式可能嵌套很深，建树超过 kMaxDepth 时必须抛
//     ParseError，避免递归爆栈。
//   - Node 归 ExprTree 所有；ExprTree 禁止拷贝、允许移动，
//     因此可以写 ExprTree t = ExprTree::BuildTree(tokens);

#include "token.h"
#include "number.h"

namespace MyTree {

class ExprTree {
public:
    // 递归建树/遍历允许的最大嵌套层数，超过抛 Errors::ParseError。
    enum { kMaxDepth = 200 };

    struct Node {
        bool leaf = false;        // true: 数值原子；false: 运算符
        Num::Number value;        // leaf 为 true 时有效
        char op = '\0';           // leaf 为 false 时有效
        Node* lchild = nullptr;
        Node* rchild = nullptr;
        int index = -1;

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
    Num::Number Calcu() const;

    // 后序遍历序列：把节点指针按后序写入 out[0..cap-1]，
    // 返回树上节点总数（可能大于 cap）；cap 不足时只填前 cap 个。
    int postOrder(const Node* out[], int cap) const;

    // 中序还原成一行（最少括号），写入 out，返回写入长度（不含 '\0'）。
    // 缓冲区不足时截断。sub 可为 nullptr（写空串）。
    int toInfix(char* out, int cap) const;
    int toInfix(const Node* sub, char* out, int cap) const;

    // 凹入表，写入 out，返回写入长度（不含 '\0'）。
    int toIndented(char* out, int cap) const;

    // Graphviz DOT 文本，写入 out，返回写入长度（不含 '\0'）。
    int toDot(char* out, int cap) const;

    bool equalTree(const ExprTree& other) const;

    const Node* root() const { return root_; }
    bool empty() const { return root_ == nullptr; }
    int nodeCount() const;

private:
    Node* root_ = nullptr;

    static void Destroy(Node* n);
};

} // namespace MyTree
