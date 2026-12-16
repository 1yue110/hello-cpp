#pragma once
#include<cstdio>
//输入层 
//1.三种来源：人工（stdin），文件（FILE*），随机生成
//  对外各提供一个函数，统一返回该行的长度；
//2，返回>=0：这行有效，值为长度（空行为0也有效）；
//   返回-1：输入结束；
//   返回-2：输入错误
//3. \n不存进buf，读到它就停
//4，超长行存满cap就停，剩余字符读出然后丢弃不带到下一行
//5，随机生成的种子行数由mian设置
namespace input
{
    int nextlinestdin(char* buf,int cap);           //人工输入 读一行到buf，返回长度 

    int nextlinefile(FILE* f,char* buf,int cap);    //从打开的文件读一行到buf，返回长度

    int nextlinerandom(char* buf,int cap);          //随机生成一行到buf，返回长度

    void setrandomseed(unsigned int seed);          //种子和要生成的行数（main调用）
    void setrandomcount(int count);
}