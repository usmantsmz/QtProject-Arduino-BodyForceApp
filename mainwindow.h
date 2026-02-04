#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QSerialPort>
#include <QDate>
#include <QMessageBox>
#include "settingsdialog.h"
#include <QInputDialog>
#include <QFileDialog>
#include <QFile>
#include <QPdfWriter>
#include "clientinfodialog.h"
#include "resultdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void readSerialData();
    void openSettings();
    void connectSerial();
    void disconnectSerial();

    void exportLogToCSV();       // ✅ Export log
    void clearLog();             // ✅ Clear log
    void clearChart();           // ✅ Clear chart

    void openClientInfo();  // menu input client inf

    void startChart();
    void stopChart();
    void sendTare();
    void clearClientInfo();
    void openResultForm();
private:
    Ui::MainWindow *ui;

    void setupChart();
    void loadSettings();
    void saveSettings();

    QChartView *chartView;
    bool chartActive = false;       // ✅ Untuk Start/Stop chart
    QChart *chart;         // langsung QChart
    QLineSeries *series1;
    QLineSeries *series2;
    QValueAxis *axisX;
    QValueAxis *axisY;

    ResultDialog *result;

    // QLabel *nameLabel;
    // QLabel *testIdLabel;
    // QLabel *dateLabel;
    // QLabel *ageLabel;
    // QLabel *heightLabel;
    // QLabel *weightLabel;
    // QLabel *scale1Label;
    // QLabel *scale2Label;

    QSerialPort *serial;
    //QTextEdit *logText;
    //QLabel *statusLabel;

    SettingsDialog *settingsDialog;

    QString lastPort;
    int lastBaud;

    QString clientName;
    QString testID;
    QDate testDate;
    int clientAge;
    double clientHeight;
    double clientWeight;
    double weightLeft;
    double weightRight;

    qint64 dataIndex = 0;   // supaya bisa terus naik tanpa reset
    const int maxPoints = 1000;  // buffer sliding window
};
#endif // MAINWINDOW_H
