// 总装 / 主程序 —— 成员 A 负责。
//
// 控制台入口：三种输入（手动 / 文件 / 随机）+ 统一错误出口 + 结果/后序/树形显示。
// 核心不依赖界面；所有 Errors::Error 在 evaluate() 中统一 catch。
// 本文件不引入 STL 容器，只用 <cstdio> 输出。
#include<iostream>
#include "error.h"
#include "expr_tree.h"
#include "input.h"
#include "number.h"
#include "token.h"

#include <cstdio>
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

    void printPost(const MyTree::ExprTree::Node* root){
        if(root == nullptr)return;
        printPost(root->lchild);
        printPost(root->rchild);

        if(root->leaf){
            char* s = root->value.toString();
            std::cout<<s;
            delete[] s;
        }
        else std::cout<<root->op;
    }

    void printIndented(const MyTree::ExprTree::Node* root , int depth){
        if(root == nullptr)return;
        for(int i = 0;i < depth;i++)std::cout<<' ';
        if(root->leaf){
            char* s = root->value.toString();
            std::cout<<s<<std::endl;
            delete[] s;
        }
        else std::cout<<root->op;
        printIndented(root->lchild , depth + 1);
        printIndented(root->rchild , depth + 1);
    }

    void Evalulate(const char* expr , int len){
        try{
            token::Token tokens[256];
            token::tokenize(expr , len , tokens , 256);

            MyTree::ExprTree tree = MyTree::ExprTree::BuildTree(tokens);
            Num::Number value = tree.Calcu();

            char* s = value.toString();
            std::cout<<s<<std::endl;
            delete[] s;

            std::cout<<"后序序列: ";
            printPost(tree.root());
            std::cout<<std::endl;

            std::cout<<"树形:"<<std::endl;
            printIndented(tree.root() , 0);
        }
        catch(const Errors::Error& e){
            reportErrors(expr , len , e);
        }
        catch(...){
            std::cout<<"未知错误"<<std::endl;
        }
    }
}

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出用 UTF-8，和源文件编码一致
    SetConsoleCP(CP_UTF8);         // 输入也用 UTF-8
#endif
    input::setrandomseed(static_cast<unsigned int>(std::time(nullptr)));
    input::setrandomcount(100000);

    char menu[32];

    while(1){
        std::cout<<std::endl<<"=== 复数计算器 ==="<<std::endl
            <<"1. 手动输入"<<std::endl
            <<"2. 文件输入"<<std::endl
            <<"3. 随即输入"<<std::endl
            <<"0. 退出"<<std::endl
            <<"请选择: ";
        
            int n = input::nextlinestdin(menu , static_cast<int>(sizeof(menu)));
            if (n < 0)break;
            if(n == 0)continue;

            const char choice = menu[0];
            if(choice == '0')break;

            char expr[256];
            int len = 0;

            switch(choice){
                case '1':{
                    std::cout<<"请输入表达式: ";
                    len = input::nextlinestdin(expr , static_cast<int>(sizeof(expr)));
                    if(len < 0)break;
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
                        std::cout<<"无法打开文件: "<<path;
                        continue;
                    }
                    while(1){
                        len = input::nextlinefile(f , expr , static_cast<int>(sizeof(expr)));
                        if(len < 0)break;
                        if(len == 0)continue;
                        std::printf("> %.*s\n" , len , expr);
                        Evalulate(expr , len);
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
                }break;
                default:{
                    std::cout<<"无效选择"<<std::endl;
                    continue;
                }  
            }
            if(choice != '2' && len >= 0)Evalulate(expr , len);
    }
    return 0;    
}