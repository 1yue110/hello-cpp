// 表达式二叉树实现 —— 成员 A 负责。
//
// TODO(成员A): BuildTree / Calcu / postOrder / toInfix / toIndented / toDot / equalTree。
//
// 验收要求（只是要求，不规定做法）：
//   - 1+2*3 的根是 '+'，右子树根是 '*'；后序序列是 1 2 3 * +
//   - 8/2/2 = 2（左结合）、2^3^2 = 512（右结合）、-2^2 = -4
//   - 括号不匹配、连续运算符、表达式以运算符结尾等，都要抛 ParseError 并给位置
//   - 后序遍历用栈实现，不能递归（深表达式会爆栈）
//
// 以下已实现，不用改：析构、移动语义、Destroy。

#include "expr_tree.h"

#include "error.h"

namespace {

int countNodes(const MyTree::ExprTree::Node* n) {
    if (!n) return 0;
    return 1 + countNodes(n->lchild) + countNodes(n->rchild);
}

} // namespace

namespace MyTree {

using Errors::EvalError;
using Errors::ParseError;

ExprTree::~ExprTree() {
    Destroy(root_);
}

ExprTree::ExprTree(ExprTree&& other) noexcept : root_(other.root_) {
    other.root_ = nullptr;
}

ExprTree& ExprTree::operator=(ExprTree&& other) noexcept {
    if (this != &other) {
        Destroy(root_);
        root_ = other.root_;
        other.root_ = nullptr;
    }
    return *this;
}

void ExprTree::Destroy(Node* n) {
    if (!n) return;
    Destroy(n->lchild);
    Destroy(n->rchild);
    delete n;
}

int ExprTree::nodeCount() const {
    return countNodes(root_);
}

ExprTree ExprTree::BuildTree(const token::Token arr[]) {
    (void)arr;
    throw ParseError("TODO(成员A): ExprTree::BuildTree() 尚未实现", 0);
}

Num::Number ExprTree::Calcu() const {
    throw EvalError("TODO(成员A): ExprTree::Calcu() 尚未实现", -1);
}

int ExprTree::postOrder(const Node* out[], int cap) const {
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员A): ExprTree::postOrder() 尚未实现", -1);
}

int ExprTree::toInfix(char* out, int cap) const {
    return toInfix(root_, out, cap);
}

int ExprTree::toInfix(const Node* sub, char* out, int cap) const {
    (void)sub;
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员A): ExprTree::toInfix() 尚未实现", -1);
}

int ExprTree::toIndented(char* out, int cap) const {
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员A): ExprTree::toIndented() 尚未实现", -1);
}

int ExprTree::toDot(char* out, int cap) const {
    (void)out;
    (void)cap;
    throw ParseError("TODO(成员A): ExprTree::toDot() 尚未实现", -1);
}

bool ExprTree::equalTree(const ExprTree& other) const {
    (void)other;
    throw ParseError("TODO(成员A): ExprTree::equalTree() 尚未实现", -1);
}

} // namespace MyTree
