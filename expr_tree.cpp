#include "expr_tree.h"
#include "error.h"

namespace{
    int CountNodes(const MyTree::ExprTree::Node* root){
        if(root == nullptr)return 0;
        return 1 + CountNodes(root->lchild) + CountNodes(root->rchild);
    }

    struct opEntry{
        char op;
        int index;
        bool flag;
    };

    int Precedence(char op){
        switch(op){
            case '+':
            case '-':
                return 1;
            case '*':
            case '/':
            case '%':
                return 2;
            case '^':
                return 4;
            default:
                return 0;
        }
    }

    // 整数乘方：底可为任意数，指数必须是非负整数。
    // Number 只暴露 + - * / 与 fromInt，故用快速幂实现。
    Num::Number Power(Num::Number base, const Num::Number& exp, int pos){
        if(!exp.isInt()){
            throw Errors::EvalError("乘方指数必须是整数" , pos);
        }
        long long e = static_cast<long long>(exp.real());
        if(e < 0){
            throw Errors::EvalError("暂不支持负指数" , pos);
        }

        Num::Number result = Num::Number::fromInt(1);
        while(e > 0){
            if(e & 1){
                result = result * base;
            }
            base = base * base;
            e >>= 1;
        }
        return result;
    }

    // 取余：仅对整数有意义，除数为零抛错。
    Num::Number Mod(const Num::Number& a, const Num::Number& b, int pos){
        if(!a.isInt() || !b.isInt()){
            throw Errors::EvalError("取余只支持整数" , pos);
        }
        if(b.isZero()){
            throw Errors::EvalError("取余除数为零" , pos);
        }
        return Num::Number::fromInt(static_cast<long long>(a.real()) % static_cast<long long>(b.real()));
    }

}

namespace MyTree{
    ExprTree::~ExprTree(){Destroy(root_);}

    ExprTree::ExprTree(ExprTree&& other) noexcept : root_(other.root_){
        other.root_ = nullptr;
    }

    ExprTree& ExprTree::operator=(ExprTree&& other)noexcept{
        if (this != &other) {
            Destroy(root_);
            root_ = other.root_;
            other.root_ = nullptr;
        }
        return *this;
    }

    void ExprTree::Destroy(Node* root){
        if(root == nullptr)return;

        Destroy(root->lchild);
        Destroy(root->rchild);

        delete root;
    }

    int ExprTree::nodeCount()const{return CountNodes(root_);}

    ExprTree ExprTree::BuildTree(const token::Token arr[]){
        constexpr int StackCap = 256;
        constexpr int MaxTokens = 256;

        Node* val[StackCap] = {};
        int Depth[StackCap] = {};
        int vtop = 0;

        opEntry OPs[StackCap];
        int otop = 0;

        int NodeIndex = 0;
        bool now = true;

        try{
            auto applyTop = [&]{
                if(otop <= 0){
                    throw Errors::ParseError("缺少运算符" , 0);
                }

                const opEntry current = OPs[--otop];

                if(current.flag){
                    if(vtop < 1){
                        throw Errors::ParseError("一元负号缺少操作数" , current.index);
                    }

                    const int d = 1 + Depth[vtop - 1];
                    if(d > MaxTokens){
                        throw Errors::ParseError("表达式嵌套过深" , current.index);
                    }

                    Node* child = val[vtop - 1];
                    Node* p = new Node(false , current.op , nullptr , child , ++NodeIndex);

                    vtop--;
                    val[vtop] = p;
                    Depth[vtop] = d;
                    vtop++;
                }
                else{
                    if(vtop < 2){
                        throw Errors::ParseError("二元运算符缺少操作数" , current.index);
                    }

                    const int dl = Depth[vtop - 2];
                    const int dr = Depth[vtop - 1];
                    const int d = 1 + (dl > dr ? dl : dr);

                    if(d > MaxTokens){
                        throw Errors::ParseError("表达式嵌套过深" , current.index);
                    }

                    Node* Left = val[vtop - 2];
                    Node* Right = val[vtop - 1];
                    Node* p = new Node(false , current.op , Left , Right , ++NodeIndex);

                    vtop -= 2;
                    val[vtop] = p;
                    Depth[vtop] = d;
                    vtop++;
                }
            };

            bool end = false;

            for(int ti = 0;ti < MaxTokens; ti++){
                const token::Token& t = arr[ti];

                if(t.type == token::tokentype::NUM){
                    if(now == false){
                        throw Errors::ParseError("缺少运算符" , t.pos);
                    }
                    if(vtop == StackCap){
                        throw Errors::ParseError("表达式过长" , t.pos);
                    }

                    Num::Number number = Num::Number::parse(t.text , t.textlen);

                    Node* p = new Node(true , '\0' , nullptr , nullptr , ++NodeIndex);
                    p->value = number;

                    val[vtop] = p;
                    Depth[vtop] = 1;
                    vtop++;
                    now = false;
                }
                else if(t.type == token::tokentype::OP){
                    if(now){
                        if(t.op != '-'){
                            throw Errors::ParseError("此处需要数字、左括号或一元负号" , t.pos);
                        }
                        if(otop >= StackCap){
                            throw Errors::ParseError("表达式过长" , t.pos);
                        }

                        OPs[otop++] = opEntry{' ' , t.pos , true};
                    }
                    else{
                        const int CurPre = Precedence(t.op);
                        const bool rightAssoc = {t.op == '^'};

                        while(otop > 0 && OPs[otop - 1].op != '('){
                            const opEntry& top = OPs[otop - 1];
                            const int topPre = top.flag ? 3 : Precedence(top.op);

                            if(topPre > CurPre || (!rightAssoc && topPre == CurPre)){applyTop();}
                            else break;
                        }

                        if(otop >= StackCap){
                            throw Errors::ParseError("表达式过长" , t.pos);
                        }

                        OPs[otop++] = opEntry{t.op , t.pos , false};
                        now = true;
                    }
                }
                else if(t.type == token::tokentype::LPAREN){
                    if(now == false){
                        throw Errors::ParseError("左括号前缺少运算符" , t.pos);
                    }
                    if(otop >= StackCap){
                        throw Errors::ParseError("表达式过长" , t.pos);
                    }

                    OPs[otop++] = opEntry{'(' , t.pos , false};
                    now = true;
                }
                else if(t.type == token::tokentype::RPAREN){
                    if(now){
                        throw Errors::ParseError("括号内缺少操作数" , t.pos);
                    }

                    while(otop > 0 && OPs[otop - 1].op != '('){
                        applyTop();
                    }
                    if(otop == 0){
                        throw Errors::ParseError("右括号没有匹配的左括号" , t.pos);
                    }

                    otop--;
                    now = false;
                }
                else if(t.type == token::tokentype::END){
                    if(now){
                        throw Errors::ParseError("表达式不完整" , t.pos);
                    }
                    end = true;
                    break;
                }
                else throw Errors::ParseError("无法识别token" , t.pos);
            }

            if(end == false)throw Errors::ParseError("表达式过长或缺少结束标记" , 0);

            while(otop > 0){
                if(OPs[otop - 1].op == '('){
                    throw Errors::ParseError("括号不匹配" , OPs[otop - 1].index);
                }
                applyTop();
            }

            if(vtop != 1)throw Errors::ParseError("表达式无效" , 0);

            ExprTree tree;
            tree.root_ = val[0];
            val[0] = nullptr;
            return tree;
        }
        catch(...){
            for(int i = 0; i < vtop;i++)Destroy(val[i]);
            throw;
        }
    }


