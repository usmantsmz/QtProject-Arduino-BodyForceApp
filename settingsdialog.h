#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QObject>
#include <QDialog>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QSerialPortInfo>
#include <QVBoxLayout>
#include <QLabel>
#include <QSettings>
#include <QPushButton>

class SettingsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    QString selectedPort() const;
    int selectedBaudRate() const;
private slots:
    void refreshPorts();
private:
    QComboBox *portCombo;
    QComboBox *baudCombo;
    QPushButton *refreshBtn;
};

#endif // SETTINGSDIALOG_H
