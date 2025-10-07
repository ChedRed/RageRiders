#include "DebugLogger.h"

Logger::Logger(){
    return;
}

void Logger::i(const char * label, const char * value){
    std::cout << std::left << std::setw(16) << label << "|  " << value << std::endl;
    return;
}

void Logger::w(const char * label, const char * value){
    std::cout << std::left << std::setw(16) << label << "|  " << "\033[33m" << value << "\033[0m\n";
    return;
}

void Logger::e(const char * label, const char * value){
    std::cout << std::left << std::setw(16) << label << "|  " << "\033[31m" << value << "\033[0m\n";
    return;
}

void Logger::f(const char * label, const char * value){
    std::cout << std::left << std::setw(16) << label << "|  " << "\033[37;41m" << value << "\033[0m\n";
    return;
}
