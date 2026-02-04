#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent),
    chart(new QChart),
    series1(new QLineSeries),
    series2(new QLineSeries),
    axisX(new QValueAxis),
    axisY(new QValueAxis),
    serial(new QSerialPort(this)),
    ui(new Ui::MainWindow){
    ui->setupUi(this);
    ui->toolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    QFont scaleFont;
    scaleFont.setPointSize(12);
    scaleFont.setBold(true);

    setupChart();

    ui->newButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #0078D7;"   // warna biru
        "   color: white;"                // teks putih
        "   border: 2px solid #005999;"   // border biru tua
        "   border-radius: 8px;"          // sudut membulat
        "   padding: 6px 12px;"           // jarak dalam
        "   font-weight: bold;"           // teks tebal
        "}"
        "QPushButton:hover {"
        "   background-color: #005999;"   // saat hover
        "}"
        "QPushButton:pressed {"
        "   background-color: #003f73;"   // saat ditekan
        "   border: 2px solid #001f3f;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;"   // tombol disable
        "   color: #666666;"
        "   border: 2px solid #aaaaaa;"
        "}"
    );

    ui->startButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #8ac926;"   // warna biru
        "   color: white;"                // teks putih
        "   border-radius: 8px;"          // sudut membulat
        "   padding: 6px 12px;"           // jarak dalam
        "   font-weight: bold;"           // teks tebal
        "}"
        "QPushButton:hover {"
        "   background-color: #005999;"   // saat hover
        "}"
        "QPushButton:pressed {"
        "   background-color: #003f73;"   // saat ditekan
        "   border: 2px solid #001f3f;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;"   // tombol disable
        "   color: #666666;"
        "   border: 2px solid #aaaaaa;"
        "}"
    );

    ui->stopButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #e51022;"   // warna biru
        "   color: white;"                // teks putih
        "   border-radius: 8px;"          // sudut membulat
        "   padding: 6px 12px;"           // jarak dalam
        "   font-weight: bold;"           // teks tebal
        "}"
        "QPushButton:hover {"
        "   background-color: #005999;"   // saat hover
        "}"
        "QPushButton:pressed {"
        "   background-color: #003f73;"   // saat ditekan
        "   border: 2px solid #001f3f;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;"   // tombol disable
        "   color: #666666;"
        "   border: 2px solid #aaaaaa;"
        "}"
    );

    ui->resultButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #8d98a7;"   // warna biru
        "   color: white;"                // teks putih
        "   border-radius: 8px;"          // sudut membulat
        "   padding: 6px 12px;"           // jarak dalam
        "   font-weight: bold;"           // teks tebal
        "}"
        "QPushButton:hover {"
        "   background-color: #005999;"   // saat hover
        "}"
        "QPushButton:pressed {"
        "   background-color: #003f73;"   // saat ditekan
        "   border: 2px solid #001f3f;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #cccccc;"   // tombol disable
        "   color: #666666;"
        "   border: 2px solid #aaaaaa;"
        "}"
    );

    connect(ui->clearClientButton, &QPushButton::clicked, this, &MainWindow::clearClientInfo);
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::startChart);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::stopChart);
    connect(ui->tareButton, &QPushButton::clicked, this, &MainWindow::sendTare);
    connect(ui->resultButton, &QPushButton::clicked, this, &MainWindow::openResultForm);
    connect(ui->actionInputClient, &QAction::triggered, this, &MainWindow::openClientInfo);
    connect(ui->actionExportLog, &QAction::triggered, this, &MainWindow::exportLogToCSV);
    connect(ui->actionClearLog, &QAction::triggered, this, &MainWindow::clearLog);
    connect(ui->actionClearChart, &QAction::triggered, this, &MainWindow::clearChart);
    connect(ui->actionSetting, &QAction::triggered, this, &MainWindow::openSettings);
    connect(ui->actionConnect, &QAction::triggered, this, &MainWindow::connectSerial);
    connect(ui->actionDisconnect, &QAction::triggered, this, &MainWindow::disconnectSerial);
    connect(serial, &QSerialPort::readyRead, this, &MainWindow::readSerialData);

    settingsDialog = new SettingsDialog(this);

    loadSettings();
    if (!lastPort.isEmpty())
        connectSerial();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupChart()
{
    chart->setTitle("Real-time Serial Data");
    series1->setName("Left");
    series2->setName("Right");

    chart->addSeries(series1);
    chart->addSeries(series2);

    axisX->setRange(0, 500);
    axisX->setTitleText("Samples");
    axisY->setRange(0, 1000);
    axisY->setTitleText("Value(Kg)");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series1->attachAxis(axisX);
    series1->attachAxis(axisY);
    series2->attachAxis(axisX);
    series2->attachAxis(axisY);

    // ✅ Buat chartView di sini
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setRubberBand(QChartView::RectangleRubberBand); // bisa zoom X & Y

    ui->frameChart->addWidget(chartView);
}

