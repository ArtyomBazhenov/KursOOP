#include <iostream>
#include <string>
#include <windows.h> 

#include "models/Phone.h"

int main() {
    SetConsoleOutputCP(65001);  // русский язык
    SetConsoleCP(65001);        
    std::cout << "Проверка телефонов. Пустая строка — выход.\n";

    while (true) {
        std::cout << "\nВведите телефон: ";
        std::string input;
        std::getline(std::cin, input);
        if (input.empty()) {
            break;
        }

        Phone p(input);
        if (p.isValid()) {
            std::cout << "OK: " << p.getFormatted()
                << " (тип: " << p.getTypeName() << ")\n";
        }
        else {
            std::cout << "Номер не подходит под форматы задания.\n";
        }
    }
    return 0;
}