#include "Validator.h"
#include <cctype>
#include <regex>
#include <chrono>
#include <ctime>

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
    for (char ch : phone) {
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            digits.push_back(ch);
        }
    }
    if (digits.size() == 11 && (digits[0] == '7' || digits[0] == '8')) {
        return "+7" + digits.substr(1);
    }
    return "";
}

bool Validator::checkName(const std::string& name) {
    std::string s = trim(name);
    if (s.empty()) return false;
    if (s.front() == '-' || s.back() == '-') return false;

    unsigned char first = static_cast<unsigned char>(s.front());
    bool startsWithLetter = (first >= 'A' && first <= 'Z') ||
        (first >= 'a' && first <= 'z') ||
        (first >= 128);
    if (!startsWithLetter) return false;

    for (char c : s) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (uc == ' ' || uc == '-' || (uc >= '0' && uc <= '9')) continue;
        if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z')) continue;
        if (uc >= 128) continue;
        return false;
    }
    return true;
}

bool Validator::checkEmail(const std::string& email) {
    std::string s = trim(email);
    size_t at = s.find('@');
    if (at == std::string::npos) return false;
    if (s.find('@', at + 1) != std::string::npos) return false;

    std::string user = trim(s.substr(0, at));
    std::string domain = trim(s.substr(at + 1));

    if (user.empty() || domain.empty()) return false;

    std::regex pattern("^[A-Za-z0-9]+@[A-Za-z0-9]+(\\.[A-Za-z0-9]+)*$");
    return std::regex_match(user + "@" + domain, pattern);
}

bool Validator::checkDate(int day, int month, int year) {
    if (month < 1 || month > 12) return false;
    if (day < 1) return false;

    int maxDays = daysInMonth(month, year);
    if (day > maxDays) return false;

    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm;
    localtime_s(&local_tm, &now_time);

    int curYear = local_tm.tm_year + 1900;
    int curMonth = local_tm.tm_mon + 1;
    int curDay = local_tm.tm_mday;

    if (year > curYear) return false;
    if (year == curYear && month > curMonth) return false;
    if (year == curYear && month == curMonth && day >= curDay) return false;

    return true;
}

bool Validator::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Validator::daysInMonth(int month, int year) {
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}