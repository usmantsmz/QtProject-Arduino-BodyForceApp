#ifndef CLIENTINFODIALOG_H
#define CLIENTINFODIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QRandomGenerator>
#include <QLabel>

class ClientInfoDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ClientInfoDialog(QWidget *parent = nullptr);

    QString clientName() const;
    QString testID() const;
    QDate testDate() const;
    int age() const;
    double height() const;
    double weight() const;

private:
    QLineEdit *nameEdit;
    QLineEdit *testIdEdit;
    QDateEdit *dateEdit;
    QLineEdit *ageEdit;
    QLineEdit *heightEdit;
    QLineEdit *weightEdit;
};

#endif // CLIENTINFODIALOG_H
