#include <iostream>
#include <string>
#include "models/Phone.h"

int main() {
    std::cout << "Phone check. Empty line to exit.\n";
    while (true) {
        std::cout << "\nEnter phone: ";
        std::string input;
        std::getline(std::cin, input);
        if (input.empty()) {
            break;
        }
        Phone p(input);
        if (p.isValid()) {
            std::cout << "OK: "<< p.getFormatted() << " (type: " << p.getTypeName() << ")\n";
        } 
        else {
            std::cout << "Wrong format.\n";
        }
    }
    return 0;
}