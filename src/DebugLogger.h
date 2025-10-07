#pragma once
#include <iostream>
#include <iomanip>

class Logger{
    public:
    Logger();
    void i(const char * label, const char * values);
    void w(const char * label, const char * values);
    void e(const char * label, const char * values);
    void f(const char * label, const char * values);
};
