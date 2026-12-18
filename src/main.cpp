#include <iostream>
#include <string>
#include "models/Phone.h"
#include "services/Validator.h"

// Helper function for string validators with retry logic
std::string getValidatedString(const std::string& prompt, bool (*validator)(const std::string&), const std::string& errorMsg) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);
        if (input.empty()) return "";
        if (validator(input)) {
            return input;
        }
        std::cout << errorMsg << "\n";
    }
}

int main() {
    std::cout << "Validation test. Empty line to exit.\n";

    while (true) {
        std::cout << "\n--- Test 1: Phone ---\n";
        std::string phone = getValidatedString("Enter phone: ", Validator::checkPhone, "Wrong phone format. Try again.\n");
        if (phone.empty()) break;
        std::cout << "Phone OK: " << Validator::formatPhone(phone) << "\n";

        std::cout << "\n--- Test 2: Name ---\n";
        std::string name = getValidatedString("Enter name: ", Validator::checkName, "Wrong name format. Try again.\n");
        if (name.empty()) break;
        std::cout << "Name OK: '" << Validator::trim(name) << "'\n";

        std::cout << "\n--- Test 3: Email ---\n";
        std::string email = getValidatedString("Enter email: ", Validator::checkEmail, "Wrong email format. Try again.\n");
        if (email.empty()) break;
        std::cout << "Email OK.\n";

        std::cout << "\n--- Test 4: Date (DD MM YYYY) ---\n";
        int d, m, y;
        while (true) {
            std::cout << "Enter day: "; std::cin >> d;
            std::cout << "Enter month: "; std::cin >> m;
            std::cout << "Enter year: "; std::cin >> y;
            std::cin.ignore();

            if (Validator::checkDate(d, m, y)) {
                std::cout << "Date OK.\n";
                break;
            }
            else {
                std::cout << "Wrong date or future date. Try again.\n";
            }
        }
    }
    return 0;
}