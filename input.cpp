#include "input.h"
#include<cstdlib>

namespace input
{
    static bool isinputok(char* buf,int cap,int len)
    {
        return buf!=nullptr&&len<cap;
    }

    int nextlinestdin(char* buf,int cap)
    {
        if(buf==nullptr||cap<=0)
        {
            return -2;
        }
        int len=0;
        int ch=0;
        while((ch=getchar())!=EOF&&ch!='\n')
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

    static int gcount =0;
    static unsigned int  gseed  =1;
    static bool gseeded=false;
    void setradomseeded(unsigned int seed)
    {
        gseed =seed;
        gseeded =false;
    }
    void setrandomcount(int count)
    {
        gcount =count;
    }
    static bool put(char* buf,int cap,int &len,char c)
    {
        if(len>=cap) 
        {
            return false;
        }
        buf[len]=c;
        len++;
        return true;
    }
    static void gennumber(char* buf,int cap,int&len)
    {
        int v=rand()%100;
        if(v>=10)put(buf,cap,len,'0'+v/10);
        put(buf,cap,len,'0'+v%10);
        if(rand()%3==0)put(buf,cap,len,'i');
    }
    static void genexpr(char* buf,int cap,int& len)
    {
        gennumber(buf,cap,len);
        int terms=1+rand()%3;
        static const char ops[]={'+','-','*','/','%'};
        for(int k=1;k<terms;k++)
        {
            char op=ops[rand()%5];
            put(buf,cap,len,op);
            gennumber(buf,cap,len);
        }
    }
    int nextlinerandom(char* buf,int cap)
    {
        if(buf==nullptr||cap<=0)
        {
            return -2;
        }
        if(gcount<=0)return -1;
        if(!gseeded)
        {
            srand(gseed);
            gseeded=true;
        }
        gcount--;
        int len=0;
        genexpr(buf,cap,len);
        return len;
    }



}