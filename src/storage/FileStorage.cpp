#include "FileStorage.h"
#include "../../third_party/json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

FileStorage::FileStorage(const std::string& filePath) : filePath(filePath) {}

std::vector<Contact> FileStorage::load() {
    std::vector<Contact> contacts;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return contacts;
    }

    try {
        json j;
        file >> j;

        for (const auto& item : j) {
            Contact c(item.value("id", 0));
            c.setName(item.value("name", ""));
            c.setSurname(item.value("surname", ""));
            c.setPatronymic(item.value("patronymic", ""));
            c.setAddress(item.value("address", ""));
            c.setEmail(item.value("email", ""));

            std::string bdate = item.value("birthDate", "");
            if (!bdate.empty()) {
                size_t p1 = bdate.find('.');
                size_t p2 = bdate.find('.', p1 + 1);
                if (p1 != std::string::npos && p2 != std::string::npos) {
                    int d = std::stoi(bdate.substr(0, p1));
                    int m = std::stoi(bdate.substr(p1 + 1, p2 - p1 - 1));
                    int y = std::stoi(bdate.substr(p2 + 1));
                    c.setBirthDate(d, m, y);
                }
            }

            if (item.contains("phones") && item["phones"].is_array()) {
                for (const auto& p : item["phones"]) {
                    c.addPhone(Phone(p.get<std::string>()));
                }
            }

            contacts.push_back(c);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error loading JSON: " << e.what() << "\n";
    }

    return contacts;
}

bool FileStorage::save(const std::vector<Contact>& contacts) {
    json j = json::array();

    for (const auto& c : contacts) {
        json contactJson;
        contactJson["id"] = c.getId();
        contactJson["name"] = c.getName();
        contactJson["surname"] = c.getSurname();
        contactJson["patronymic"] = c.getPatronymic();
        contactJson["address"] = c.getAddress();
        contactJson["email"] = c.getEmail();
        contactJson["birthDate"] = c.getBirthDate();

        json phonesJson = json::array();
        for (const auto& p : c.getPhones()) {
            phonesJson.push_back(p.getFormatted());
        }
        contactJson["phones"] = phonesJson;

        j.push_back(contactJson);
    }

    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    file << j.dump(4);
    return true;
}