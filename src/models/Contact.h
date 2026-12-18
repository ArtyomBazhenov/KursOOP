#pragma once
#include <string>
#include <vector>
#include "Phone.h"

class Contact {
public:
    Contact();
    explicit Contact(int id);

    int getId() const;
    std::string getName() const;
    std::string getSurname() const;
    std::string getPatronymic() const;
    std::string getAddress() const;
    std::string getEmail() const;
    std::vector<Phone> getPhones() const;
    std::string getBirthDate() const;

    void setId(int id);
    void setName(const std::string& name);
    void setSurname(const std::string& surname);
    void setPatronymic(const std::string& patronymic);
    void setAddress(const std::string& address);
    void setEmail(const std::string& email);
    void setBirthDate(int day, int month, int year);
    void addPhone(const Phone& phone);

    bool hasRequiredFields() const;
    bool validate() const;

    int getBirthDay() const;
    int getBirthMonth() const;
    int getBirthYear() const;
private:
    int id;
    std::string name;
    std::string surname;
    std::string patronymic;
    std::string address;
    std::string email;
    int birthDay;
    int birthMonth;
    int birthYear;
    std::vector<Phone> phones;
};