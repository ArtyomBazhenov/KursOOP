#include "../src/services/Validator.h"
#include "test_framework.h"

int main() {
    CHECK_EQ(Validator::trim("  hello  "), std::string("hello"));
    CHECK_EQ(Validator::trim("   "), std::string(""));
    CHECK_EQ(Validator::trim("a"), std::string("a"));

    CHECK(Validator::checkPhone("+78121234567"));
    CHECK(Validator::checkPhone("88121234567"));
    CHECK(Validator::checkPhone("+7(812)1234567"));
    CHECK(Validator::checkPhone("8(812)1234567"));
    CHECK(Validator::checkPhone("+7(812)123-45-67"));
    CHECK(Validator::checkPhone("8(812)123-45-67"));
    CHECK(!Validator::checkPhone("1234567"));
    CHECK(!Validator::checkPhone("+7 (812) 123-45-67"));
    CHECK(!Validator::checkPhone(""));

    CHECK_EQ(Validator::formatPhone("8(812)123-45-67"), std::string("+78121234567"));
    CHECK_EQ(Validator::formatPhone("+78121234567"), std::string("+78121234567"));
    CHECK_EQ(Validator::formatPhone("123"), std::string(""));

    CHECK(Validator::checkName("Ivan"));
    CHECK(Validator::checkName("Ivan-Petr"));
    CHECK(Validator::checkName("  Ivan  "));
    CHECK(!Validator::checkName("-Ivan"));
    CHECK(!Validator::checkName("Ivan-"));
    CHECK(!Validator::checkName("123"));
    CHECK(!Validator::checkName(""));

    CHECK(Validator::checkEmail("ivan@mail.ru"));
    CHECK(Validator::checkEmail("ivan@mail"));
    CHECK(Validator::checkEmail(" ivan @ mail.ru "));
    CHECK(!Validator::checkEmail("ivan@mail@ru"));
    CHECK(!Validator::checkEmail("@mail.ru"));
    CHECK(!Validator::checkEmail("ivan@"));

    CHECK(Validator::checkDate(1, 1, 2000));
    CHECK(Validator::checkDate(29, 2, 2024));
    CHECK(!Validator::checkDate(29, 2, 2023));
    CHECK(!Validator::checkDate(31, 4, 2020));
    CHECK(!Validator::checkDate(1, 13, 2020));
    CHECK(!Validator::checkDate(1, 1, 2100));

    return testSummary("test_validator");
}