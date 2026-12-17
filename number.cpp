#include "number.h"

#include "error.h"
#include "stdio.h"

namespace Num {

using Errors::EvalError;
using Errors::ParseError;

Number Number::fromInt(double v) {
    Number n;
    n.isS_=true;
    n.isSD_ = false;
    n.isXD_ =false;
    n.s_ = v;
    return n;
}

 Number Number::parse(const char* text, int textlen)
  {
    char d=text[0];
    int ss_=0,y,xx_=0,ws=1,wx=1,ti=0;
    bool isInt=true;
    if(textlen==0||textlen==1)throw ParseError(text,0);
    else 
    {
    if(text[0]=='-')ws=-1;
    else ws=1;
    for(int i=(text[0]=='-'?1:0);i<textlen-1;i++)
    {
        if(isNum(text[i])){ss_=ss_*10+text[i]-'0';}
        else
        {
            if(!isFu(text[i]))throw ParseError(text,i);
            else
            {
                isInt=false;
                if(text[i]=='+'||text[i]=='-')
                {
                    ti=i+1;
                    wx=(text[i]=='+'?1:-1);
                    break;
                }
                else {xx_=(ss_==0?1:ss_);ss_=0;}
            }
        }
    }
    if(isInt);
    else
    {
        for(int i=ti;i<textlen-1;i++)
        if(isNum(text[i])){xx_=xx_*10+text[i]-'0';}
        else
        {
            if(!isFu(text[i]))throw ParseError(text,0);
        }
    }
    Number k(isInt,false,false,ss_*ws,xx_*wx);
    return k;
    }   
  }

bool Number::isNum(char c)
{
    bool isNum_=true;
    for(int i=0;i<10;i++)
    {
        if(c!=i+'0')isNum_=false;
        else {isNum_=true;break;};
    }
    return isNum_;
} 

bool Number::isFu(char c)
{
    return (c=='+'||c=='-'||c=='i');
}

void Number::Checkadd(double n,double m)
{
    if(n>0&&m>LLONG_MAX-n||n<0&&m<LLONG_MIN-n)throw("数据溢出",-1);
}

void Number::Checksub(double n,double m)
{
    if(n<0&&m>LLONG_MAX+n||n>0&&m<LLONG_MIN+n)throw("数据溢出",-1);
}

bool Number::isReal() const { return isS_; }

bool Number::isSDouble() const { return isSD_;}

bool   Number::isXDouble() const { return isXD_;}

bool Number::isZero() const {   
    return s_==0&&x_==0;
}

double Number::real() const { return s_; }

double Number::imag() const { return x_; }

char* Number::toString() const {
    long long sn=0,xn=0,ss_,xx_;
    char *k,*c,*f;
    if(isS_){    //这是实数情况
        if(s_==0){k=new char[2];k[0]='0';k[1]='\0';}
        else
        {
            ss_=s_>=0?s_:-s_;
        while(ss_!=0)
        {
            ss_/=10;
            sn+=1;
        }
        k=new char[sn+1+(s_>=0?0:1)];
        ss_=s_>=0?s_:-s_;
        if(int_<0)k[0]='-';
        for(int i=sn+(s_>=0?0:1);i>0+(s_>=0?0:1);i--){k[i-1]=ss_%10+'0';ss_/=10;}
        k[sn+(s_>=0?0:1)]='\0';
        }
        return k;
    }
    else
    {   //虚数情况
        if(s_==0&&x_!=0)   //实部为0
        {
        xx_=x_>=0?x_:-x_;
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        f=new char[xn+1+(x_>=0?0:1)+1];
        xx_=x_>=0?x_:-x_;
        if(x_<0)f[0]='-';
        for(int i=xn+(x_>=0?0:1);i>0+(x_>=0?0:1);i--){f[i-1]=xx_%10+'0';xx_/=10;}
        f[xn+(x_>=0?0:1)]='i';
        f[xn+(x_>=0?0:1)+1]='\0';
        }
        else        //实部不为0
        {
            ss_=s_>=0?s_:-s_;
        while(ss_!=0)
        {
            ss_/=10;
            sn+=1;
        }
        k=new char[sn+1];
        ss_=s_>=0?s_:-s_;
        for(int i=sn;i>0;i--){k[i-1]=ss_%10+'0';ss_/=10;}
        k[sn]='\0';
        xx_=x_>=0?x_:-x_;
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        c=new char[xn+1];
        xx_=x_>=0?x_:-x_;
        for(int i=xn;i>0;i--){c[i-1]=xx_%10+'0';xx_/=10;}
        c[xn]='\0';
        f=new char[(s_>=0?0:1)+sn+xn+3];
        if(s_<0)f[0]='-';
        for(int i=s_>=0?0:1;i<(s_>=0?0:1)+sn;i++)f[i]=k[i-(s_>=0?0:1)];
        f[(s_>=0?0:1)+sn]=x_>=0?'+':'-';
        for(int i=1;i<=xn;i++)f[(s_>=0?0:1)+sn+i]=c[i-1];
         f[(s_>=0?0:1)+sn+xn+1]='i';
        f[(s_>=0?0:1)+sn+xn+2]='\0';
        }
        return f;
    }
}

Number Number::operator+(const Number& rhs) const {
    Number k;
        k.s_=s_+rhs.s_;
        k.x_=x_+rhs.x_;
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}
    if(k.s_-k.s_/1!=0.0)k.isSD_=true;else k.isSD_= false;
    if(k.x_-k.x_/1!=0.0)k.isXD_=true;else k.isXD_= false;
    return k;
}

