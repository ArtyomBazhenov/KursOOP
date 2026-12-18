#pragma once
#include <string>

class Validator {
public:
    static std::string trim(const std::string& s);
    static bool checkPhone(const std::string& phone);
    static std::string formatPhone(const std::string& phone);

    static bool checkName(const std::string& name);
    static bool checkEmail(const std::string& email);
    static bool checkDate(int day, int month, int year);

private:
    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);
};