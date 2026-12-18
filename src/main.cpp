#include <QApplication>
#include <memory>
#include "storage/FileStorage.h"
#include "services/ContactManager.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    auto storage = std::make_shared<FileStorage>("contacts.json");
    auto manager = std::make_shared<ContactManager>(storage);

    MainWindow window(manager);
    window.show();
    return app.exec();
}