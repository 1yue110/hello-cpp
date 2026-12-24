#pragma once
// 表达式树可视化（必做①扩展）—— 只读渲染模块。
//
// 约定：
//   - 只读取 ExprTree 的公有接口（root() 与 Node 的公开字段），不修改树。
//   - 不引入 STL；输出到调用者提供的缓冲区 out（容量 cap 字节，含结尾 '\0'）。
//   - 超长时静默截断，保证缓冲区始终以 '\0' 结尾。
//
// 输出格式：
//   treeShape —— 控制台树形图（缩进列表，调试用）：先序，每层缩进 2 空格，
//        叶子 = value.toString()；二元运算符 = op 字符；一元负号 = "neg"。
//   toSvg     —— 自包含 SVG 矢量图：双击用浏览器打开，可缩放/滚动，节点再多也放得下。
//        叶子 = 圆角矩形，运算符 = 圆形；根在上、子树向下。

#include "expr_tree.h"

namespace Render {
    void treeShape(const MyTree::ExprTree& tree, char* out, int cap);
    void toSvg(const MyTree::ExprTree& tree, char* out, int cap);
    // 完整"求值报告" SVG：顶部三行（计算结果 / 后序 / 中缀）+ 下方树形图。
    // result / postfix / infix 为已格式化字符串（调用方负责），不含 XML 特殊字符。
    void toSvgReport(const MyTree::ExprTree& tree,
                     const char* result, const char* postfix, const char* infix,
                     char* out, int cap);
}
