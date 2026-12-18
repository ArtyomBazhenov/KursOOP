#include "ContactDialog.h"
#include "../services/Validator.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QDate>
#include <QLabel>

ContactDialog::ContactDialog(QWidget* parent)
    : QDialog(parent), isEditing(false) {
    setupUi();
}

ContactDialog::ContactDialog(const Contact& contact, QWidget* parent)
    : QDialog(parent), originalContact(contact), isEditing(true) {
    setupUi();
    loadContact(contact);
}

void ContactDialog::setupUi() {
    setWindowTitle(isEditing ? "Edit Contact" : "Add Contact");
    auto* mainLayout = new QVBoxLayout(this);

    auto* formLayout = new QFormLayout();
    nameEdit = new QLineEdit(this);
    surnameEdit = new QLineEdit(this);
    patronymicEdit = new QLineEdit(this);
    emailEdit = new QLineEdit(this);
    addressEdit = new QLineEdit(this);
    birthDateEdit = new QDateEdit(QDate::currentDate(), this);
    birthDateEdit->setMaximumDate(QDate::currentDate());
    birthDateEdit->setCalendarPopup(true);

    formLayout->addRow("Name:", nameEdit);
    formLayout->addRow("Surname:", surnameEdit);
    formLayout->addRow("Patronymic:", patronymicEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Address:", addressEdit);
    formLayout->addRow("Birth date:", birthDateEdit);
    mainLayout->addLayout(formLayout);

    mainLayout->addWidget(new QLabel("Phones:", this));
    phonesList = new QListWidget(this);
    mainLayout->addWidget(phonesList);

    auto* phoneLayout = new QHBoxLayout();
    phoneEdit = new QLineEdit(this);
    phoneEdit->setPlaceholderText("+7...");
    auto* addPhoneBtn = new QPushButton("Add Phone", this);
    auto* removePhoneBtn = new QPushButton("Remove Selected", this);

    phoneLayout->addWidget(phoneEdit);
    phoneLayout->addWidget(addPhoneBtn);
    phoneLayout->addWidget(removePhoneBtn);
    mainLayout->addLayout(phoneLayout);

    connect(addPhoneBtn, &QPushButton::clicked, this, [this]() {
        QString text = phoneEdit->text().trimmed();
        if (text.isEmpty()) return;
        if (!Validator::checkPhone(text.toStdString())) {
            QMessageBox::warning(this, "Invalid Phone", "Please enter a valid phone number.");
            return;
        }
        phonesList->addItem(text);
        phoneEdit->clear();
        });

    connect(removePhoneBtn, &QPushButton::clicked, this, [this]() {
        int row = phonesList->currentRow();
        if (row >= 0) {
            auto item = phonesList->takeItem(row);
            if (item) delete item;
        }
        });

    auto* buttonsLayout = new QHBoxLayout();
    auto* okBtn = new QPushButton("OK", this);
    auto* cancelBtn = new QPushButton("Cancel", this);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(okBtn);
    buttonsLayout->addWidget(cancelBtn);
    mainLayout->addLayout(buttonsLayout);

    connect(okBtn, &QPushButton::clicked, this, &ContactDialog::validateAndAccept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void ContactDialog::loadContact(const Contact& contact) {
    nameEdit->setText(QString::fromStdString(contact.getName()));
    surnameEdit->setText(QString::fromStdString(contact.getSurname()));
    patronymicEdit->setText(QString::fromStdString(contact.getPatronymic()));
    emailEdit->setText(QString::fromStdString(contact.getEmail()));
    addressEdit->setText(QString::fromStdString(contact.getAddress()));

    if (contact.getBirthDay() != 0) {
        birthDateEdit->setDate(QDate(contact.getBirthYear(), contact.getBirthMonth(), contact.getBirthDay()));
    }

    for (const auto& p : contact.getPhones()) {
        phonesList->addItem(QString::fromStdString(p.getFormatted()));
    }
}

bool ContactDialog::validateAndAccept() {
    if (!Validator::checkName(nameEdit->text().toStdString())) {
        QMessageBox::warning(this, "Invalid Name", "Please enter a valid name.");
        return false;
    }
    if (!Validator::checkName(surnameEdit->text().toStdString())) {
        QMessageBox::warning(this, "Invalid Surname", "Please enter a valid surname.");
        return false;
    }
    if (!Validator::checkEmail(emailEdit->text().toStdString())) {
        QMessageBox::warning(this, "Invalid Email", "Please enter a valid email.");
        return false;
    }
    if (phonesList->count() == 0) {
        QMessageBox::warning(this, "No Phones", "Please add at least one phone number.");
        return false;
    }
    accept();
    return true;
}

Contact ContactDialog::getContact() const {
    Contact result;
    if (isEditing) {
        result.setId(originalContact.getId());
    }
    result.setName(nameEdit->text().toStdString());
    result.setSurname(surnameEdit->text().toStdString());
    result.setPatronymic(patronymicEdit->text().toStdString());
    result.setEmail(emailEdit->text().toStdString());
    result.setAddress(addressEdit->text().toStdString());

    QDate d = birthDateEdit->date();
    result.setBirthDate(d.day(), d.month(), d.year());

    for (int i = 0; i < phonesList->count(); ++i) {
        result.addPhone(Phone(phonesList->item(i)->text().toStdString()));
    }
    return result;
}