#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>

class Loggerz{
    public:
    Loggerz();
    void i(std::string label, std::string values);
    void d(std::string label, std::string values);
    void w(std::string label, std::string values);
    void e(std::string label, std::string values);
    void r(std::string label, std::string values, int err);
    void bi(bool b, std::string label, std::string values);
    void bd(bool b, std::string label, std::string values);
    void bw(bool b, std::string label, std::string values);
    void be(bool b, std::string label, std::string values);
    void br(bool b, std::string label, std::string values, int err);
    private:
    void c(std::string label, std::string values, std::string color);
};

inline Loggerz::Loggerz(){
    return;
}

inline void Loggerz::c(std::string label, std::string value, std::string color){
    std::stringstream ss(value);
    std::string line;

    while (std::getline(ss, line)){
        std::cout << std::left << std::setw(16) << label << "|  " << color << line << "\033[0m\n";
        label = "";
    }
    return;
}

inline void Loggerz::i(std::string label, std::string value){
    c(label, value, "");
    return;
}

inline void Loggerz::d(std::string label, std::string value){
    c(label, value, "\033[34m");
    return;
}

inline void Loggerz::w(std::string label, std::string value){
    c(label, value, "\033[33m");
    return;
}

inline void Loggerz::e(std::string label, std::string value){
    c(label, value, "\033[31m");
    return;
}

inline void Loggerz::r(std::string label, std::string value, int err){
    c(label, value, "\033[37;41m");
    exit(err);
}

inline void Loggerz::bi(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        i(label, value);
        return;
    }
    // i(label, value);
    return;
}

inline void Loggerz::bd(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        d(label, value);
        return;
    }
    // i(label, value);
    return;
}

inline void Loggerz::bw(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        w(label, value);
        return;
    }
    // i(label, value);
    return;
}

inline void Loggerz::be(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        e(label, value);
        return;
    }
    // i(label, value);
    return;
}

inline void Loggerz::br(bool b, std::string label, std::string value, int err){
    if (value.empty()) return;
    if (!b){
        r(label, value, err);
        return;
    }
    // i(label, value);
    return;
}
