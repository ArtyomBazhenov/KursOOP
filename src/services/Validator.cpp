#include "Validator.h"
#include <cctype>
#include <regex>

std::string Validator::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool Validator::checkPhone(const std::string& phone) {
    std::regex pattern(R"(^(\+7|8)(\(\d{3}\)|\d{3})(\d{7}|\d{3}-\d{2}-\d{2})$)");
    return std::regex_match(trim(phone), pattern);
}

std::string Validator::formatPhone(const std::string& phone) {
    std::string digits;
    for  (char ch : phone) {
         if (std::isdigit(static_cast<unsigned char>(ch))) {
            digits.push_back(ch);
         }
    }
    if (digits.size() == 11 && (digits[0] == '7' || digits[0] == '8')) {
        return "+7" + digits.substr(1);
    }
    return "";
}