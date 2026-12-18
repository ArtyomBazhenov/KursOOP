#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include "models/Contact.h"
#include "models/Phone.h"
#include "services/ContactManager.h"
#include "services/Validator.h"
#include "storage/FileStorage.h"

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
        if (validator(input)) return input;
        std::cout << errorMsg << "\n";
    }
}

int askInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        std::istringstream iss(line);
        int value = 0;
        if (iss >> value) return value;
        std::cout << "Please enter a number.\n";
    }
}

std::string editField(const std::string& prompt, const std::string& current, bool (*validator)(const std::string&)) {
    while (true) {
        std::cout << prompt << " [" << current << "]: ";
        std::string input;
        std::getline(std::cin, input);
        if (input.empty()) return current;
        if (validator(input)) return Validator::trim(input);
        std::cout << "Invalid value. Press Enter to keep current or try again.\n";
    }
}

void printContact(const Contact& c) {
    std::cout << "ID: " << c.getId() << "\n";
    std::cout << "  Name: " << c.getSurname() << " " << c.getName();
    if (!c.getPatronymic().empty()) std::cout << " " << c.getPatronymic();
    std::cout << "\n";
    std::cout << "  Email: " << c.getEmail() << "\n";
    if (!c.getAddress().empty()) std::cout << "  Address: " << c.getAddress() << "\n";
    if (!c.getBirthDate().empty()) std::cout << "  Birth date: " << c.getBirthDate() << "\n";
    for (const auto& p : c.getPhones()) {
        std::cout << "  Phone (" << p.getTypeName() << "): " << p.getFormatted() << "\n";
    }
    std::cout << "\n";
}

void printList(const std::vector<Contact>& list) {
    if (list.empty()) {
        std::cout << "No contacts.\n\n";
        return;
    }
    for (const auto& c : list) printContact(c);
}

void addContactInteractive(ContactManager& manager) {
    std::cout << "--- Required fields ---\n";
    std::string surname = askString("Surname: ", Validator::checkName, "Invalid surname. Try again.", true);
    std::string name = askString("Name: ", Validator::checkName, "Invalid name. Try again.", true);
    std::string email = askString("Email: ", Validator::checkEmail, "Invalid email. Try again.", true);
    std::string phone = askString("Phone: ", Validator::checkPhone, "Invalid phone. Try again.", true);

    std::cout << "--- Optional fields (Enter to skip) ---\n";
    std::string patronymic = askString("Patronymic: ", Validator::checkName, "Invalid patronymic. Try again.", false);
    std::string address = askString("Address: ", [](const std::string& s) { return !Validator::trim(s).empty(); }, "Address cannot be empty. Try again.", false);

    int d = 0, m = 0, y = 0;
    std::cout << "Birth date (DD MM YYYY, Enter to skip): ";
    std::string dateLine;
    std::getline(std::cin, dateLine);
    if (!dateLine.empty()) {
        std::istringstream iss(dateLine);
        iss >> d >> m >> y;
        if (!Validator::checkDate(d, m, y)) {
            std::cout << "Invalid date, skipping.\n";
            d = m = y = 0;
        }
    }

    Contact c;
    c.setSurname(surname);
    c.setName(name);
    c.setEmail(email);
    c.addPhone(Phone(phone));
    if (!patronymic.empty()) c.setPatronymic(patronymic);
    if (!address.empty()) c.setAddress(address);
    if (d != 0) c.setBirthDate(d, m, y);

    if (manager.addContact(c)) {
        std::cout << "Contact added.\n\n";
    }
    else {
        std::cout << "Failed to add contact.\n\n";
    }
}

void editContactInteractive(ContactManager& manager) {
    int id = askInt("Enter contact ID to edit: ");
    auto found = manager.getContactById(id);
    if (!found) {
        std::cout << "Contact not found.\n\n";
        return;
    }
    Contact c = *found;
    printContact(c);
    std::cout << "Press Enter to keep current value.\n";

    c.setSurname(editField("Surname", c.getSurname(), Validator::checkName));
    c.setName(editField("Name", c.getName(), Validator::checkName));
    c.setPatronymic(editField("Patronymic", c.getPatronymic(), Validator::checkName));
    c.setEmail(editField("Email", c.getEmail(), Validator::checkEmail));
    c.setAddress(editField("Address", c.getAddress(), [](const std::string& s) { return !Validator::trim(s).empty(); }));

    std::cout << "Birth date [" << c.getBirthDate() << "] (DD MM YYYY, Enter to keep): ";
    std::string dateLine;
    std::getline(std::cin, dateLine);
    if (!dateLine.empty()) {
        int d = 0, m = 0, y = 0;
        std::istringstream iss(dateLine);
        iss >> d >> m >> y;
        if (Validator::checkDate(d, m, y)) {
            c.setBirthDate(d, m, y);
        }
        else {
            std::cout << "Invalid date, keeping current.\n";
        }
    }

    while (true) {
        std::cout << "Add another phone? (y/N): ";
        std::string answer;
        std::getline(std::cin, answer);
        if (answer != "y" && answer != "Y") break;
        std::string phone = askString("Phone: ", Validator::checkPhone, "Invalid phone. Try again.", true);
        c.addPhone(Phone(phone));
    }

    if (manager.updateContact(c)) {
        std::cout << "Contact updated.\n\n";
    }
    else {
        std::cout << "Failed to update contact.\n\n";
    }
}

void deleteContactInteractive(ContactManager& manager) {
    int id = askInt("Enter contact ID to delete: ");
    if (manager.removeContact(id)) {
        std::cout << "Contact deleted.\n\n";
    }
    else {
        std::cout << "Contact not found.\n\n";
    }
}

void searchInteractive(ContactManager& manager) {
    std::cout << "Search query: ";
    std::string query;
    std::getline(std::cin, query);
    if (query.empty()) {
        std::cout << "Empty query.\n\n";
        return;
    }
    auto results = manager.search(query);
    std::cout << "Found: " << results.size() << "\n\n";
    printList(results);
}

void sortInteractive(ContactManager& manager) {
    std::cout << "Sort by:\n";
    std::cout << "1. Name\n2. Surname\n3. Email\n4. Birth date\n5. Phone\n";
    int choice = askInt("Choice: ");
    switch (choice) {
    case 1: manager.sortBy(SortField::Name); break;
    case 2: manager.sortBy(SortField::Surname); break;
    case 3: manager.sortBy(SortField::Email); break;
    case 4: manager.sortBy(SortField::BirthDate); break;
    case 5: manager.sortBy(SortField::Phone); break;
    default: std::cout << "Unknown choice.\n\n"; return;
    }
    std::cout << "Sorted result:\n\n";
    printList(manager.getAllContacts());
}

int main() {
    auto storage = std::make_shared<FileStorage>("contacts.json");
    ContactManager manager(storage);

    while (true) {
        std::cout << "=== Phonebook ===\n";
        std::cout << "1. Show all contacts\n";
        std::cout << "2. Add contact\n";
        std::cout << "3. Edit contact\n";
        std::cout << "4. Delete contact\n";
        std::cout << "5. Search\n";
        std::cout << "6. Sort\n";
        std::cout << "0. Exit\n";
        int choice = askInt("Choice: ");

        switch (choice) {
        case 1: printList(manager.getAllContacts()); break;
        case 2: addContactInteractive(manager); break;
        case 3: editContactInteractive(manager); break;
        case 4: deleteContactInteractive(manager); break;
        case 5: searchInteractive(manager); break;
        case 6: sortInteractive(manager); break;
        case 0: std::cout << "Bye!\n"; return 0;
        default: std::cout << "Unknown choice.\n\n";
        }
    }
}