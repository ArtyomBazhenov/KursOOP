#include "../src/models/Contact.h"
#include "test_framework.h"

int main() {
    Contact c;
    CHECK(!c.hasRequiredFields());

    c.setName("Ivan");
    c.setSurname("Ivanov");
    c.setEmail("ivan@mail.ru");
    c.addPhone(Phone("+78121234567"));
    CHECK(c.hasRequiredFields());
    CHECK(c.validate());

    c.setPatronymic("Ivanovich");
    c.setAddress("Nevsky 1");
    c.setBirthDate(15, 6, 1990);
    CHECK(c.validate());
    CHECK_EQ(c.getBirthDate(), std::string("15.6.1990"));
    CHECK_EQ(c.getBirthDay(), 15);
    CHECK_EQ(c.getBirthMonth(), 6);
    CHECK_EQ(c.getBirthYear(), 1990);

    Contact bad;
    bad.setName("Ivan");
    bad.setSurname("Ivanov");
    bad.setEmail("bad email");
    bad.addPhone(Phone("+78121234567"));
    CHECK(!bad.validate());

    Contact bad2;
    bad2.setName("Ivan");
    bad2.setSurname("Ivanov");
    bad2.setEmail("ivan@mail.ru");
    bad2.addPhone(Phone("123"));
    CHECK(!bad2.validate());

    Contact bad3;
    bad3.setName("Ivan");
    bad3.setSurname("Ivanov");
    bad3.setEmail("ivan@mail.ru");
    bad3.addPhone(Phone("+78121234567"));
    bad3.setBirthDate(29, 2, 2023);
    CHECK(!bad3.validate());

    Contact t;
    t.setName("  Ivan  ");
    CHECK_EQ(t.getName(), std::string("Ivan"));

    Contact withId(7);
    CHECK_EQ(withId.getId(), 7);

    return testSummary("test_contact");
}