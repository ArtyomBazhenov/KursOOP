#include <QApplication>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QDebug>
#include <memory>
#include "storage/FileStorage.h"
#include "storage/DbStorage.h"
#include "services/ContactManager.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    qDebug() << "Available SQL drivers:" << QSqlDatabase::drivers();

    std::shared_ptr<IStorage> storage;

    QMessageBox::StandardButton choice = QMessageBox::question(
        nullptr, "Storage Choice",
        "Use PostgreSQL Database?\n(Yes = DB, No = JSON file)",
        QMessageBox::Yes | QMessageBox::No);

    if (choice == QMessageBox::Yes) {
        auto db = std::make_shared<DbStorage>("localhost", 5432, "phonebook_db", "postgres", "0309");
        if (db->isOpen()) {
            storage = db;
        }
        else {
            QMessageBox::critical(nullptr, "Error", "Failed to connect to DB. Falling back to JSON.");
            storage = std::make_shared<FileStorage>("contacts.json");
        }
    }
    else {
        storage = std::make_shared<FileStorage>("contacts.json");
    }

    auto manager = std::make_shared<ContactManager>(storage);

    MainWindow window(manager);
    window.show();
    return app.exec();
}