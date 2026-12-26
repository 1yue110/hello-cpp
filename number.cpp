#include "number.h"
#include "error.h"
#include "stdio.h"
#include "cmath"
#include "cstring"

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
    long long ss_=0,xx_=0;
    bool hi=false,xhc=false;
    //ws与wx判断字符串表示数字的实部虚部的正负
    //hi表示i已经出现了,数组应该终结，如果后续出现了字符，表明这是非法字符串
    //xhc用于应对3+0i或者0i这类的情况
    //词法层恒把 '-' 切成一元负号 OP，parse 只收无符号原子；
    //若直接传入 "-4i"，从 0 开始扫描会抛 ParseError，而不是静默丢掉负号得到错误值
    bool isInt=true;
    if(textlen==0)throw ParseError(text,0);
    else 
    {
    for(int i=0;i<textlen;i++)
    {
        if(isNum(text[i])&&!hi){ss_=ss_*10+text[i]-'0';if(ss_>=9007199254740992LL)throw ParseError("数字过大（整数溢出）",i);xhc=true;}//判断是否为数字
        else
        {
            if(!isFu(text[i])&&!hi)throw ParseError(text,i);//判断是否为虚部符号
            else
            {
                isInt=false;
                    if(!hi){xx_=(ss_==0?(xhc==false?1:0):ss_);ss_=0;hi=true;continue;}
                    else throw ParseError(text,0);
            }
        }
    }
    }   
    // "0i"/"00i" 这类写法数值为 0，本质就是实数 0：归一化为实数整数 0。
    // 否则得到 (s_=0, x_=0, isS_=false) 的矛盾状态，toString 会误输出 "+i"，
    // 且 isZero()==true 却 isReal()==false、isInt()==false。
    if(ss_==0 && xx_==0)isInt=true;
    Number k(isInt,false,false,ss_,xx_);
    return k;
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
    return (c=='i');
}

bool Number::isInt() const
{
    return !isSD_&&!isXD_&&isS_;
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
    // 虚部为 0 时一律按实数输出（"0i" 整体为 0；也防御任何 isS_ 与 x_ 不一致的状态，
    // 避免落入虚数分支后对 x_==0 输出 "+i" 之类的乱码）
    const bool realOnly = isS_ || x_ == 0;
    // 超出 double 精确整数范围（2^53）时用科学计数法，避免 llround 溢出产生乱码
    if(std::fabs(s_) >= 9007199254740992.0 || std::fabs(x_) >= 9007199254740992.0){
        char buf[96];
        if(realOnly)std::snprintf(buf,sizeof(buf),"%.10g",s_);
        else if(s_==0.0)std::snprintf(buf,sizeof(buf),"%.10gi",x_);
        else std::snprintf(buf,sizeof(buf),"%.10g%+.10gi",s_,x_);
        char* out=new char[std::strlen(buf)+1];
        std::strcpy(out,buf);
        return out;
    }
    if(realOnly){    //这是实数情况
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
        if(ss_<100.0&&isSD_){sn=4;s0=true;}//如果绝对值小于1的小数，数组包含小数点前面的0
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
        //虚部恰为 ±1 时输出 i / -i（而不是 1i / -1i）
        if(!isXD_ && std::fabs(x_) == 1.0)
        {
            f = new char[3];
            int p = 0;
            if(x_ < 0)f[p++] = '-';
            f[p++] = 'i';
            f[p] = '\0';
            return f;
        }
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        //包含虚部各位数字
        if(isXD_)xn+=1;//包含小数点
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));
        if(xx_<100.0&&isXD_){xn=4;x0=true;}//如果虚部为绝对值小于1的小数，数组包含小数点前面的0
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
        if(ss_<100.0&&isSD_){sn=4;s0=true;}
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
        while(xx_!=0)
        {
            xx_/=10;
            xn+=1;
        }
        xx_ = (long long)std::llround(std::fabs(x_) * (isXD_ ? 100.0 : 1.0));   // xx_ 已被 while 除成 0，重新取回再判断
        if(isXD_&&xx_<100){xn=4;x0=true;}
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
    k.isSD_ = (k.s_ != std::floor(k.s_));
    k.isXD_ = (k.x_ != std::floor(k.x_));
    return k;
}

