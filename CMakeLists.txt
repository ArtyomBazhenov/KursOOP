cmake_minimum_required(VERSION 3.16)
project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем автоматическую обработку Qt-метаобъектов (Q_OBJECT, signals/slots)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Найти Qt5
find_package(Qt5 REQUIRED COMPONENTS Widgets Sql)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# Основное приложение
add_executable(phonebook
    src/main.cpp
    src/models/Phone.cpp
    src/models/Contact.cpp
    src/services/Validator.cpp
    src/services/ContactManager.cpp
    src/storage/FileStorage.cpp
    src/storage/DbStorage.cpp
    src/ui/MainWindow.cpp
    src/ui/ContactDialog.cpp
)

target_include_directories(phonebook PRIVATE ${CMAKE_SOURCE_DIR}/third_party)
target_link_libraries(phonebook PRIVATE Qt5::Widgets Qt5::Sql)
# Тесты (без Qt)
enable_testing()

add_executable(test_validator
    tests/test_validator.cpp
    src/services/Validator.cpp
)

add_executable(test_phone
    tests/test_phone.cpp
    src/models/Phone.cpp
    src/services/Validator.cpp
)

add_executable(test_contact
    tests/test_contact.cpp
    src/models/Contact.cpp
    src/models/Phone.cpp
    src/services/Validator.cpp
)

add_executable(test_contactmanager
    tests/test_contactmanager.cpp
    src/services/ContactManager.cpp
    src/models/Contact.cpp
    src/models/Phone.cpp
    src/services/Validator.cpp
)

add_executable(test_filestorage
    tests/test_filestorage.cpp
    src/storage/FileStorage.cpp
    src/models/Contact.cpp
    src/models/Phone.cpp
    src/services/Validator.cpp
)

foreach(t test_validator test_phone test_contact test_contactmanager test_filestorage)
    add_test(NAME ${t} COMMAND ${t})
endforeach()