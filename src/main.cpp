#include <iostream>
#include <string>
#include "models/Phone.h"
#include "services/Validator.h"

int main() {
    std::cout << "Validation test. Empty line to exit.\n";

    while (true) {
        std::cout << "\n--- Test 1: Phone ---\n";
        std::cout << "Enter phone: ";
        std::string phone;
        std::getline(std::cin, phone);
        if (phone.empty()) break;

        if (Validator::checkPhone(phone)) {
            std::cout << "Phone OK: " << Validator::formatPhone(phone) << "\n";
        }
        else {
            std::cout << "Phone wrong format.\n";
        }

        std::cout << "\n--- Test 2: Name ---\n";
        std::cout << "Enter name: ";
        std::string name;
        std::getline(std::cin, name);
        if (Validator::checkName(name)) {
            std::cout << "Name OK: '" << Validator::trim(name) << "'\n";
        }
        else {
            std::cout << "Name wrong format.\n";
        }

        std::cout << "\n--- Test 3: Email ---\n";
        std::cout << "Enter email: ";
        std::string email;
        std::getline(std::cin, email);
        if (Validator::checkEmail(email)) {
            std::cout << "Email OK.\n";
        }
        else {
            std::cout << "Email wrong format.\n";
        }

        std::cout << "\n--- Test 4: Date (DD MM YYYY) ---\n";
        std::cout << "Enter day: ";
        int d; std::cin >> d;
        std::cout << "Enter month: ";
        int m; std::cin >> m;
        std::cout << "Enter year: ";
        int y; std::cin >> y;
        std::cin.ignore();

        if (Validator::checkDate(d, m, y)) {
            std::cout << "Date OK.\n";
        }
        else {
            std::cout << "Date wrong or in the future.\n";
        }
    }
    return 0;
}