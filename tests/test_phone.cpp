#include "../src/models/Phone.h"
#include "test_framework.h"

int main() {
    Phone p1("+78121234567");
    CHECK(p1.isValid());
    CHECK_EQ(p1.getFormatted(), std::string("+78121234567"));
    CHECK_EQ(p1.getRaw(), std::string("+78121234567"));
    CHECK_EQ(p1.getTypeName(), std::string("work"));

    Phone p2("8(812)123-45-67", PhoneType::Home);
    CHECK(p2.isValid());
    CHECK_EQ(p2.getFormatted(), std::string("+78121234567"));
    CHECK_EQ(p2.getTypeName(), std::string("home"));

    Phone p3("123");
    CHECK(!p3.isValid());
    CHECK_EQ(p3.getFormatted(), std::string(""));

    Phone p4("  +78121234567  ");
    CHECK(p4.isValid());
    CHECK_EQ(p4.getRaw(), std::string("+78121234567"));

    Phone p5;
    p5.setNumber("8(812)123-45-67");
    p5.setType(PhoneType::Service);
    CHECK(p5.isValid());
    CHECK_EQ(p5.getTypeName(), std::string("service"));

    return testSummary("test_phone");
}