Number Number::operator-(const Number& rhs) const {
   Number k;
        k.s_=s_-rhs.s_;
        k.x_=x_-rhs.x_;
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}
    if(k.s_-k.s_/1!=0.0)k.isSD_=true;else k.isSD_= false;
    if(k.x_-k.x_/1!=0.0)k.isXD_=true;else k.isXD_= false;
    return k;
}

Number Number::operator*(const Number& rhs) const {
   Number k;
        k.s_=s_*rhs.s_-x_*rhs.x_; 
        double ss_=k.s_>=0?k.s_:-k.s_;
        k.s_=((ss_*100)/1+(((int)(ss_*1000)%10)>4?1:0))/100.0;//四舍五入
        k.x_=isS_?0:(x_*rhs.s_)+rhs.isS_?0:(rhs.x_*s_);
        double xx_=k.x_>=0?k.x_:-k.x_;
        k.x_=((xx_*100)/1+(((int)(xx_*1000)%10)>4?1:0))/100.0;   //四舍五入
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}                                     //判断实虚
        if(k.s_-k.s_/1!=0.0)k.isSD_=true;else k.isSD_= false;   //判断小数
        if(k.x_-k.x_/1!=0.0)k.isXD_=true;else k.isXD_= false;   //判断小数
    return k;
}

Number Number::operator/(const Number& rhs) const {
   Number k;
        k.s_=s_*rhs.s_+x_*rhs.x_;
        k.s_=k.s_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        double ss_=k.s_>=0?k.s_:-k.s_;
        k.s_=((ss_*100)/1+(((int)(ss_*1000)%10)>4?1:0))/100.0;
        k.x_=x_*rhs.s_-s_*rhs.x_;
        k.x_=k.x_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        double xx_=k.x_>=0?k.x_:-k.x_;
        k.x_=((xx_*100)/1+(((int)(xx_*1000)%10)>4?1:0))/100.0; 
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}
        if(k.s_-k.s_/1!=0.0)k.isSD_=true;else k.isSD_= false;   //判断小数
        if(k.x_-k.x_/1!=0.0)k.isXD_=true;else k.isXD_= false;   //判断小数
    return k;
}

Number Number::operator-() const {
    Number k;
    k.s_=-s_;
    k.x_=-x_;
    k.isS_=isS_;
    k.isSD_=isSD_;
    k.isXD_=isXD_;
    return k;
}

bool Number::operator==(const Number& rhs) const {
    bool b1,b2,b3,b4,b5;
    b1=isS_==rhs.isS_;
    b2=isSD_==rhs.isSD_;
    b3=isXD_==rhs.isXD_;
    b4=s_==rhs.s_;
    b5=x_==rhs.x_;
    return b1&&b2&&b3&&b4;
}

} // namespace calc
