#include "token.h"
#include "error.h"

namespace token 
{
    static bool isspace(char c)             //判断空格
    {
        return c==' '||c=='\t'||c=='\n'||c=='\r';
    }
    
    static bool isdigit(char c)             //判断数字
    {
        return c>='0' && c<='9';
    }

    int tokenize(const char* buf,int len,Token* out,int max)
    {
        int i=0;   //buf下标
        int n=0;   //out下标
        while (i<len)
        {
            if(n>=max)
            {
                throw Errors::ParseError("token缓冲不够",i);
            }

            char c=buf[i];
            if(isspace(c))      //空格跳过
            {
                i++;
                continue;
            }

            if(c=='(')          //左括号
            {
                out[n]=Token{};
                out[n].type=tokentype::LPAREN;
                out[n].pos=i;
                n++;
                i++;
                continue;
            }
            if(c==')')          //右括号
            {
                out[n]=Token{};
                out[n].type=tokentype::RPAREN;
                out[n].pos=i;
                n++;
                i++;
                continue;
            }
            if(isOpChar(c))     //运算符
            {
                out[n]=Token{};
                out[n].type=tokentype::OP;
                out[n].pos=i;
                out[n].op=c;
                n++;
                i++;
                continue;
            }

            if(isdigit(c)||c=='i')   //数字或虚部  4 i  4i
            {
                int start=i;                            //记录起始位置
                if(isdigit(c))                          //先从数字开始识别
                {
                    while(i<len&&(isdigit(buf[i])))     //记录整个数字部分
                    {
                    i++;
                    }
                    if(i<len&&buf[i]=='i')                     ////如果有i就继续记录
                    {                   
                        i++;
                    }
                }else                                   //只有i
                { 
                    i++;
                }
                out[n]=Token{};
                out[n].type=tokentype::NUM;
                out[n].pos=start;
                out[n].text=buf+start;                  //指针用位置记录
                out[n].textlen=i-start;
                n++;
                continue;

            }
            throw Errors::ParseError("非法字符",i);            //剩下的无法识别的非法字符字符
        }
        if(n>=max)                                      //最后检验并添加end
        {
            throw Errors::ParseError("token缓冲不够",i);
        }
        out[n]=Token{};
        out[n].type=tokentype::END;
        out[n].pos=len;
        n++;
        return n;
    }
}