Number Number::operator-(const Number& rhs) const {
   Number k;
        k.s_=s_-rhs.s_;
        k.x_=x_-rhs.x_;
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}
    k.isSD_ = (k.s_ != std::floor(k.s_));
    k.isXD_ = (k.x_ != std::floor(k.x_));
    return k;
}

Number Number::operator*(const Number& rhs) const {
   Number k;
        k.s_=s_*rhs.s_-x_*rhs.x_; 
        k.x_=x_*rhs.s_+rhs.x_*s_;
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}                                     //判断实虚
        k.isSD_ = (k.s_ != std::floor(k.s_));   //判断小数
        k.isXD_ = (k.x_ != std::floor(k.x_));   //判断小数
    return k;
}

Number Number::operator/(const Number& rhs) const {
   Number k;
        if((rhs.s_*rhs.s_+rhs.x_*rhs.x_)==0.0)throw EvalError("错误：除数为0", 0);
        k.s_=s_*rhs.s_+x_*rhs.x_;
        k.s_=k.s_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        k.x_=x_*rhs.s_-s_*rhs.x_;
        k.x_=k.x_/(rhs.s_*rhs.s_+rhs.x_*rhs.x_);
        if(k.x_!=0)k.isS_=false;
        else {k.isS_=true;}
        k.isSD_ = (k.s_ != std::floor(k.s_));   //判断小数
        k.isXD_ = (k.x_ != std::floor(k.x_));   //判断小数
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

Number Number::Power(const Number& base, const Number& exp, int pos) {
    if(!exp.isInt()){
        throw Errors::EvalError("乘方指数必须是整数" , pos);
    }
    // 超出 double 精确整数范围(2^53)时 static_cast<long long> 是未定义行为
    // （如 2^26*2^27*10000 会被转成 LLONG_MIN，误报"暂不支持负指数"）
    if(std::fabs(exp.real()) >= 9007199254740992.0){
        throw Errors::EvalError("乘方指数过大" , pos);
    }
    long long e = static_cast<long long>(exp.real());
    if(e < 0){
        throw Errors::EvalError("暂不支持负指数" , pos);
    }
    Number result = Number::fromInt(1);
    Number b = base;
    while(e > 0){
        if(e & 1) result = result * b;
        b = b * b;
        e >>= 1;
    }
    // 溢出检查必须同时覆盖实部与虚部：纯虚数基数的奇次幂实部恒为 0，
    // 只查 s_ 会漏检（如 (2i)^53）；并检查中间平方溢出产生的 inf/NaN，
    // 否则 llround(NaN) 会让 toString 输出乱码
    if(!std::isfinite(result.s_) || !std::isfinite(result.x_) ||
       std::fabs(result.s_) >= 9007199254740992.0 ||
       std::fabs(result.x_) >= 9007199254740992.0){
        throw Errors::EvalError("整数溢出", pos);
    }
    return result;
}

Number Number::Mod(const Number& a, const Number& b, int pos) {
    if(!a.isInt() || !b.isInt()){
        throw Errors::EvalError("取余只支持整数" , pos);
    }
    if(b.isZero()){
        throw Errors::EvalError("取余除数为零" , pos);
    }
    // 超出 double 精确整数范围(2^53)时 static_cast<long long> 是未定义行为：
    // 2^26*2^27*10000%3 会得到 -2 之类的错误结果而不是报错
    if(std::fabs(a.real()) >= 9007199254740992.0 || std::fabs(b.real()) >= 9007199254740992.0){
        throw Errors::EvalError("取余数值过大" , pos);
    }
    return Number::fromInt(static_cast<long long>(a.real()) % static_cast<long long>(b.real()));
}

} // namespace calc
