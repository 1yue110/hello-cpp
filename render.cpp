#include "render.h"

namespace {

using Node = MyTree::ExprTree::Node;

// 简易字符串缓冲区：顺序追加，超长截断，始终 '\0' 结尾。
struct Out {
    char* buf;
    int   cap;   // 总容量（含结尾 '\0'）
    int   len;   // 当前已写入字符数（不含 '\0'）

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
        if (v < 0) { appendChar('-'); v = -v; }
        char tmp[16];
        int  t = 0;
        while (v > 0) {
            tmp[t++] = static_cast<char>('0' + (v % 10));
            v /= 10;
        }
        while (t > 0) appendChar(tmp[--t]);
    }
};

// 是否为"一元负号"节点（与 expr_tree.cpp 的表示一致：op==' ' 且无左孩子）。
bool isUnary(const Node* n) {
    return n != nullptr && !n->leaf && n->op == ' ' && n->lchild == nullptr;
}

// 文本树标签：一元负号用 "neg"，避免与二元减号混淆。
void appendShapeLabel(const Node* n, Out& o) {
    if (n->leaf) {
        char* s = n->value.toString();
        o.append(s);
        delete[] s;
    } else if (isUnary(n)) {
        o.append("neg");
    } else {
        o.appendChar(n->op);
    }
}

// 图形树标签：一元负号用 "-"（图里更自然）。
void appendSvgLabel(const Node* n, Out& o) {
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

void shapeRec(const Node* n, int depth, Out& o) {
    if (n == nullptr) return;

    for (int i = 0; i < depth; ++i) o.append("  ");
    appendShapeLabel(n, o);
    o.appendChar('\n');

    shapeRec(n->lchild, depth + 1, o);
    shapeRec(n->rchild, depth + 1, o);
}

// ---- SVG：先布局（x = 叶子从左到右的序号，y = 深度），再画边、画节点 ----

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
        o.append("  <rect x=\""); o.appendInt(cx - 28);
        o.append("\" y=\"");      o.appendInt(cy - 16);
        o.append("\" width=\"56\" height=\"32\" rx=\"7\" fill=\"#e8f0fe\" stroke=\"#3b6fd6\" stroke-width=\"2\"/>\n");
        o.append("  <text x=\""); o.appendInt(cx);
        o.append("\" y=\"");      o.appendInt(cy);
        o.append("\" text-anchor=\"middle\" dominant-baseline=\"central\" fill=\"#1a237e\">");
        appendSvgLabel(n, o);
        o.append("</text>\n");
    } else {
        o.append("  <circle cx=\""); o.appendInt(cx);
        o.append("\" cy=\"");        o.appendInt(cy);
        o.append("\" r=\"20\" fill=\"#fdecea\" stroke=\"#d64545\" stroke-width=\"2\"/>\n");
        o.append("  <text x=\""); o.appendInt(cx);
        o.append("\" y=\"");      o.appendInt(cy);
        o.append("\" text-anchor=\"middle\" dominant-baseline=\"central\" fill=\"#7a1f1f\">");
        appendSvgLabel(n, o);
        o.append("</text>\n");
    }

    svgNodes(n->lchild, xs, ys, unitX, unitY, margin, o);
    svgNodes(n->rchild, xs, ys, unitX, unitY, margin, o);
}

} // namespace

namespace Render {

void treeShape(const MyTree::ExprTree& tree, char* out, int cap) {
    Out o(out, cap);
    shapeRec(tree.root(), 0, o);
}

void toSvg(const MyTree::ExprTree& tree, char* out, int cap) {
    Out o(out, cap);
    const Node* root = tree.root();
    if (root == nullptr) return;

    const int n = tree.nodeCount();
    int* xs = new int[n + 1];
    int* ys = new int[n + 1];
    for (int i = 0; i <= n; ++i) { xs[i] = 0; ys[i] = 0; }

    int nextLeaf = 0, maxDepth = 0;
    svgLayout(root, 0, nextLeaf, maxDepth, xs, ys);

    const int unitX = 84, unitY = 84, margin = 40, pad = 30;
    const int W = (nextLeaf - 1) * unitX + 2 * (margin + pad);
    const int H = maxDepth * unitY + 2 * (margin + pad);

    o.append("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    o.append("<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" viewBox=\"0 0 ");
    o.appendInt(W); o.appendChar(' '); o.appendInt(H);
    o.append("\" font-family=\"Consolas, 'Courier New', monospace\" font-size=\"15\">\n");

    svgEdges(root, xs, ys, unitX, unitY, margin, o);
    svgNodes(root, xs, ys, unitX, unitY, margin, o);

    o.append("</svg>\n");

    delete[] xs;
    delete[] ys;
}

void toSvgReport(const MyTree::ExprTree& tree,
                 const char* result, const char* postfix, const char* infix,
                 char* out, int cap) {
    Out o(out, cap);
    const Node* root = tree.root();
    if (root == nullptr) return;

    const int n = tree.nodeCount();
    int* xs = new int[n + 1];
    int* ys = new int[n + 1];
    for (int i = 0; i <= n; ++i) { xs[i] = 0; ys[i] = 0; }

    int nextLeaf = 0, maxDepth = 0;
    svgLayout(root, 0, nextLeaf, maxDepth, xs, ys);

    const int unitX = 84, unitY = 84, margin = 40, pad = 30;
    const int treeW = (nextLeaf - 1) * unitX + 2 * (margin + pad);
    const int treeH = maxDepth * unitY + 2 * (margin + pad);

    const int headerH = 100;
    const int W = treeW > 520 ? treeW : 520;
    const int H = headerH + treeH + 20;

    o.append("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    o.append("<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" viewBox=\"0 0 ");
    o.appendInt(W); o.appendChar(' '); o.appendInt(H);
    o.append("\" font-family=\"Consolas, 'Courier New', monospace\" font-size=\"15\">\n");
    o.append("  <rect x=\"0\" y=\"0\" width=\""); o.appendInt(W);
    o.append("\" height=\""); o.appendInt(H);
    o.append("\" fill=\"#ffffff\"/>\n");

    o.append("  <text x=\"10\" y=\"28\" font-size=\"16\" font-weight=\"bold\" fill=\"#202124\">计算结果: ");
    o.append(result);
    o.append("</text>\n");
    o.append("  <text x=\"10\" y=\"52\" font-size=\"14\" fill=\"#5f6368\">后序序列: ");
    o.append(postfix);
    o.append("</text>\n");
    o.append("  <text x=\"10\" y=\"74\" font-size=\"14\" fill=\"#5f6368\">中缀表达式: ");
    o.append(infix);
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
