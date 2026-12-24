#include "render.h"

#include <cstring>

namespace {

using Node = MyTree::ExprTree::Node;

// 简易字符串缓冲区：顺序追加，超长截断，始终 '\0' 结尾。
struct Out {
    char* buf;
    int   cap;
    int   len;

    Out(char* b, int c) : buf(b), cap(c), len(0) {
        if (buf != nullptr && cap > 0) buf[0] = '\0';
    }

    void append(const char* s) {
        if (buf == nullptr || cap <= 0) return;
        while (*s != '\0' && len < cap - 1) buf[len++] = *s++;
        buf[len] = '\0';
    }

    void appendChar(char c) {
        if (buf == nullptr || cap <= 0) return;
        if (len < cap - 1) buf[len++] = c;
        buf[len] = '\0';
    }

    void appendInt(int v) {
        if (v == 0) { appendChar('0'); return; }
        unsigned int u;
        if (v < 0) {
            appendChar('-');
            u = static_cast<unsigned int>(-(v + 1)) + 1u;   // 避免 INT_MIN 取负溢出
        } else {
            u = static_cast<unsigned int>(v);
        }
        char tmp[16];
        int  t = 0;
        while (u > 0) {
            tmp[t++] = static_cast<char>('0' + (u % 10u));
            u /= 10u;
        }
        while (t > 0) appendChar(tmp[--t]);
    }
};

// 是否为"一元负号"节点（与 expr_tree.cpp 的表示一致：op==' ' 且无左孩子）。
bool isUnary(const Node* n) {
    return n != nullptr && !n->leaf && n->op == ' ' && n->lchild == nullptr;
}

// 节点标签：叶子 = toString()，一元负号 = "-"，二元 = op 字符。
void appendLabel(const Node* n, Out& o) {
    if (n->leaf) {
        char* s = n->value.toString();
        o.append(s);
        delete[] s;
    } else if (isUnary(n)) {
        o.append("-");
    } else {
        o.appendChar(n->op);
    }
}

// ---------- 三种序列 ----------

// 后序（后缀）：左、右、根，原子间空格分隔。
void postRec(const Node* n, Out& o, bool& first) {
    if (n == nullptr) return;
    postRec(n->lchild, o, first);
    postRec(n->rchild, o, first);
    if (!first) o.append(" ");
    appendLabel(n, o);
    first = false;
}

// 先序（前缀）：根、左、右，原子间空格分隔。
void preRec(const Node* n, Out& o, bool& first) {
    if (n == nullptr) return;
    if (!first) o.append(" ");
    appendLabel(n, o);
    first = false;
    preRec(n->lchild, o, first);
    preRec(n->rchild, o, first);
}

// ---------- 最少括号中缀 ----------
int childPrec(const Node* n) {
    if (n->leaf) return 9;               // 叶子永不加括号
    if (isUnary(n)) return 3;            // 一元负号：高于 * /，低于 ^
    switch (n->op) {
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 2;
        case '^': return 4;
        default: return 0;
    }
}
bool isRightAssoc(const Node* n) { return n != nullptr && !n->leaf && n->op == '^'; }

// 左孩子是否需要括号
bool parenLeft(const Node* child, const Node* parent) {
    if (child == nullptr || child->leaf) return false;
    int cp = childPrec(child), pp = childPrec(parent);
    if (cp < pp) return true;
    if (cp == pp && isRightAssoc(parent)) return true;   // (2^3)^2 需要括号
    return false;
}
// 右孩子是否需要括号
bool parenRight(const Node* child, const Node* parent) {
    if (child == nullptr || child->leaf) return false;
    if (isUnary(child)) return true;                     // 3 - (-2)
    int cp = childPrec(child), pp = childPrec(parent);
    if (cp < pp) return true;
    if (cp == pp && !isRightAssoc(parent)) return true;  // a - (b - c)
    return false;
}

void infixMinRec(const Node* n, Out& o) {
    if (n == nullptr) return;
    if (n->leaf) {
        char* s = n->value.toString();
        o.append(s);
        delete[] s;
        return;
    }
    if (isUnary(n)) {
        o.append("-");
        if (n->rchild != nullptr && !n->rchild->leaf) {   // 负号作用于二元子树 → 加括号
            o.append("(");
            infixMinRec(n->rchild, o);
            o.append(")");
        } else {
            infixMinRec(n->rchild, o);
        }
        return;
    }
    // 二元
    if (parenLeft(n->lchild, n)) { o.append("("); infixMinRec(n->lchild, o); o.append(")"); }
    else infixMinRec(n->lchild, o);

    o.append(" "); o.appendChar(n->op); o.append(" ");

    if (parenRight(n->rchild, n)) { o.append("("); infixMinRec(n->rchild, o); o.append(")"); }
    else infixMinRec(n->rchild, o);
}

// ---------- SVG：先布局（x = 叶子从左到右的序号，y = 深度），再画边、画节点 ----------

void svgLayout(const Node* n, int depth, int& nextLeaf, int& maxDepth, int* xs, int* ys) {
    if (n == nullptr) return;
    if (depth > maxDepth) maxDepth = depth;

    int x;
    if (n->leaf) {
        x = nextLeaf++;
    } else if (isUnary(n)) {
        svgLayout(n->rchild, depth + 1, nextLeaf, maxDepth, xs, ys);
        x = xs[n->rchild->index];
    } else {
        svgLayout(n->lchild, depth + 1, nextLeaf, maxDepth, xs, ys);
        svgLayout(n->rchild, depth + 1, nextLeaf, maxDepth, xs, ys);
        x = (xs[n->lchild->index] + xs[n->rchild->index]) / 2;
    }
    xs[n->index] = x;
    ys[n->index] = depth;
}

void svgEdges(const Node* n, const int* xs, const int* ys,
              int unitX, int unitY, int margin, Out& o) {
    if (n == nullptr) return;
    const int cx = xs[n->index] * unitX + margin;
    const int cy = ys[n->index] * unitY + margin;

    const Node* kids[2] = { n->lchild, n->rchild };
    for (int k = 0; k < 2; ++k) {
        if (kids[k] != nullptr) {
            const int cx2 = xs[kids[k]->index] * unitX + margin;
            const int cy2 = ys[kids[k]->index] * unitY + margin;
            o.append("  <line x1=\""); o.appendInt(cx);
            o.append("\" y1=\"");      o.appendInt(cy);
            o.append("\" x2=\"");      o.appendInt(cx2);
            o.append("\" y2=\"");      o.appendInt(cy2);
            o.append("\" stroke=\"#9aa0a6\" stroke-width=\"2\"/>\n");
            svgEdges(kids[k], xs, ys, unitX, unitY, margin, o);
        }
    }
}

void svgNodes(const Node* n, const int* xs, const int* ys,
              int unitX, int unitY, int margin, Out& o) {
    if (n == nullptr) return;
    const int cx = xs[n->index] * unitX + margin;
    const int cy = ys[n->index] * unitY + margin;

    if (n->leaf) {
        char lab[128];
        { Out l(lab, static_cast<int>(sizeof(lab))); appendLabel(n, l); }
        int w = static_cast<int>(std::strlen(lab)) * 9 + 16;   // 按标签长度定框宽
        if (w < 56) w = 56;
        o.append("  <rect x=\""); o.appendInt(cx - w / 2);
        o.append("\" y=\"");      o.appendInt(cy - 16);
        o.append("\" width=\"");  o.appendInt(w);
        o.append("\" height=\"32\" rx=\"7\" fill=\"#e8f0fe\" stroke=\"#3b6fd6\" stroke-width=\"2\"/>\n");
        o.append("  <text x=\""); o.appendInt(cx);
        o.append("\" y=\"");      o.appendInt(cy);
        o.append("\" text-anchor=\"middle\" dominant-baseline=\"central\" fill=\"#1a237e\">");
        o.append(lab);
        o.append("</text>\n");
    } else {
        o.append("  <circle cx=\""); o.appendInt(cx);
        o.append("\" cy=\"");        o.appendInt(cy);
        o.append("\" r=\"20\" fill=\"#fdecea\" stroke=\"#d64545\" stroke-width=\"2\"/>\n");
        o.append("  <text x=\""); o.appendInt(cx);
        o.append("\" y=\"");      o.appendInt(cy);
        o.append("\" text-anchor=\"middle\" dominant-baseline=\"central\" fill=\"#7a1f1f\">");
        appendLabel(n, o);
        o.append("</text>\n");
    }

    svgNodes(n->lchild, xs, ys, unitX, unitY, margin, o);
    svgNodes(n->rchild, xs, ys, unitX, unitY, margin, o);
}

} // namespace

