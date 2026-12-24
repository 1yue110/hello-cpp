// 总装 / 主程序 —— 成员 A 负责。
//
// 控制台入口：三种输入（手动 / 文件 / 随机）。
// 求值成功：把 计算结果 / 后序 / 中缀 / 树形图 一起画进 SVG，保存并自动用浏览器打开。
// 求值出错：在终端打印错误定位并暂停（按回车继续）。
// 保存路径：选完输入方式后询问，直接回车用默认 tree.svg，也可自行输入。
// 本文件不引入 STL 容器。
#include<iostream>
#include "error.h"
#include "expr_tree.h"
#include "input.h"
#include "render.h"
#include "number.h"
#include "token.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    void addlast(char* buf , int len , int cap){
        if(len >= cap)buf[cap - 1] = '\0';
        else buf[len] = '\0';
    }

    void reportErrors(const char* expr , int len , const Errors::Error& e){
        std::cout<<e.kind()<<":"<<e.what();
        if(e.pos() >= 0)std::cout<<"第"<<e.pos()<<"个字"<<std::endl;

        if(expr == nullptr || len <= 0 || e.pos() <0)return;

        std::printf(" %.*s\n" , len , expr);
        std::cout<<' ';

        int i = 0;
        for(;i < e.pos() && i < len;i++){
            std::printf(expr[i] == '\t' ? "\t" : " ");
        }
        if(i < len)std::cout<<"^";
        std::cout<<std::endl;
    }

    void pause(){
        std::cout<<"（按回车键继续）"<<std::endl;
        int c;
        while((c = std::getchar()) != '\n' && c != EOF){}
    }

    void openWithBrowser(const char* path){
#ifdef _WIN32
        char cmd[600];
        std::snprintf(cmd, sizeof(cmd), "start \"\" \"%s\"", path);
        std::system(cmd);
#else
        (void)path;
#endif
    }

    // 简易字符串缓冲（拼后序 / 中缀用）
    struct StrBuf {
        char* buf; int cap; int len;
        StrBuf(char* b , int c) : buf(b) , cap(c) , len(0){ if(buf && cap > 0)buf[0] = '\0'; }
        void add(const char* s){ if(!buf || cap <= 0)return; while(*s && len < cap - 1)buf[len++] = *s++; buf[len] = '\0'; }
        void addc(char c){ if(!buf || cap <= 0)return; if(len < cap - 1)buf[len++] = c; buf[len] = '\0'; }
    };

    bool isUnaryNode(const MyTree::ExprTree::Node* n){
        return n != nullptr && !n->leaf && n->op == ' ' && n->lchild == nullptr;
    }

    void makePostfix(const MyTree::ExprTree::Node* root , StrBuf& b){
        if(root == nullptr)return;
        makePostfix(root->lchild , b);
        makePostfix(root->rchild , b);
        if(root->leaf){
            char* s = root->value.toString();
            b.add(s);
            delete[] s;
        } else if(isUnaryNode(root)){
            b.addc('-');
        } else {
            b.addc(root->op);
        }
    }

    void makeInfix(const MyTree::ExprTree::Node* root , StrBuf& b){
        if(root == nullptr)return;
        if(root->leaf){
            char* s = root->value.toString();
            b.add(s);
            delete[] s;
            return;
        }
        if(isUnaryNode(root)){
            b.addc('(');
            b.addc('-');
            makeInfix(root->rchild , b);
            b.addc(')');
            return;
        }
        b.addc('(');
        makeInfix(root->lchild , b);
        b.addc(' ');
        b.addc(root->op);
        b.addc(' ');
        makeInfix(root->rchild , b);
        b.addc(')');
    }

    // 求值并展示：成功 → 生成报告 SVG 保存并打开；出错 → 终端打印并暂停。
    void Evaluate(const char* expr , int len , const char* savePath){
        try{
            token::Token tokens[256];
            token::tokenize(expr , len , tokens , 256);

            MyTree::ExprTree tree = MyTree::ExprTree::BuildTree(tokens);
            Num::Number value = tree.Calcu();

            char* rs = value.toString();
            char postfix[2048];
            char infix[2048];
            { StrBuf p(postfix , static_cast<int>(sizeof(postfix))); makePostfix(tree.root() , p); }
            { StrBuf i(infix , static_cast<int>(sizeof(infix)));     makeInfix(tree.root() , i); }

            const int nodes = tree.nodeCount();
            const int cap = nodes * 400 + 2048;
            char* svg = new char[cap];
            Render::toSvgReport(tree , rs , postfix , infix , svg , cap);

            FILE* f = std::fopen(savePath , "w");
            if(f == nullptr){
                delete[] rs;
                delete[] svg;
                std::cout<<"无法打开文件: "<<savePath<<std::endl;
                pause();
                return;
            }
            std::fputs(svg , f);
            std::fclose(f);
            delete[] rs;
            delete[] svg;

            std::cout<<"已保存树形图: "<<savePath<<std::endl;
            openWithBrowser(savePath);
        }
        catch(const Errors::Error& e){
            reportErrors(expr , len , e);
            pause();
        }
        catch(...){
            std::cout<<"未知错误"<<std::endl;
            pause();
        }
    }
}

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    input::setrandomseed(static_cast<unsigned int>(std::time(nullptr)));
    input::setrandomcount(100000);

    char menu[32];
    char savePath[256];

    while(1){
        std::cout<<std::endl<<"=== 复数计算器 ==="<<std::endl
            <<"1. 手动输入"<<std::endl
            <<"2. 文件输入"<<std::endl
            <<"3. 随即输入"<<std::endl
            <<"0. 退出"<<std::endl
            <<"请选择: ";

        int n = input::nextlinestdin(menu , static_cast<int>(sizeof(menu)));
        if(n < 0)break;
        if(n == 0)continue;

        const char choice = menu[0];
        if(choice == '0')break;
        if(choice != '1' && choice != '2' && choice != '3'){
            std::cout<<"无效选择"<<std::endl;
            continue;
        }

        // 选完输入方式后，询问保存路径（回车 = 默认 tree.svg）
        std::cout<<"请输入保存路径（直接回车 = 默认 tree.svg）: ";
        int plen = input::nextlinestdin(savePath , static_cast<int>(sizeof(savePath)));
        if(plen < 0)break;
        if(plen == 0){
            std::snprintf(savePath , sizeof(savePath) , "%s" , "tree.svg");
        } else {
            addlast(savePath , plen , static_cast<int>(sizeof(savePath)));
        }

        char expr[256];
        int len = 0;

        switch(choice){
            case '1':{
                std::cout<<"请输入表达式: ";
                len = input::nextlinestdin(expr , static_cast<int>(sizeof(expr)));
                if(len < 0)break;
                if(len == 0)continue;
                Evaluate(expr , len , savePath);
            }break;
            case '2':{
                char path[256];
                std::cout<<"请输入文件路径: ";
                int pn = input::nextlinestdin(path , static_cast<int>(sizeof(path)));
                if(pn < 0)break;
                if(pn == 0)continue;
                addlast(path , pn , static_cast<int>(sizeof(path)));

                FILE* f = std::fopen(path , "r");
                if(f == nullptr){
                    std::cout<<"无法打开文件: "<<path<<std::endl;
                    pause();
                    continue;
                }
                while(1){
                    len = input::nextlinefile(f , expr , static_cast<int>(sizeof(expr)));
                    if(len < 0)break;
                    if(len == 0)continue;
                    std::printf("> %.*s\n" , len , expr);
                    Evaluate(expr , len , savePath);
                }
                std::fclose(f);
            }break;
            case '3':{
                len = input::nextlinerandom(expr , static_cast<int>(sizeof(expr)));
                if(len < 0){
                    std::cout<<"随即表达式已用完成或生成失败"<<std::endl;
                    continue;
                }
                std::printf("随即表达式: %.*s\n" , len , expr);
                Evaluate(expr , len , savePath);
            }break;
        }
    }
    return 0;
}
