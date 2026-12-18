#include "ContactManager.h"
#include <algorithm>

ContactManager::ContactManager(std::shared_ptr<IStorage> storage)
    : storage(storage) {
    loadFromStorage();
}

bool ContactManager::addContact(const Contact& contact) {
    if (!contact.hasRequiredFields() || !contact.validate()) {
        return false;
    }

    Contact newContact = contact;
    newContact.setId(generateId());
    contacts.push_back(newContact);
    saveToStorage();
    return true;
}

bool ContactManager::removeContact(int id) {
    auto it = std::remove_if(contacts.begin(), contacts.end(),
        [id](const Contact& c) { return c.getId() == id; });

    if (it != contacts.end()) {
        contacts.erase(it, contacts.end());
        saveToStorage();
        return true;
    }
    return false;
}

bool ContactManager::updateContact(const Contact& contact) {
    if (!contact.validate()) {
        return false;
    }

    for (auto& existing : contacts) {
        if (existing.getId() == contact.getId()) {
            existing = contact;
            saveToStorage();
            return true;
        }
    }
    return false;
}

std::vector<Contact> ContactManager::getAllContacts() const {
    return contacts;
}

std::optional<Contact> ContactManager::getContactById(int id) const {
    for (const auto& c : contacts) {
        if (c.getId() == id) {
            return c;
        }
    }
    return std::nullopt;
}

std::vector<Contact> ContactManager::search(const std::string& query) const {
    std::vector<Contact> result;
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    for (const auto& c : contacts) {
        std::string name = c.getName();
        std::transform(name.begin(), name.end(), name.begin(), ::tolower);
        std::string surname = c.getSurname();
        std::transform(surname.begin(), surname.end(), surname.begin(), ::tolower);
        std::string email = c.getEmail();
        std::transform(email.begin(), email.end(), email.begin(), ::tolower);

        if (name.find(lowerQuery) != std::string::npos ||
            surname.find(lowerQuery) != std::string::npos ||
            email.find(lowerQuery) != std::string::npos) {
            result.push_back(c);
        }
    }
    return result;
}

void ContactManager::sortBy(SortField field) {
    switch (field) {
    case SortField::Name:
        std::sort(contacts.begin(), contacts.end(),
            [](const Contact& a, const Contact& b) { return a.getName() < b.getName(); });
        break;
    case SortField::Surname:
        std::sort(contacts.begin(), contacts.end(),
            [](const Contact& a, const Contact& b) { return a.getSurname() < b.getSurname(); });
        break;
    case SortField::Email:
        std::sort(contacts.begin(), contacts.end(),
            [](const Contact& a, const Contact& b) { return a.getEmail() < b.getEmail(); });
        break;
    case SortField::BirthDate:
        std::sort(contacts.begin(), contacts.end(),
            [](const Contact& a, const Contact& b) {
                if (a.getBirthYear() != b.getBirthYear()) return a.getBirthYear() < b.getBirthYear();
                if (a.getBirthMonth() != b.getBirthMonth()) return a.getBirthMonth() < b.getBirthMonth();
                return a.getBirthDay() < b.getBirthDay();
            });
        break;
    case SortField::Phone:
        std::sort(contacts.begin(), contacts.end(),
            [](const Contact& a, const Contact& b) {
                auto phonesA = a.getPhones();
                auto phonesB = b.getPhones();
                if (phonesA.empty() && phonesB.empty()) return false;
                if (phonesA.empty()) return true;
                if (phonesB.empty()) return false;
                return phonesA[0].getFormatted() < phonesB[0].getFormatted();
            });
        break;
    }
}

void ContactManager::loadFromStorage() {
    contacts = storage->load();
}

void ContactManager::saveToStorage() {
    storage->save(contacts);
}

int ContactManager::generateId() {
    if (contacts.empty()) return 1;
    int maxId = 0;
    for (const auto& c : contacts) {
        if (c.getId() > maxId) maxId = c.getId();
    }
    return maxId + 1;
}