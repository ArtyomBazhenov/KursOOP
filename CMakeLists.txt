cmake_minimum_required(VERSION 3.16)
project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(phonebook
    src/main.cpp
    src/models/Phone.cpp
    src/models/Contact.cpp
    src/services/Validator.cpp
    src/services/ContactManager.cpp
    src/storage/FileStorage.cpp
)

target_include_directories(phonebook PRIVATE ${CMAKE_SOURCE_DIR}/third_party)

if(MSVC)
    target_compile_options(phonebook PRIVATE /utf-8)
endif()