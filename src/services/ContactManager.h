#pragma once
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include "../models/Contact.h"
#include "../storage/IStorage.h"

enum class SortField {
    Name,
    Surname,
    Email,
    BirthDate,
    Phone
};

class ContactManager {
public:
    explicit ContactManager(std::shared_ptr<IStorage> storage);

    bool addContact(const Contact& contact);
    bool removeContact(int id);
    bool updateContact(const Contact& contact);

    std::vector<Contact> getAllContacts() const;
    std::optional<Contact> getContactById(int id) const;

    std::vector<Contact> search(const std::string& query) const;
    void sortBy(SortField field);

private:
    std::shared_ptr<IStorage> storage;
    std::vector<Contact> contacts;

    void loadFromStorage();
    void saveToStorage();
    int generateId();
};