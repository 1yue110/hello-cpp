#include "number.h"

#include "error.h"
#include "stdio.h"
#include "cmath"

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
  {//注：textlen是指字符串中间的有效数字，不包含'\0'
    char d=text[0];
    int ss_=0,y,xx_=0,ws=1,wx=1,ti=0;
    bool hi=false,xhc=false;
    //ws与wx判断字符串表示数字的实部虚部的正负，ti表示是否为复数,并标记实部虚部中间的符号后面一位的位置
    //hi表示i已经出现了,数组应该终结，如果后续出现了字符，表明这是非法字符串
    //xhc用于应对3+0i这类的情况
    bool isInt=true;
    if(textlen==0||textlen==1)throw ParseError(text,0);
    else 
    {
    if(text[0]=='-')ws=-1;
    else ws=1;
    for(int i=(text[0]=='-'?1:0);i<textlen;i++)
    {
        if(isNum(text[i])&&!hi){ss_=ss_*10+text[i]-'0';}//判断是否为数字
        else
        {
            if(!isFu(text[i])&&!hi)throw ParseError(text,i);//判断是否为虚部符号
            else
            {
                isInt=false;
                if((text[i]=='+'||text[i]=='-')&&!hi)
                {
                    ti=i+1;
                    wx=(text[i]=='+'?1:-1);
                    break;
                }
                else 
                {
                    if(!hi){xx_=(ss_==0?1:ss_);ss_=0;wx=ws;ti=-1;hi=true;continue;}
                    else throw ParseError(text,0);
                }
            }
        }
    }
    if(isInt);
    else
    {
        if(ti==-1);
        else
        {for(int i=ti;i<textlen;i++)
        {if(isNum(text[i])&&!hi){xx_=xx_*10+text[i]-'0';xhc=true;}
        else
        {
            if(!isFu(text[i]))throw ParseError(text,0);
            else
            {
                if((text[i]=='i')&&!hi&&xx_==0&&xhc==false){xx_=1;hi=true;continue;}
                else 
                {
                    if((text[i]=='i')&&!hi&&xx_!=0){hi=true;continue;}
                    if((text[i]=='i')&&!hi&&xx_==0&&xhc==true){xx_=0;hi=true;continue;}
                    else throw ParseError(text,0);
                }
            }
        }}}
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
    bool s0=false,x0=false;    
    //sn指实数部分包含的数字的位数加上小数点，xn同理,ss_,xx_分别是对实部与虚部的非负处理
    //s0与x0判断实部与虚部是否为小于1的小数，需要添加0
    char *k,*c,*f;
    if(isS_){    //这是实数情况
        if(s_==0)
        {
            if(!isSD_){k=new char[2];k[0]='0';k[1]='\0';}
            else{k=new char[5];k[0]='0';k[1]='.';k[2]='0';k[3]='0';k[4]='\0';}
        }
        else
        {
            ss_ = (long long)std::llround(std::fabs(s_) * (isSD_ ? 100.0 : 1.0));
            //避免从s_转移到ss_时去除小数部分
        while(ss_!=0)
        {
            ss_/=10;
            sn+=1;
        }
        if(isSD_)sn+=1;
        ss_ = (long long)std::llround(std::fabs(s_) * (isSD_ ? 100.0 : 1.0));
        if(ss_<100.0&&isSD_){sn+=1;s0=true;}//如果绝对值小于1的小数，数组包含小数点前面的0
        k=new char[sn+1+(s_>=0?0:1)];
        if(s_<0)k[0]='-';
        for(int i=sn-1+(s_>=0?0:1);i>=(s_>=0?0:1);i--)          
        //打印从0(或1)到sn-1+(s_>=0?0:1)的部分，即不包含'\0'与开头的-号
        {
            if(s0&&(i==(s_>=0?0:1))){k[i]='0';continue;}
            if(isSD_&&(i==sn+(s_>=0?0:1)-3)){k[i]='.';}
            //打印小数点
            else
            {
                k[i]=ss_%10+'0';
                ss_/=10;
            }
        }
        k[sn+(s_>=0?0:1)]='\0';
        }
        return k;
    }
    else
    {   //虚数情况
        if(s_==0&&x_!=0)   //实部为0
        {
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        //包含虚部各位数字
        if(isXD_)xn+=1;//包含小数点
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
        if(xx_<100.0&&isXD_){xn+=1;x0=true;}//如果虚部为绝对值小于1的小数，数组包含小数点前面的0
        f=new char[xn+2+(x_>=0?0:1)];
        //包含了正负号与i以及'\0'
        if(x_<0)f[0]='-';
        for(int i=xn-1+(x_>=0?0:1);i>=(x_>=0?0:1);i--)
        {
             if(x0&&(i==(x_>=0?0:1))){f[i]='0';continue;}
            if(isXD_&&(i==xn-3+(x_>=0?0:1))){f[i]='.';}
            else
            {
                f[i]=xx_%10+'0';
                xx_/=10;
            }
        }
        f[xn+(x_>=0?0:1)]='i';
        f[xn+(x_>=0?0:1)+1]='\0';
        }
        else        //实部不为0
        {
           ss_ = (long long)std::llround(std::fabs(s_) * (isSD_ ? 100.0 : 1.0));
        while(ss_!=0)
        {
            ss_/=10;
            sn+=1;
        }
        if(isSD_)sn+=1;
        ss_ = (long long)std::llround(std::fabs(s_) * (isSD_ ? 100.0 : 1.0));
        if(ss_<100.0&&isSD_){sn+=1;s0=true;}
        k=new char[sn+1+(s_>=0?0:1)];
        if(s_<0)k[0]='-';
        for(int i=sn-1+(s_>=0?0:1);i>=(s_>=0?0:1);i--)
        {
            if(s0&&(i==(s_>=0?0:1))){k[i]='0';continue;}
            if(isSD_&&(i==sn+(s_>=0?0:1)-3)){k[i]='.';}
            else
            {
                k[i]=ss_%10+'0';
                ss_/=10;
            }
        }
        k[sn+(s_>=0?0:1)]='\0'; 
        //这一部分是把实部的部分输入到数组k里面  
       xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
       if(isXD_)xn+=1;
       if(isXD_&&xx_<100){xn+=1;x0=true;}
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        //xn中间包含了虚部中各位数字与小数点
        c=new char[xn+1];//只包括'\0'
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
        for(int i=xn-1;i>=0;i--)
        {
            if(x0&&i==0){c[i]='0';continue;}
            if(i==xn-3&&isXD_)c[i]='.';
            else{
                c[i]=xx_%10+'0';xx_/=10;}
        }
        c[xn]='\0';
        //把虚数部分输入到数组c中间,加上了'\0'
        f=new char[(s_>=0?0:1)+sn+xn+3];
        //(s_>=0?0:1)代表实部正负号，sn,xn代表实部虚部的各位数以及可能的小数点，3代表实部虚部中间的符号
        //加上i和数组尾部的'\0'
        if(s_<0)f[0]='-';
        for(int i=(s_>=0?0:1);i<(s_>=0?0:1)+sn;i++)f[i]=k[i];
        //把实部数组放到总数组中间，去掉'\0'
        f[(s_>=0?0:1)+sn]=x_>=0?'+':'-';
        //加上实部虚部之间的符号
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
        k.s_=(((ss_*100)/1.0+(((int)(ss_*1000)%10)>4?1:0))/100.0)*(k.s_>=0?1.0:-1.0);
        //实部四舍五入并且把正负号加回
        k.x_=x_*rhs.s_+rhs.x_*s_;
        double xx_=k.x_>=0?k.x_:-k.x_;
        k.x_=(((xx_*100)/1+(((int)(xx_*1000)%10)>4?1:0))/100.0)*(k.x_>=0?1.0:-1.0);   
        //虚部四舍五入并且把正负号加回
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}                                     //判断实虚
        if(k.s_-k.s_/1!=0.0)k.isSD_=true;else k.isSD_= false;   //判断小数
        if(k.x_-k.x_/1!=0.0)k.isXD_=true;else k.isXD_= false;   //判断小数
    return k;
}

Number Number::operator/(const Number& rhs) const {
   Number k;
        if((rhs.s_*rhs.s_+rhs.x_*rhs.x_)==0.0)throw EvalError("错误：除数为0", 0);
        k.s_=s_*rhs.s_+x_*rhs.x_;
        k.s_=k.s_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        double ss_=k.s_>=0?k.s_:-k.s_;
        k.s_=(((ss_*100)/1+(((int)(ss_*1000)%10)>4?1:0))/100.0)*(k.s_>=0?1.0:-1.0);
        k.x_=x_*rhs.s_-s_*rhs.x_;
        k.x_=k.x_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        double xx_=k.x_>=0?k.x_:-k.x_;
        k.x_=(((xx_*100)/1+(((int)(xx_*1000)%10)>4?1:0))/100.0)*(k.x_>=0?1.0:-1.0);  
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
    return b1&&b2&&b3&&b4&&b5;
}

} // namespace calc