void MainWindow::sendTare()
{
    if (!serial->isOpen())
    {
        QMessageBox::warning(this, "Error", "Serial not connected!");
        return;
    }

    // Bisa pilih: tare1, tare2, atau tareall
    QStringList options = {"tare1", "tare2", "tareall"};
    bool ok;
    QString choice = QInputDialog::getItem(this, "Select Tare",
                                           "Choose tare option:",
                                           options, 0, false, &ok);
    if (ok && !choice.isEmpty())
    {
        serial->write(choice.toUtf8() + "\n");
        QMessageBox::information(this, "Calibration",
                                 choice + " command sent to Arduino.");
    }
}

void MainWindow::clearClientInfo()
{
    clientName.clear();
    testID.clear();
    testDate = QDate();
    clientAge = 0;
    clientHeight = 0;
    clientWeight = 0;

    ui->textName->clear();
    ui->textID->clear();
    ui->textDate->clear();
    ui->textAge->clear();
    ui->textHeight->clear();
    ui->textWeight->clear();

    QMessageBox::information(this, "Client Info", "Client information cleared.");
}

void MainWindow::startChart(){

    if (serial->isOpen())
    {
        serial->write("start\n");   // ✅ kirim ke Arduino
        chartActive = true;
        QMessageBox::information(this, "Chart", "Chart data display started.");
    }
    else
    {
        QMessageBox::warning(this, "Error", "Serial not connected!");
    }
}

void MainWindow::stopChart()
{
    if (serial->isOpen())
    {
        serial->write("stop\n");    // ✅ kirim ke Arduino
        chartActive = false;
        QMessageBox::information(this, "Chart", "Chart data display stopped.");
    }
    else
    {
        QMessageBox::warning(this, "Error", "Serial not connected!");
    }
}

void MainWindow::readSerialData()
{
    static QByteArray buffer;
    buffer.append(serial->readAll());

    while (buffer.contains('\n'))
    {
        int idx = buffer.indexOf('\n');
        QByteArray line = buffer.left(idx).trimmed();
        buffer.remove(0, idx + 1);

        ui->logEdit->append(line);

        if (chartActive)
        {
            QList<QByteArray> parts = line.split(',');
            if (parts.size() == 2)
            {
                bool ok1, ok2;
                weightLeft = parts[0].toDouble(&ok1);
                weightRight = parts[1].toDouble(&ok2);

                ui->textScaleLeft->setText(QString("%1 Kg").arg(weightLeft, 0, 'f', 1));
                ui->textScaleRight->setText(QString("%1 Kg").arg(weightRight, 0, 'f', 1));

                if (ok1 && ok2) {
                    double selisih = qAbs(weightLeft - weightRight);
                    ui->textWeightDiff->setText(QString("%1 Kg").arg(selisih, 0, 'f', 1));

                    // ✅ hitung total
                    double total = weightLeft + weightRight;
                    ui->textWeightTotal->setText(QString("%1 Kg").arg(total, 0, 'f', 1));

                    // Tambahkan titik baru
                    series1->append(dataIndex, weightLeft);
                    series2->append(dataIndex, weightRight);
                    dataIndex++;

                    // Geser axisX agar selalu nampilin maxPoints terakhir
                    if (dataIndex > maxPoints)
                        axisX->setRange(dataIndex - maxPoints, dataIndex);

                    // Buang titik lama biar grafik tetap ringan
                    if (series1->count() > maxPoints)
                        series1->remove(0);
                    if (series2->count() > maxPoints)
                        series2->remove(0);

                    // === 🚀 AUTO SCALE Y AXIS ===
                    qreal minY = std::numeric_limits<qreal>::max();
                    qreal maxY = std::numeric_limits<qreal>::min();

                    // cek series1
                    for (const QPointF &p : series1->pointsVector()) {
                        if (p.y() < minY) minY = p.y();
                        if (p.y() > maxY) maxY = p.y();
                    }
                    // cek series2
                    for (const QPointF &p : series2->pointsVector()) {
                        if (p.y() < minY) minY = p.y();
                        if (p.y() > maxY) maxY = p.y();
                    }

                    // Tambahkan margin biar tidak mepet
                    qreal margin = (maxY - minY) * 0.1;
                    if (margin == 0) margin = 1.0; // kalau datanya sama semua
                    axisY->setRange(minY - margin, maxY + margin);
                }
            }
        }
    }
}

