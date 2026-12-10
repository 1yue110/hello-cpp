#pragma once

#include<stdexcept>
#include<string>

namespace Errors{
    
    class Error : public std::runtime_error{
        public:
            Error(const std::string& msg , int pos)
                :std::runtime_error(msg) , pos_(pos){}

            int pos() const noexcept {return pos_;}

            virtual const char* kind() const noexcept{
                return "错误";
            }
        private:
            int pos_;
    };

    class ParseError : public Error{
        public:
            ParseError(const std::string& msg , int pos)
                :Error(msg , pos){}
            
            const char* kind() const noexcept override{
                return "语法错误";
            }
    };

    class EvalError : public Error{
        public:
            EvalError(const std::string& msg , int pos)
                :Error(msg , pos){}

            const char* kind() const noexcept override{
                return "求值错误";
            }
    };

}