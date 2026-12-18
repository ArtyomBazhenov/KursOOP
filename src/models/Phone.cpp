#include "Phone.h"
#include "../services/Validator.h"

Phone::Phone() : type(PhoneType::Work), valid(false) {}

Phone::Phone(const std::string& rawNumber, PhoneType type)
    : type(type), valid(false) {
    setNumber(rawNumber);
}

void Phone::setNumber(const std::string& raw) {
    rawNumber = Validator::trim(raw);
    valid = Validator::checkPhone(rawNumber);
    if (valid) {
        formattedNumber = Validator::formatPhone(rawNumber);
    }
    else {
        formattedNumber = "";
    }
}

void Phone::setType(PhoneType t) {
    type = t;
}

std::string Phone::getRaw() const { return rawNumber; }
std::string Phone::getFormatted() const { return formattedNumber; }
PhoneType Phone::getType() const { return type; }
bool Phone::isValid() const { return valid; }

std::string Phone::getTypeName() const {
    if (type == PhoneType::Work) return "work";
    if (type == PhoneType::Home) return "home";
    return "service";
}