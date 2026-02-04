#include "clientinfodialog.h"

ClientInfoDialog::ClientInfoDialog(QWidget *parent) : QDialog(parent){
    setWindowTitle("Client Information");

    nameEdit = new QLineEdit(this);
    testIdEdit = new QLineEdit(QString::number(QRandomGenerator::global()->bounded(100000, 999999)), this);
    dateEdit = new QDateEdit(QDate::currentDate(), this);
    dateEdit->setCalendarPopup(true);
    ageEdit = new QLineEdit(this);
    heightEdit = new QLineEdit(this);
    weightEdit = new QLineEdit(this);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow("Name:", nameEdit);
    formLayout->addRow("Test ID:", testIdEdit);
    formLayout->addRow("Date:", dateEdit);
    formLayout->addRow("Age:", ageEdit);
    formLayout->addRow("Height (cm):", heightEdit);
    formLayout->addRow("Weight (kg):", weightEdit);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addLayout(formLayout);
    layout->addWidget(buttons);
    setLayout(layout);
}

QString ClientInfoDialog::clientName() const { return nameEdit->text(); }
QString ClientInfoDialog::testID() const { return testIdEdit->text(); }
QDate ClientInfoDialog::testDate() const { return dateEdit->date(); }
int ClientInfoDialog::age() const { return ageEdit->text().toInt(); }
double ClientInfoDialog::height() const { return heightEdit->text().toDouble(); }
double ClientInfoDialog::weight() const { return weightEdit->text().toDouble(); }
