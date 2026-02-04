#ifndef RESULTDIALOG_H
#define RESULTDIALOG_H

#include <QDialog>
#include <QChart>
#include <QChartView>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QScreen>
#include <QRegularExpression>
#include <QStandardPaths>

namespace Ui {
class ResultDialog;
}

class ResultDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ResultDialog(QWidget *parent = nullptr);
    ~ResultDialog();

    void showResult();
    void setClientData(const QString &name,
                       const QString &id,
                       const QDate &date,
                       int age,
                       int height,
                       int weight,
                       double weightLeft,
                       double weightRight);

    void setChart(QChart *sourceChart);
    void setChartImage(const QPixmap &pix);
    void saveScreenshot();
    void setSourceChart(QChartView *chartView);

private slots:
    void showEvent(QShowEvent *event); // supaya screenshot dilakukan setelah dialog tampil
    void updateChartImage();
    void resizeEvent(QResizeEvent *event);
    void on_btnClose_clicked();

private:
    Ui::ResultDialog *ui;
    QChartView *sourceChartView;   // chart asli

};

#endif // RESULTDIALOG_H
