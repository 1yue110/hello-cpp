#pragma once

#include<iostream>
#include<stdexcept>



namespace Errors{

    class Error : public std::runtime_error{
        public:
            Error(const char* msg , int pos) : std::runtime_error(msg) , pos_(pos){}

            int pos() const noexcept{return pos_;}

            virtual const char* kind() const noexcept{return "错误";}

        private:
            int pos_;
    };

    class ParseError : public Error {
        public:
            ParseError(const char* msg, int pos): Error(msg, pos) {}

            const char* kind() const noexcept override {return "语法错误";}
    };

    class EvalError : public Error {
        public:
            EvalError(const char* msg, int pos): Error(msg, pos) {}

            const char* kind() const noexcept override {return "求值错误";}
    };
}