// 表达式二叉树实现 —— 成员 A 负责。
//
// TODO(成员A): build / eval / postOrder / toInfix / toIndented / toDot / equalTree。
//
// 验收要求（只是要求，不规定做法）：
//   - 1+2*3 的根是 '+'，右子树根是 '*'；后序序列是 1 2 3 * +
//   - 8/2/2 = 2（左结合）、2^3^2 = 512（右结合）、-2^2 = -4
//   - 括号不匹配、连续运算符、表达式以运算符结尾等，都要抛 ParseError 并给位置
//   - 后序遍历按题目要求用栈实现，不能递归（深表达式会爆栈）
//
// 以下已实现，不用改：析构、移动语义、nodeCount。

#include "expr_tree.h"

#include "error.h"

namespace calc {

using Errors::EvalError;
using Errors::ParseError;

ExprTree::~ExprTree() {
    destroy(root_);
}

ExprTree::ExprTree(ExprTree&& other) noexcept : root_(other.root_) {
    other.root_ = nullptr;
}

ExprTree& ExprTree::operator=(ExprTree&& other) noexcept {
    if (this != &other) {
        destroy(root_);
        root_ = other.root_;
        other.root_ = nullptr;
    }
    return *this;
}

void ExprTree::destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int ExprTree::nodeCount() const {
    if (!root_) return 0;
    int count = 0;
    std::vector<const Node*> stack;
    stack.push_back(root_);
    while (!stack.empty()) {
        const Node* cur = stack.back();
        stack.pop_back();
        ++count;
        if (cur->left)  stack.push_back(cur->left);
        if (cur->right) stack.push_back(cur->right);
    }
    return count;
}

ExprTree ExprTree::build(const std::vector<Token>& tokens) {
    (void)tokens;
    throw ParseError("TODO(成员A): ExprTree::build() 尚未实现", 0);
}

Number ExprTree::eval() const {
    throw EvalError("TODO(成员A): ExprTree::eval() 尚未实现", -1);
}

std::vector<const ExprTree::Node*> ExprTree::postOrder() const {
    throw ParseError("TODO(成员A): ExprTree::postOrder() 尚未实现", -1);
}

std::string ExprTree::toInfix() const {
    throw ParseError("TODO(成员A): ExprTree::toInfix() 尚未实现", -1);
}

std::string ExprTree::toIndented() const {
    throw ParseError("TODO(成员A): ExprTree::toIndented() 尚未实现", -1);
}

std::string ExprTree::toDot() const {
    throw ParseError("TODO(成员A): ExprTree::toDot() 尚未实现", -1);
}

bool ExprTree::equalTree(const ExprTree& other) const {
    (void)other;
    throw ParseError("TODO(成员A): ExprTree::equalTree() 尚未实现", -1);
}

} // namespace calc
