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
        return1 len;      
    }
    
    
}