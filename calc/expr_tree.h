#pragma once
// 表达式二叉树（二叉链表）—— 成员 A 负责。
//
// 题目要求：表达式字符串 → 表达式二叉树 → 后序遍历求值。
//
// 【约定】
//   运算符：+ - * / ^ %   （^ 是乘方，右结合；% 求余，仅对整数有意义）
//   优先级按常规数学约定，且一元负号低于乘方，即 -2^2 = -4、(-2)^2 = 4
//   节点结构只是初始建议，A 可以改，main.cpp 也在 A 手里，一起改即可。

#include <string>
#include <vector>

#include "number.h"
#include "token.h"

namespace calc {

class ExprTree {
public:
    struct Node {
        bool    leaf  = false;   // true: 数值原子；false: 运算符
        Number  value;           // leaf == true 时有效
        char    op    = '\0';    // leaf == false 时有效
        Node*   left  = nullptr;
        Node*   right = nullptr; // 一元运算符时可为 nullptr
        int     pos   = -1;
    };

    ExprTree() = default;
    ~ExprTree();

    ExprTree(const ExprTree&)            = delete;
    ExprTree& operator=(const ExprTree&) = delete;
    ExprTree(ExprTree&& other) noexcept;
    ExprTree& operator=(ExprTree&& other) noexcept;

    // 建树。tokens 以 END 结尾。语法错误抛 ParseError，带位置。
    static ExprTree build(const std::vector<Token>& tokens);

    // 后序遍历求值
    Number eval() const;

    std::vector<const Node*> postOrder() const;

    std::string toInfix()    const;   // 中序还原，补最少括号
    std::string toIndented() const;   // 凹入表
    std::string toDot()      const;   // Graphviz

    bool equalTree(const ExprTree& other) const;

    const Node* root() const { return root_; }
    bool empty()      const { return root_ == nullptr; }
    int  nodeCount()  const;

private:
    Node* root_ = nullptr;

    static void destroy(Node* n);
};

} // namespace calc