namespace Render {

void toSvgReport(const MyTree::ExprTree& tree, const char* result,
                 char* out, int cap) {
    Out o(out, cap);
    const Node* root = tree.root();
    if (root == nullptr) return;

    // 三种序列（由本模块从树上生成）
    char prefix[2048], infix[2048], postfix[2048];
    { Out p(prefix, static_cast<int>(sizeof(prefix))); bool first = true; preRec(root, p, first); }
    { Out i(infix, static_cast<int>(sizeof(infix)));   infixMinRec(root, i); }
    { Out s(postfix, static_cast<int>(sizeof(postfix))); bool first = true; postRec(root, s, first); }

    // 树布局
    const int n = tree.nodeCount();
    int* xs = new int[n + 1];
    int* ys = new int[n + 1];
    for (int i = 0; i <= n; ++i) { xs[i] = 0; ys[i] = 0; }

    int nextLeaf = 0, maxDepth = 0;
    svgLayout(root, 0, nextLeaf, maxDepth, xs, ys);

    const int unitX = 84, unitY = 84, margin = 40, pad = 30;
    const int treeW = (nextLeaf - 1) * unitX + 2 * (margin + pad);
    const int treeH = maxDepth * unitY + 2 * (margin + pad);

    const int headerH = 120;
    int maxLine = static_cast<int>(std::strlen(result));
    int lp = static_cast<int>(std::strlen(prefix));
    int li = static_cast<int>(std::strlen(infix));
    int ls = static_cast<int>(std::strlen(postfix));
    if (lp > maxLine) maxLine = lp;
    if (li > maxLine) maxLine = li;
    if (ls > maxLine) maxLine = ls;

    const int W0 = treeW > 520 ? treeW : 520;
    // 内容宽度按 9px/字符估算，再计入最长固定标签"中缀(最少括号): "约 126px 及左右边距，
    // 否则长表达式时行尾会被 viewBox 裁掉。
    const int W1 = maxLine * 9 + 180;
    const int W = W1 > W0 ? W1 : W0;
    const int H = headerH + treeH + 20;

    o.append("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    o.append("<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" viewBox=\"0 0 ");
    o.appendInt(W); o.appendChar(' '); o.appendInt(H);
    o.append("\" font-family=\"Consolas, 'Courier New', monospace\" font-size=\"15\">\n");
    o.append("  <rect x=\"0\" y=\"0\" width=\""); o.appendInt(W);
    o.append("\" height=\""); o.appendInt(H);
    o.append("\" fill=\"#ffffff\"/>\n");

    o.append("  <text x=\"10\" y=\"26\" font-size=\"16\" font-weight=\"bold\" fill=\"#202124\">计算结果: ");
    o.append(result);
    o.append("</text>\n");
    o.append("  <text x=\"10\" y=\"50\" font-size=\"14\" fill=\"#5f6368\">前缀(先序): ");
    o.append(prefix);
    o.append("</text>\n");
    o.append("  <text x=\"10\" y=\"72\" font-size=\"14\" fill=\"#5f6368\">中缀(最少括号): ");
    o.append(infix);
    o.append("</text>\n");
    o.append("  <text x=\"10\" y=\"94\" font-size=\"14\" fill=\"#5f6368\">后缀(后序): ");
    o.append(postfix);
    o.append("</text>\n");

    o.append("  <g transform=\"translate(0, "); o.appendInt(headerH); o.append(")\">\n");
    svgEdges(root, xs, ys, unitX, unitY, margin, o);
    svgNodes(root, xs, ys, unitX, unitY, margin, o);
    o.append("  </g>\n");

    o.append("</svg>\n");

    delete[] xs;
    delete[] ys;
}

} // namespace Render
