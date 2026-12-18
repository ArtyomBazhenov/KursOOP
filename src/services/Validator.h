#pragma once
#include <string>

class Validator {
public:
    static std::string trim(const std::string& s);
    static bool checkPhone(const std::string& phone);
    static std::string formatPhone(const std::string& phone);
};