/*
void MainWindow::readSerialData()
{
    static QByteArray buffer;
    buffer.append(serial->readAll());

    while (buffer.contains('\n'))
    {
        int idx = buffer.indexOf('\n');
        QByteArray line = buffer.left(idx).trimmed();
        buffer.remove(0, idx + 1);

        ui->logEdit->append(line);

        if (chartActive)
        {
            QList<QByteArray> parts = line.split(',');
            if (parts.size() == 2)
            {
                bool ok1, ok2;
                weightLeft = parts[0].toDouble(&ok1);
                weightRight = parts[1].toDouble(&ok2);

                ui->textScaleLeft->setText(QString("%1 Kg").arg(weightLeft, 0, 'f', 2));
                ui->textScaleRight->setText(QString("%1 Kg").arg(weightRight, 0, 'f', 2));

                if (ok1 && ok2){
                    double selisih = qAbs(weightLeft - weightRight);
                    ui->textWeightDiff->setText(QString("%1 Kg").arg(selisih, 0, 'f', 2));

                    // ✅ hitung total
                    double total = weightLeft + weightRight;
                    ui->textWeightTotal->setText(QString("%1 Kg").arg(total, 0, 'f', 2));

                    // Tambahkan titik baru
                    series1->append(dataIndex, weightLeft);
                    series2->append(dataIndex, weightRight);
                    dataIndex++;

                    // Geser axisX agar selalu nampilin maxPoints terakhir
                    if (dataIndex > maxPoints)
                        axisX->setRange(dataIndex - maxPoints, dataIndex);

                    // Buang titik lama biar grafik tetap ringan
                    if (series1->count() > maxPoints)
                        series1->remove(0);
                    if (series2->count() > maxPoints)
                        series2->remove(0);
                }
            }
        }
    }
}
*/

void MainWindow::openSettings()
{
    if (settingsDialog->exec() == QDialog::Accepted)
    {
        lastPort = settingsDialog->selectedPort();
        lastBaud = settingsDialog->selectedBaudRate();
        saveSettings();
    }
}

void MainWindow::connectSerial()
{
    if (!lastPort.isEmpty())
    {
        serial->setPortName(lastPort);
        serial->setBaudRate(lastBaud);

        if (serial->open(QIODevice::ReadWrite))
        {
            QMessageBox::information(this, "Connected", "Serial connected successfully!");
            ui->textStatus->setText("Connected: " + lastPort);
        }
        else
        {
            QMessageBox::warning(this, "Error", "Failed to open serial port!");
            ui->textStatus->setText("Disconnected");
        }
    }
    else
    {
        QMessageBox::warning(this, "Error", "Please configure settings first!");
    }
}

void MainWindow::disconnectSerial()
{
    if (serial->isOpen())
    {
        serial->close();
        QMessageBox::information(this, "Disconnected", "Serial disconnected.");
    }
    ui->textStatus->setText("Disconnected");
}

void MainWindow::exportLogToCSV()
{
    if (clientName.isEmpty() || testID.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please input client information first!");
        return;
    }

    QString fileName = QString("%1_%2.csv").arg(clientName).arg(testID);
    QString filePath = QFileDialog::getSaveFileName(this, "Export Log", fileName, "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);

        out << "Name," << clientName << "\n";
        out << "Test ID," << testID << "\n";
        out << "Date," << testDate.toString("yyyy-MM-dd") << "\n";
        out << "Age," << clientAge << "\n";
        out << "Height(cm)," << clientHeight << "\n";
        out << "Weight(kg)," << clientWeight << "\n\n";
        out << "Index,Data1,Data2\n";

        QString log = ui->logEdit->toPlainText();
        QStringList lines = log.split('\n');

        int index = 0;
        for (const QString &line : lines)
        {
            if (!line.trimmed().isEmpty())
                out << index++ << "," << line << "\n";
        }

        file.close();
        QMessageBox::information(this, "Export", "Log and client info exported successfully!");
    }
    else
    {
        QMessageBox::warning(this, "Error", "Failed to export log.");
    }
}

void MainWindow::openResultForm(){
    ResultDialog *result = new ResultDialog(this);
    result->setSourceChart(this->chartView);
    result->setClientData(clientName, testID, testDate,
                          clientAge, clientHeight, clientWeight, weightLeft, weightRight);

    // Ambil snapshot chart dari QChartView yang ada di MainWindow
    QPixmap chartPix = chartView->grab();     // <- ini kunci
    result->setChartImage(chartPix);
    result->show();
}


void MainWindow::clearLog()
{
    ui->logEdit->clear();
}

void MainWindow::clearChart()
{
    series1->clear();
    series2->clear();
    dataIndex = 0;
    axisX->setRange(0, 100);
}

void MainWindow::loadSettings()
{
    QSettings settings;
    lastPort = settings.value("serial/port", "").toString();
    lastBaud = settings.value("serial/baud", 115200).toInt();
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue("serial/port", lastPort);
    settings.setValue("serial/baud", lastBaud);
}

void MainWindow::openClientInfo(){
    ClientInfoDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
    {
        clientName = dialog.clientName();
        testID = dialog.testID();
        testDate = dialog.testDate();
        clientAge = dialog.age();
        clientHeight = dialog.height();
        clientWeight = dialog.weight();

        ui->textName->setText("Name: " + clientName);
        ui->textID->setText("Test ID: " + testID);
        ui->textDate->setText("Date: " + testDate.toString("yyyy-MM-dd"));
        ui->textAge->setText("Age: " + QString::number(clientAge));
        ui->textHeight->setText("Height: " + QString::number(clientHeight) + " cm");
        ui->textWeight->setText("Weight: " + QString::number(clientWeight) + " kg");

        QMessageBox::information(this, "Client Info", "Client info saved successfully!");
    }
}

