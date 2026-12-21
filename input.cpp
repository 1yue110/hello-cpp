#include "input.h"
#include<cstdlib>

namespace input
{
    static const int MAXDEPTH =2;   //随机生成的括号层数
    int nextlinestdin(char* buf,int cap)
    {
        if(buf==nullptr||cap<=0)
        {
            return -2;              //输入错误
        }
        int len=0;
        int ch=0;
        while((ch=getchar())!=EOF&&ch!='\n')
        {
            if(len<cap)                        //容量足够时记录，超出读但不记录，直到读完
            {
                buf[len]=(char)ch;
                len++;
            }
        }
        if(ch==EOF&&len==0)             //读完
        {
            return -1;
        }
        return len;
    }
    int nextlinefile(FILE* f,char* buf,int cap)
    {
        if(f==nullptr||buf==nullptr||cap<=0)
        {
            return -2;
        }
        int len=0;
        int ch=0;
        while ((ch=fgetc(f))!=EOF&&ch!='\n')
        {
            if(len<cap)
            {
                buf[len]=(char)ch;
                len++;
            }
            
        }
        if(ch==EOF&&len==0)
        {
            return -1;
        } 
        return len;      
    }
                //随机生成器的状态（main里设置）
    static int gcount =0;           //还有几行需要生成，每nextline就减一
    static unsigned int  gseed  =1;    //种子
    static bool gseeded=false;      //是否已srand过
    void setrandomseed(unsigned int seed)   //main用来设置种子
    {
        gseed =seed;
        gseeded =false;
    }
    void setrandomcount(int count)//mian用来设置行数
    {
        gcount =count;
    }
    static bool put(char* buf,int cap,int &len,char c)//把一个字符检验并put进buf
    {
        if(len>=cap) 
        {
            return false;
        }
        buf[len]=c;
        len++;
        return true;
    }
    static void gennumber(char* buf,int cap,int&len)    //随机生成一个数字
    {
        int v=rand()%100;                               //2位数
        if(v>=10)put(buf,cap,len,'0'+v/10);
        put(buf,cap,len,'0'+v%10);
        if(rand()%3==0)put(buf,cap,len,'i');            //有三分之一概率在数后生成一个i
    }
    static void genexpr(char *buf,int cap,int&len,int depth);   //前置声明
    static void genfactor(char* buf,int cap,int& len,int depth) //用来生成一个（）单元
    {
        if(depth>0&&rand()%3==0)//三分之一该率加括号
        {
            put(buf,cap,len,'(');//产生一对括号并填充
            genexpr(buf,cap,len,depth-1);
            put(buf,cap,len,')');
        }
        else
        {
            gennumber(buf,cap,len); //没有括号就只生成数字
        }
    }
    static void genexpr(char* buf,int cap,int& len,int depth)
    {
        genfactor(buf,cap,len,depth);//先生成一个括号单元
        int terms=0+rand()%3;       //后接0-2次符号运算
        static const char ops[]={'+','-','*','/','%'};
        for(int k=0;k<terms;k++)
        {
            char op=ops[rand()%5];  //随机生成一个运算符并加入
            put(buf,cap,len,op);
            genfactor(buf,cap,len,depth);//紧接着添加下一个括号单元
        }
    }
    int nextlinerandom(char* buf,int cap)
    {
        if(buf==nullptr||cap<=0)
        {
            return -2;
        }
        if(gcount<=0)return -1;
        if(!gseeded)//设置种子，就一次
        {
            srand(gseed);
            gseeded=true;
        }
        int len=0;
        genexpr(buf,cap,len,MAXDEPTH);
        return len;
    }
}