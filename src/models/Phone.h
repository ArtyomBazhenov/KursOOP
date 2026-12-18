#pragma once
#include <string>

enum class PhoneType {
    Work,
    Home,
    Service
};

class Phone {
public:
    Phone();
    Phone(const std::string& rawNumber, PhoneType type = PhoneType::Work);

    void setNumber(const std::string& rawNumber);
    void setType(PhoneType type);

    std::string getRaw() const;
    std::string getFormatted() const;
    PhoneType getType() const;
    std::string getTypeName() const;
    bool isValid() const;

private:
    std::string rawNumber;
    std::string formattedNumber;
    PhoneType type;
    bool valid;
};