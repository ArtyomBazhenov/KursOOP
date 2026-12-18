#include "DbStorage.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>

DbStorage::DbStorage(const QString& host, int port, const QString& dbName,
    const QString& user, const QString& password) {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(host);
    db.setPort(port);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);

    if (!db.open()) {
        qCritical() << "Database error:" << db.lastError().text();
    }
    else {
        qDebug() << "Connected to database successfully.";
    }
}

DbStorage::~DbStorage() {
    if (db.isOpen()) {
        db.close();
    }
}

bool DbStorage::isOpen() const {
    return db.isOpen();
}

std::vector<Contact> DbStorage::load() {
    std::vector<Contact> contacts;
    if (!db.isOpen()) return contacts;

    QSqlQuery q("SELECT id, name, surname, patronymic, email, address, birth_date FROM contacts ORDER BY id");
    if (!q.isActive()) {
        qCritical() << "Failed to execute SELECT:" << q.lastError().text();
        return contacts;
    }

    while (q.next()) {
        Contact c(q.value(0).toInt());
        c.setName(q.value(1).toString().toStdString());
        c.setSurname(q.value(2).toString().toStdString());
        c.setPatronymic(q.value(3).toString().toStdString());
        c.setEmail(q.value(4).toString().toStdString());
        c.setAddress(q.value(5).toString().toStdString());

        QDate d = q.value(6).toDate();
        if (d.isValid() && d.year() > 1900) {
            c.setBirthDate(d.day(), d.month(), d.year());
        }

        QSqlQuery pq;
        pq.prepare("SELECT phone_number FROM phones WHERE contact_id = :id");
        pq.bindValue(":id", c.getId());
        if (pq.exec()) {
            while (pq.next()) {
                c.addPhone(Phone(pq.value(0).toString().toStdString()));
            }
        }

        contacts.push_back(c);
    }
    return contacts;
}

bool DbStorage::save(const std::vector<Contact>& contacts) {
    if (!db.isOpen()) {
        qCritical() << "Database is not open!";
        return false;
    }

    if (!db.transaction()) {
        qCritical() << "Failed to start transaction:" << db.lastError().text();
        return false;
    }

    QSqlQuery q;

    if (!q.exec("DELETE FROM phones")) {
        qCritical() << "Failed to clear phones:" << q.lastError().text();
        db.rollback();
        return false;
    }

    if (!q.exec("DELETE FROM contacts")) {
        qCritical() << "Failed to clear contacts:" << q.lastError().text();
        db.rollback();
        return false;
    }

    for (const auto& c : contacts) {
        QSqlQuery iq;
        iq.prepare("INSERT INTO contacts (name, surname, patronymic, email, address, birth_date) "
            "VALUES (:n, :s, :p, :e, :a, :bd) RETURNING id");
        iq.bindValue(":n", QString::fromStdString(c.getName()));
        iq.bindValue(":s", QString::fromStdString(c.getSurname()));
        iq.bindValue(":p", QString::fromStdString(c.getPatronymic()));
        iq.bindValue(":e", QString::fromStdString(c.getEmail()));
        iq.bindValue(":a", QString::fromStdString(c.getAddress()));

        if (c.getBirthDay() != 0 && c.getBirthYear() > 1900) {
            iq.bindValue(":bd", QDate(c.getBirthYear(), c.getBirthMonth(), c.getBirthDay()));
        }
        else {
            iq.bindValue(":bd", QVariant(QDate::fromString("1900-01-01", "yyyy-MM-dd")));
        }

        if (!iq.exec()) {
            qCritical() << "Failed to insert contact:" << iq.lastError().text();
            db.rollback();
            return false;
        }

        if (!iq.next()) {
            qCritical() << "RETURNING id failed";
            db.rollback();
            return false;
        }

        int newId = iq.value(0).toInt();
        qDebug() << "Inserted contact with ID:" << newId;

        for (const auto& p : c.getPhones()) {
            QSqlQuery pq;
            pq.prepare("INSERT INTO phones (contact_id, phone_number) VALUES (:cid, :pn)");
            pq.bindValue(":cid", newId);
            pq.bindValue(":pn", QString::fromStdString(p.getFormatted()));

            if (!pq.exec()) {
                qCritical() << "Failed to insert phone:" << pq.lastError().text();
                db.rollback();
                return false;
            }
        }
    }

    if (!db.commit()) {
        qCritical() << "Failed to commit transaction:" << db.lastError().text();
        return false;
    }

    qDebug() << "Successfully saved" << contacts.size() << "contacts to database";
    return true;
}