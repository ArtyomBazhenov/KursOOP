#include "../src/storage/FileStorage.h"
#include "test_framework.h"
#include <cstdio>

int main() {
    const std::string path = "test_contacts.json";
    std::remove(path.c_str());

    FileStorage storage(path);

    CHECK(storage.load().empty());

    Contact c(5);
    c.setName("Ivan");
    c.setSurname("Ivanov");
    c.setPatronymic("Ivanovich");
    c.setAddress("Nevsky 1");
    c.setEmail("ivan@mail.ru");
    c.setBirthDate(15, 6, 1990);
    c.addPhone(Phone("+78121234567"));
    c.addPhone(Phone("8(812)765-43-21"));

    std::vector<Contact> toSave;
    toSave.push_back(c);
    CHECK(storage.save(toSave));

    std::vector<Contact> loaded = storage.load();
    CHECK(loaded.size() == 1);
    if (!loaded.empty()) {
        const Contact& r = loaded[0];
        CHECK_EQ(r.getId(), 5);
        CHECK_EQ(r.getName(), std::string("Ivan"));
        CHECK_EQ(r.getSurname(), std::string("Ivanov"));
        CHECK_EQ(r.getPatronymic(), std::string("Ivanovich"));
        CHECK_EQ(r.getAddress(), std::string("Nevsky 1"));
        CHECK_EQ(r.getEmail(), std::string("ivan@mail.ru"));
        CHECK_EQ(r.getBirthDate(), std::string("15.6.1990"));
        CHECK(r.getPhones().size() == 2);
        if (r.getPhones().size() == 2) {
            CHECK_EQ(r.getPhones()[0].getFormatted(), std::string("+78121234567"));
            CHECK_EQ(r.getPhones()[1].getFormatted(), std::string("+78127654321"));
        }
    }

    std::vector<Contact> empty;
    CHECK(storage.save(empty));
    CHECK(storage.load().empty());

    std::remove(path.c_str());
    return testSummary("test_filestorage");
}