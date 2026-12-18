#include "Contact.h"
#include "../services/Validator.h"

Contact::Contact() : id(0), birthDay(0), birthMonth(0), birthYear(0) {}
Contact::Contact(int id) : id(id), birthDay(0), birthMonth(0), birthYear(0) {}

int Contact::getId() const { return id; }
std::string Contact::getName() const { return name; }
std::string Contact::getSurname() const { return surname; }
std::string Contact::getPatronymic() const { return patronymic; }
std::string Contact::getAddress() const { return address; }
std::string Contact::getEmail() const { return email; }
std::vector<Phone> Contact::getPhones() const { return phones; }

std::string Contact::getBirthDate() const {
    if (birthDay == 0 && birthMonth == 0 && birthYear == 0) return "";
    return std::to_string(birthDay) + "." + std::to_string(birthMonth) + "." + std::to_string(birthYear);
}

void Contact::setId(int id) { this->id = id; }
void Contact::setName(const std::string& name) { this->name = Validator::trim(name); }
void Contact::setSurname(const std::string& surname) { this->surname = Validator::trim(surname); }
void Contact::setPatronymic(const std::string& patronymic) { this->patronymic = Validator::trim(patronymic); }
void Contact::setAddress(const std::string& address) { this->address = Validator::trim(address); }
void Contact::setEmail(const std::string& email) { this->email = Validator::trim(email); }

void Contact::setBirthDate(int day, int month, int year) {
    birthDay = day;
    birthMonth = month;
    birthYear = year;
}

void Contact::addPhone(const Phone& phone) {
    phones.push_back(phone);
}

bool Contact::hasRequiredFields() const {
    return !name.empty() && !surname.empty() && !email.empty() && !phones.empty();
}

bool Contact::validate() const {
    if (!Validator::checkName(name)) return false;
    if (!Validator::checkName(surname)) return false;
    if (!patronymic.empty() && !Validator::checkName(patronymic)) return false;
    if (!Validator::checkEmail(email)) return false;

    for (const auto& p : phones) {
        if (!p.isValid()) return false;
    }

    if (birthDay != 0 || birthMonth != 0 || birthYear != 0) {
        if (!Validator::checkDate(birthDay, birthMonth, birthYear)) return false;
    }

    return true;
}

int Contact::getBirthDay() const { return birthDay; }
int Contact::getBirthMonth() const { return birthMonth; }
int Contact::getBirthYear() const { return birthYear; }