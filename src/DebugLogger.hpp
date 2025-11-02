#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>

class Logger{
    public:
    Logger();
    void i(std::string label, std::string values);
    void w(std::string label, std::string values);
    void e(std::string label, std::string values);
    void r(std::string label, std::string values, int err);
    void iw(bool b, std::string label, std::string values);
    void ie(bool b, std::string label, std::string values);
    void ir(bool b, std::string label, std::string values, int err);
    private:
    void c(std::string label, std::string values, std::string color);
};