    Num::Number ExprTree::Calcu() {
        if(root_ == nullptr){
            throw Errors::EvalError("空树" , -1);
        }

        constexpr int MAXM = 1024;
        const Node* post[MAXM];
        int posti = 0;

        Node* Stack[MAXM];
        int stop = 0;

        Stack[stop++] = root_;
        root_ ->visited = false;

        while(stop > 0){
            Node* p = Stack[--stop];
            if(p == nullptr)continue;

            if(p->visited || p->leaf){
                if(posti >= MAXM){
                    throw Errors::EvalError("表达式过大" , -1);
                }
                post[posti++] = p;
            }
            else{
                if(stop + 3 > MAXM){
                    throw Errors::EvalError("表达式嵌套过深" , -1);
                }
                Stack[stop++] = p;
                p->visited = true;
                Stack[stop++] = p->rchild;
                if(p->rchild)p->rchild->visited = false;
                Stack[stop++] = p->lchild;
                if(p->lchild)p->lchild->visited = false;
            }
        }

        Num::Number val[MAXM];
        int vtop = 0;

        for(int i = 0;i < posti;i++){
            const Node* current = post[i];

            if(current->leaf)val[vtop++] = current->value;
            else if(current->lchild == nullptr)val[vtop - 1] = -val[vtop - 1];
            else{
                const Num::Number L = val[vtop - 2];
                const Num::Number R = val[vtop - 1];
                vtop -= 2;

                switch(current->op){
                    case '+': val[vtop++] = L + R; break;
                    case '-': val[vtop++] = L - R; break;
                    case '*': val[vtop++] = L * R; break;
                    case '/': val[vtop++] = L / R; break;
                    case '^': val[vtop++] = Power(L , R , current->index); break;
                    case '%': val[vtop++] = Mod(L , R , current->index); break;
                    default:
                        throw Errors::EvalError("未知运算符" , current->index);
                }
            }
        }

        return val[0];
    }

    bool ExprTree::equalTree(const ExprTree& other) const {
        if (root_ == nullptr && other.root_ == nullptr)return true;
        if (root_ == nullptr || other.root_ == nullptr)return false;

        struct Pair {
            const Node* a;
            const Node* b;
        };
        constexpr int MAXM = 256;

        Pair stack[MAXM + 2];
        int sp = 0;

        stack[sp++] = {root_, other.root_};

        while (sp > 0) {
            Pair p = stack[--sp];
            const Node* a = p.a;
            const Node* b = p.b;

            if (a == nullptr && b == nullptr)continue;

            if (a == nullptr || b == nullptr)return false;

            if (a->leaf != b->leaf)return false;

            if (a->leaf) {
                if (!(a->value == b->value)) return false;
                continue;
            }

            if (a->op != b->op)return false;

            if (sp + 2 > MAXM + 2){
                throw Errors::EvalError("表达式树过深", -1);
            }

            stack[sp++] = {a->lchild, b->lchild};
            stack[sp++] = {a->rchild, b->rchild};
        }

        return true;
    }
}

