#pragma once
// 表达式树可视化 —— 只读渲染模块（模板化，支持多种数值后端）。
//
// 约定：
//   - 只读取 ExprTree<T> 的公有接口（root() / nodeCount() 与 Node 的公开字段），不修改树。
//   - 不引入 STL；输出到调用者提供的缓冲区 out（容量 cap 字节，含结尾 '\0'）。
//   - 超长时静默截断，保证缓冲区始终以 '\0' 结尾。
//
// toSvgReport —— 自包含 SVG 求值报告：双击用浏览器打开，可缩放/滚动，节点再多也放得下。
//   顶部四行：计算结果 / 前缀(先序) / 中缀(最少括号) / 后缀(后序)；
//   下方树形图：叶子 = 圆角矩形，运算符 = 圆形；根在上、子树向下。
//   三种序列由本模块从树上直接生成，调用方只需给 result（计算结果字符串）。
//   T 支持 Num::Number（整数/复数模式）与 Big::BigInt（大数模式）。

#include "expr_tree.h"

namespace Render {
    template<class T>
    void toSvgReport(const MyTree::ExprTree<T>& tree, const char* result,
                     char* out, int cap);
}
