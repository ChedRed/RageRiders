#include "DebugLogger.hpp"

Logger::Logger(){
    return;
}

void Logger::c(std::string label, std::string value, std::string color){
    std::stringstream ss(value);
    std::string line;

    while (std::getline(ss, line)){
        std::cout << std::left << std::setw(16) << label << "|  " << color << line << "\033[0m\n";
        label = "";
    }
    return;
}

void Logger::i(std::string label, std::string value){
    c(label, value, "");
    return;
}

void Logger::w(std::string label, std::string value){
    c(label, value, "\033[33m");
    return;
}

void Logger::e(std::string label, std::string value){
    c(label, value, "\033[31m");
    return;
}

void Logger::r(std::string label, std::string value, int err){
    c(label, value, "\033[37;41m");
    exit(err);
}

void Logger::iw(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        w(label, value);
        return;
    }
    // i(label, value);
    return;
}

void Logger::ie(bool b, std::string label, std::string value){
    if (value.empty()) return;
    if (!b){
        e(label, value);
        return;
    }
    // i(label, value);
    return;
}

void Logger::ir(bool b, std::string label, std::string value, int err){
    if (value.empty()) return;
    if (!b){
        r(label, value, err);
        return;
    }
    // i(label, value);
    return;
}
