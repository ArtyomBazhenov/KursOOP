#include <iostream>
#include <string>
#include <memory>
#include <sstream>
#include "models/Contact.h"
#include "models/Phone.h"
#include "services/ContactManager.h"
#include "services/Validator.h"

// Temporary stub storage for testing
class StubStorage : public IStorage {
public:
    std::vector<Contact> load() override { return {}; }
    bool save(const std::vector<Contact>& contacts) override { return true; }
};

// Helper: ask for string until valid (or empty to skip)
std::string askString(const std::string& prompt, bool (*validator)(const std::string&), const std::string& errorMsg, bool required = false) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            if (required) {
                std::cout << errorMsg << "\n";
                continue;
            }
            return "";
        }

        if (validator(input)) {
            return input;
        }
        std::cout << errorMsg << "\n";
    }
}

int main() {
    auto storage = std::make_shared<StubStorage>();
    ContactManager manager(storage);

    std::cout << "=== Add New Contact ===\n\n";

    // Required fields
    std::cout << "--- Required fields ---\n";
    std::string surname = askString("Surname: ", Validator::checkName, "Invalid surname. Try again.", true);
    std::string name = askString("Name: ", Validator::checkName, "Invalid name. Try again.", true);
    std::string email = askString("Email: ", Validator::checkEmail, "Invalid email. Try again.", true);
    std::string phone = askString("Phone: ", Validator::checkPhone, "Invalid phone. Try again.", true);

    // Optional fields
    std::cout << "\n--- Optional fields (press Enter to skip) ---\n";
    std::string patronymic = askString("Patronymic: ", Validator::checkName, "Invalid patronymic. Try again.", false);
    std::string address = askString("Address: ", [](const std::string& s) { return !s.empty(); }, "Address cannot be empty. Try again.", false);

    std::cout << "Birth date (DD MM YYYY, or Enter to skip): ";
    std::string dateInput;
    std::getline(std::cin, dateInput);
    int birthDay = 0, birthMonth = 0, birthYear = 0;
    if (!dateInput.empty()) {
        std::istringstream iss(dateInput);
        iss >> birthDay >> birthMonth >> birthYear;
        if (!Validator::checkDate(birthDay, birthMonth, birthYear)) {
            std::cout << "Invalid date. Skipping.\n";
            birthDay = birthMonth = birthYear = 0;
        }
    }

    // Create contact
    Contact contact;
    contact.setSurname(surname);
    contact.setName(name);
    contact.setEmail(email);
    contact.addPhone(Phone(phone));

    if (!patronymic.empty()) contact.setPatronymic(patronymic);
    if (!address.empty()) contact.setAddress(address);
    if (birthDay != 0) contact.setBirthDate(birthDay, birthMonth, birthYear);

    // Add to manager
    if (manager.addContact(contact)) {
        std::cout << "\n=== Contact Added Successfully ===\n";
        auto all = manager.getAllContacts();
        if (!all.empty()) {
            const auto& added = all.back();
            std::cout << "ID: " << added.getId() << "\n";
            std::cout << "Name: " << added.getName() << " " << added.getSurname() << "\n";
            std::cout << "Email: " << added.getEmail() << "\n";
            std::cout << "Phone: " << added.getPhones()[0].getFormatted() << "\n";
            if (!added.getPatronymic().empty()) {
                std::cout << "Patronymic: " << added.getPatronymic() << "\n";
            }
            if (!added.getAddress().empty()) {
                std::cout << "Address: " << added.getAddress() << "\n";
            }
            if (!added.getBirthDate().empty()) {
                std::cout << "Birth date: " << added.getBirthDate() << "\n";
            }
        }
    }
    else {
        std::cout << "\nFailed to add contact. Validation error.\n";
    }

    return 0;
}