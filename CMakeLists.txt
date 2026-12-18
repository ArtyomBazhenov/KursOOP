cmake_minimum_required(VERSION 3.16)
project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(phonebook
    src/main.cpp
    src/models/Phone.cpp
    src/services/Validator.cpp
)

# MSVC (компилятор Visual Studio) должен читать исходники как UTF-8,
# иначе русские комментарии и строки сломаются
if(MSVC)
    target_compile_options(phonebook PRIVATE /utf-8)
endif()