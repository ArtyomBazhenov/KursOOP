#include "../src/services/ContactManager.h"
#include "test_framework.h"
#include <memory>

class StubStorage : public IStorage {
public:
    std::vector<Contact> load() override { return saved; }
    bool save(const std::vector<Contact>& contacts) override {
        saved = contacts;
        return true;
    }
    std::vector<Contact> saved;
};

Contact makeContact(const std::string& name, const std::string& surname,
    const std::string& email, const std::string& phone) {
    Contact c;
    c.setName(name);
    c.setSurname(surname);
    c.setEmail(email);
    c.addPhone(Phone(phone));
    return c;
}

int main() {
    auto storage = std::make_shared<StubStorage>();
    ContactManager manager(storage);

    CHECK(manager.addContact(makeContact("Ivan", "Ivanov", "ivan@mail.ru", "+78121234567")));
    CHECK(manager.addContact(makeContact("Petr", "Petrov", "petr@mail.ru", "+78121234568")));
    CHECK(manager.getAllContacts().size() == 2);

    CHECK_EQ(manager.getAllContacts()[0].getId(), 1);
    CHECK_EQ(manager.getAllContacts()[1].getId(), 2);

    CHECK(!manager.addContact(makeContact("", "Ivanov", "ivan@mail.ru", "+78121234567")));
    CHECK(manager.getAllContacts().size() == 2);

    auto found = manager.getContactById(1);
    CHECK(found.has_value());
    if (found) {
        CHECK_EQ(found->getName(), std::string("Ivan"));
    }
    CHECK(!manager.getContactById(99).has_value());

    if (found) {
        Contact upd = *found;
        upd.setName("Ivan2");
        CHECK(manager.updateContact(upd));
        auto again = manager.getContactById(1);
        if (again) CHECK_EQ(again->getName(), std::string("Ivan2"));
    }

    CHECK(manager.search("petr").size() == 1);
    CHECK(manager.search("mail.ru").size() == 2);
    CHECK(manager.search("nobody").size() == 0);

    manager.sortBy(SortField::Surname);
    CHECK_EQ(manager.getAllContacts()[0].getSurname(), std::string("Ivanov"));

    CHECK(manager.removeContact(1));
    CHECK(manager.getAllContacts().size() == 1);
    CHECK(!manager.removeContact(1));

    CHECK(storage->saved.size() == 1);

    return testSummary("test_contactmanager");
}