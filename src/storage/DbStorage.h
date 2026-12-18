#pragma once
#include "IStorage.h"
#include <QSqlDatabase>

class DbStorage : public IStorage {
public:
    DbStorage(const QString& host, int port, const QString& dbName,
        const QString& user, const QString& password);
    ~DbStorage();

    bool isOpen() const;
    std::vector<Contact> load() override;
    bool save(const std::vector<Contact>& contacts) override;

private:
    QSqlDatabase db;
};