#pragma once
#include <string>
#include <iostream>

namespace MiniLang {

class ErrorHandler {
public:
    static bool hadError;
    static void error(int line, const std::string& message) {
        report(line, "", message);
    }
    static void report(int line, const std::string& where, const std::string& message) {
        std::cerr << "[line " << line << "] Error" << where << ": " << message << std::endl;
        hadError = true;
    }
};

} // namespace MiniLang
