#include "MainWindow.h"
#include "ContactDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>


MainWindow::MainWindow(std::shared_ptr<ContactManager> manager, QWidget* parent)
    : QMainWindow(parent), manager(manager) {
    setupUi();

    connect(showAllButton, &QPushButton::clicked, this, [this]() {
        refreshTable(this->manager->getAllContacts());
        });

    auto doSearch = [this]() {
        refreshTable(this->manager->search(searchEdit->text().toStdString()));
        };
    connect(searchButton, &QPushButton::clicked, this, doSearch);
    connect(searchEdit, &QLineEdit::returnPressed, this, doSearch);

    connect(addButton, &QPushButton::clicked, this, [this]() {
        ContactDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted) {
            this->manager->addContact(dialog.getContact());
            refreshTable(this->manager->getAllContacts());
        }
        });

    connect(editButton, &QPushButton::clicked, this, [this]() {
    int row = table->currentRow();
    if (row < 0 || row >= (int)currentList.size()) {
        QMessageBox::information(this, "No Selection", "Please select a contact to edit.");
        return;
    }
    
    qDebug() << "=== Edit button clicked ===";
    qDebug() << "Selected row:" << row;
    qDebug() << "Original contact ID:" << currentList[row].getId();
    qDebug() << "Original contact Name:" << QString::fromStdString(currentList[row].getName());
    
    ContactDialog dialog(currentList[row], this);
    int result = dialog.exec();
    qDebug() << "Dialog result:" << (result == QDialog::Accepted ? "Accepted" : "Rejected");
    
    if (result == QDialog::Accepted) {
        Contact updated = dialog.getContact();
        qDebug() << "Updated contact data:";
        qDebug() << "  ID:" << updated.getId();
        qDebug() << "  Name:" << QString::fromStdString(updated.getName());
        qDebug() << "  Surname:" << QString::fromStdString(updated.getSurname());
        qDebug() << "  Email:" << QString::fromStdString(updated.getEmail());
        qDebug() << "  Phones count:" << updated.getPhones().size();
        qDebug() << "  validate():" << updated.validate();
        
        for (const auto& p : updated.getPhones()) {
            qDebug() << "    Phone:" << QString::fromStdString(p.getFormatted()) << "valid:" << p.isValid();
        }
        
        bool updated_result = this->manager->updateContact(updated);
        qDebug() << "updateContact() returned:" << updated_result;
        
        auto all = this->manager->getAllContacts();
        qDebug() << "Total contacts after update:" << all.size();
        
        refreshTable(all);
    }
});

    connect(deleteButton, &QPushButton::clicked, this, [this]() {
        int row = table->currentRow();
        if (row < 0 || row >= currentList.size()) {
            QMessageBox::information(this, "No Selection", "Please select a contact to delete.");
            return;
        }
        auto reply = QMessageBox::question(this, "Confirm Delete",
            "Are you sure you want to delete this contact?",
            QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            this->manager->removeContact(currentList[row].getId());
            refreshTable(this->manager->getAllContacts());
        }
        });

    refreshTable(this->manager->getAllContacts());
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* searchRow = new QHBoxLayout();
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Search by name, surname, email...");
    searchButton = new QPushButton("Search", this);
    showAllButton = new QPushButton("Show all", this);
    searchRow->addWidget(searchEdit);
    searchRow->addWidget(searchButton);
    searchRow->addWidget(showAllButton);

    table = new QTableWidget(this);
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({ "ID", "Surname", "Name", "Patronymic", "Email", "Phones", "Birth date" });
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSortingEnabled(true);

    auto* buttonsRow = new QHBoxLayout();
    addButton = new QPushButton("Add", this);
    editButton = new QPushButton("Edit", this);
    deleteButton = new QPushButton("Delete", this);
    buttonsRow->addWidget(addButton);
    buttonsRow->addWidget(editButton);
    buttonsRow->addWidget(deleteButton);
    buttonsRow->addStretch();

    layout->addLayout(searchRow);
    layout->addWidget(table);
    layout->addLayout(buttonsRow);
    setCentralWidget(central);
    setWindowTitle("Phonebook");
    resize(900, 500);
}

void MainWindow::refreshTable(const std::vector<Contact>& list) {
    currentList = list;
    table->setSortingEnabled(false);
    table->setRowCount((int)list.size());

    for (int row = 0; row < (int)list.size(); ++row) {
        const Contact& c = list[row];

        std::string phones;
        for (const auto& p : c.getPhones()) {
            if (!phones.empty()) phones += ", ";
            phones += p.getFormatted();
        }

        table->setItem(row, 0, new QTableWidgetItem(QString::number(c.getId())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(c.getSurname())));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(c.getName())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(c.getPatronymic())));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(c.getEmail())));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(phones)));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(c.getBirthDate())));
    }

    table->setSortingEnabled(true);
}