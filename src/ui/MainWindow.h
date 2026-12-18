#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <memory>
#include <vector>
#include "../models/Contact.h"
#include "../services/ContactManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(std::shared_ptr<ContactManager> manager, QWidget* parent = nullptr);

private:
    void setupUi();
    void refreshTable(const std::vector<Contact>& list);

    std::shared_ptr<ContactManager> manager;
    std::vector<Contact> currentList;

    QTableWidget* table;
    QLineEdit* searchEdit;
    QPushButton* searchButton;
    QPushButton* showAllButton;
    QPushButton* addButton;
    QPushButton* editButton;
    QPushButton* deleteButton;
};