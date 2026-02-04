#include "settingsdialog.h"

SettingsDialog::SettingsDialog(QWidget *parent): QDialog(parent) {
    setWindowTitle("Serial Settings");

    portCombo = new QComboBox(this);
    baudCombo = new QComboBox(this);

    // tombol refresh
    QPushButton *refreshBtn = new QPushButton("Refresh", this);
    connect(refreshBtn, &QPushButton::clicked, this, &SettingsDialog::refreshPorts);

    // Fill ports
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
        portCombo->addItem(info.portName());

    refreshPorts();

    // Fill baud rates
    baudCombo->addItems({"9600", "19200", "38400", "57600", "115200"});

    // Load previous settings
    QSettings settings;
    QString lastPort = settings.value("serial/port", "").toString();
    int lastBaud = settings.value("serial/baud", 115200).toInt();

    int portIndex = portCombo->findText(lastPort);
    if (portIndex >= 0) portCombo->setCurrentIndex(portIndex);

    int baudIndex = baudCombo->findText(QString::number(lastBaud));
    if (baudIndex >= 0) baudCombo->setCurrentIndex(baudIndex);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Port:"));
    layout->addWidget(portCombo);
    layout->addWidget(refreshBtn);
    layout->addWidget(new QLabel("Baud Rate:"));
    layout->addWidget(baudCombo);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    layout->addWidget(buttons);
    setLayout(layout);
}

void SettingsDialog::refreshPorts()
{
    portCombo->clear();
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
        portCombo->addItem(info.portName());
}

QString SettingsDialog::selectedPort() const
{
    return portCombo->currentText();
}

int SettingsDialog::selectedBaudRate() const
{
    return baudCombo->currentText().toInt();
}
