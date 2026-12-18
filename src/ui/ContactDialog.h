#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QListWidget>
#include "../models/Contact.h"

class ContactDialog : public QDialog {
    Q_OBJECT
public:
    explicit ContactDialog(QWidget* parent = nullptr);
    explicit ContactDialog(const Contact& contact, QWidget* parent = nullptr);

    Contact getContact() const;

private:
    void setupUi();
    void loadContact(const Contact& contact);
    bool validateAndAccept();

    QLineEdit* nameEdit;
    QLineEdit* surnameEdit;
    QLineEdit* patronymicEdit;
    QLineEdit* emailEdit;
    QLineEdit* addressEdit;
    QDateEdit* birthDateEdit;
    QLineEdit* phoneEdit;
    QListWidget* phonesList;

    Contact originalContact;
    bool isEditing;
};