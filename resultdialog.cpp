#include "resultdialog.h"
#include "ui_resultdialog.h"
#include <QTimer>

QString clientName="";

ResultDialog::ResultDialog(QWidget *parent): QDialog(parent), ui(new Ui::ResultDialog){
    ui->setupUi(this);

    ui->gBoxHeader->setStyleSheet(QString("#gBoxHeader { border: 1px solid %1; border-radius: 2px; }").arg("#499E91"));

    ui->frameWeight1->setStyleSheet(
        "#frameWeight1 { "
        "border-radius: 10px;"         // radius sudut
        "background-color: #499e91;"   // warna background
        "}"
    );

    ui->frameWeight2->setStyleSheet(
        "#frameWeight2 { "
        "border-radius: 10px;"         // radius sudut
        "background-color: #6ABDB5;"   // warna background
        "}"
    );

    ui->frameWeight3->setStyleSheet(
        "#frameWeight3 { "
        "border-radius: 10px;"         // radius sudut
        "background-color: #D88996;"   // warna background
        "}"
    );

    ui->frameWeight4->setStyleSheet(
        "#frameWeight4 { "
        "border-radius: 10px;"         // radius sudut
        "background-color: #C36B77;"   // warna background
        "}"
    );

    ui->frameWeight5->setStyleSheet(
        "#frameWeight5 { "
        "border-radius: 10px;"         // radius sudut
        "background-color: #D53F58;"   // warna background
        "}"
    );

    ui->frameWeight6->setStyleSheet(
        "#frameWeight6 { "
        "border: 2px solid #D3A0A1;"   // warna border"
        "border-radius: 10px;"         // radius sudut
        "background-color: #FFFFFF;"   // warna background
        "}"
    );

    ui->textWeight6->setStyleSheet(
        "#textWeight6 { "
        "color: #D3A0A1;"   // warna background
        "}"
    );

    ui->titleWeight6->setStyleSheet(
        "#titleWeight6 { "
        "color: #D3A0A1;"   // warna background
        "}"
    );

    ui->lblBodyInfo->setStyleSheet(
        "#lblBodyInfo { "
        "color: #ffffff;"
        "border: 2px solid #73c88e;"   // warna border
        "border-radius: 10px;"         // radius sudut
        "background-color: #499e91;"   // warna background
        "}"
    );

    ui->lblBodyAnalysis->setStyleSheet(
        "#lblBodyAnalysis { "
        "color: #ffffff;"
        "border: 2px solid #73c88e;"   // warna border
        "border-radius: 10px;"         // radius sudut
        "background-color: #499e91;"   // warna background
        "}"
    );

    ui->lblBodyChart->setStyleSheet(
        "#lblBodyChart { "
        "color: #ffffff;"
        "border: 2px solid #73c88e;"   // warna border
        "border-radius: 10px;"         // radius sudut
        "background-color: #499e91;"   // warna background
        "}"
    );

    ui->btnScreenshoot->setStyleSheet(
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

    ui->btnClose->setStyleSheet(
        "QPushButton {"
        "   background-color: #D53F58;"   // warna biru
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

    ui->progBarLeft->setStyleSheet(
        "#progBarLeft {"
        "   border: 2px solid grey;"
        "   border-radius: 5px;"
        "   text-align: center;"
        "}"
        "#progBarLeft::chunk {"
        "   background-color: #D53F58;"
        "}"
    );

    ui->progBarRight->setStyleSheet(
        "#progBarRight {"
        "   border: 2px solid grey;"
        "   border-radius: 5px;"
        "   text-align: center;"
        "}"
        "#progBarRight::chunk {"
        "   background-color: #D53F58;"
        "}"
    );

    ui->sliderBalance->setStyleSheet(
        "#sliderBalance::groove:horizontal {"
        "    border: 1px solid #999999;"
        "    height: 10px;"                // tebal track
        "    background: #cccccc;"         // abu-abu
        "    border-radius: 5px;"
        "}"
        "#sliderBalance::handle:horizontal {"
        "    background: #3a86ff;"         // warna buletan
        "    border: 1px solid #5c5c5c;"
        "    width: 24px;"                 // lebar buletan
        "    height: 24px;"                // tinggi buletan
        "    margin: -8px 0;"              // biar handle center di groove
        "    border-radius: 12px;"         // jadi bulat
        "}"
        "#sliderBalance::sub-page:horizontal {"
        "    background: #cccccc;"         // warna sebelum handle (abu juga)
        "    border-radius: 5px;"
        "}"
        "#sliderBalance::add-page:horizontal {"
        "    background: #cccccc;"         // warna sesudah handle (abu juga)
        "    border-radius: 5px;"
        "}"
    );

    ui->textWeight1->setText("~3");
    ui->textWeight2->setText("~6");
    ui->textWeight3->setText("~9");
    ui->textWeight4->setText("~12");
    ui->textWeight5->setText("~15");

    ui->sliderBalance->setAttribute(Qt::WA_TransparentForMouseEvents, true);

    connect(ui->btnScreenshoot, &QPushButton::clicked, this, &ResultDialog::saveScreenshot);

}

ResultDialog::~ResultDialog()
{
    delete ui;
}

void ResultDialog::setSourceChart(QChartView *chartView)
{

    sourceChartView = chartView;
    updateChartImage();  // langsung update sekali
}

void ResultDialog::updateChartImage(){
    if (!sourceChartView) return;

    QSize size = ui->lblChart->size();
    if (size.isEmpty()) size = QSize(600, 500);

    QPixmap pix(size);
    pix.fill(Qt::transparent);

    QPainter painter(&pix);
    sourceChartView->render(&painter);
    painter.end();

    ui->lblChart->setPixmap(
        pix.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation)
    );
}

void ResultDialog::showResult(){
    this->show();
}

void ResultDialog::showEvent(QShowEvent *event){
    QDialog::showEvent(event);
    updateChartImage();  // ambil pertama kali saat tampil
}

void ResultDialog::resizeEvent(QResizeEvent *event){
    QDialog::resizeEvent(event);

    updateChartImage();  // update gambar tiap resize
}

void ResultDialog::setClientData(const QString &name,
                                 const QString &id,
                                 const QDate &date,
                                 int age,
                                 int height,
                                 int weight,
                                 double weightLeft,
                                 double weightRight)
{
    // --- Teks informasi client ---
    ui->textName->setText(name);
    ui->textID->setText(id);
    ui->textDate->setText(date.toString("dd/MM/yyyy"));
    ui->textAge->setText(QString::number(age));
    ui->textHeight->setText(QString::number(height));
    ui->textWeight->setText(QString::number(weight));

    // --- Hitung selisih & total ---
    double selisih = qAbs(weightLeft - weightRight);
    double total   = weightLeft + weightRight;

    clientName= name;
    ui->textWeight6->setText(
        QString("%1 / %2 Kg")
            .arg(selisih, 0, 'f', 2)   // selisih dengan 2 desimal
            .arg(total,    0, 'f', 0)  // total bulat
        );

    // ==============================
    // 🚀 ProgressBar Left
    // ==============================
    ui->progBarLeft->setMaximum(static_cast<int>(total));
    ui->progBarLeft->setValue(static_cast<int>(weightLeft));

    {
        int val     = ui->progBarLeft->value();
        int max     = ui->progBarLeft->maximum();
        int percent = (max > 0) ? (100 * val / max) : 0;

        QString color;
        if (percent < 50)       color = "#3add36"; // hijau
        else if (percent < 80)  color = "#ffcc00"; // kuning
        else                    color = "#e63946"; // merah

        QString style =
            "QProgressBar {"
            "   border: 1px solid gray;"
            "   border-radius: 5px;"
            "   text-align: center;"
            "   background: #f0f0f0;"
            "   color: black;"          // warna teks
            "   font-weight: bold;"
            "}"
            "QProgressBar::chunk {"
            "   background-color: " + color + ";"
                      "   border-radius: 5px;"
                      "}";

        ui->progBarLeft->setStyleSheet(style);

        // Tampilkan nilai Kg di tengah
        ui->progBarLeft->setFormat(QString("%1 Kg").arg(weightLeft, 0, 'f', 1));
    }

    // ==============================
    // 🚀 ProgressBar Right
    // ==============================
    ui->progBarRight->setMaximum(static_cast<int>(total));
    ui->progBarRight->setValue(static_cast<int>(weightRight));

    {
        int val     = ui->progBarRight->value();
        int max     = ui->progBarRight->maximum();
        int percent = (max > 0) ? (100 * val / max) : 0;

        QString color;
        if (percent < 50)       color = "#3add36"; // hijau
        else if (percent < 80)  color = "#ffcc00"; // kuning
        else                    color = "#e63946"; // merah

        QString style =
            "QProgressBar {"
            "   border: 1px solid gray;"
            "   border-radius: 5px;"
            "   text-align: center;"
            "   background: #f0f0f0;"
            "   color: black;"
            "   font-weight: bold;"
            "}"
            "QProgressBar::chunk {"
            "   background-color: " + color + ";"
                      "   border-radius: 5px;"
                      "}";

        ui->progBarRight->setStyleSheet(style);

        // Tampilkan nilai Kg di tengah
        ui->progBarRight->setFormat(QString("%1 Kg").arg(weightRight, 0, 'f', 1));
    }

    double diff = weightRight - weightLeft;   // 🔄 dibalik
    int sliderPos = 0;
    if (total > 0) {
        sliderPos = static_cast<int>((diff / total) * 100);
        // -100 (full kiri), 0 (tengah), +100 (full kanan)
    }
    ui->sliderBalance->setRange(-100, 100);
    ui->sliderBalance->setValue(sliderPos);
}

/*
void ResultDialog::setClientData(const QString &name,
                                 const QString &id,
                                 const QDate &date,
                                 int age,
                                 int height,
                                 int weight,
                                 double weightLeft,
                                 double weightRight){

    ui->textName->setText(name);
    ui->textID->setText(id);
    ui->textDate->setText(date.toString());
    ui->textAge->setText(QString::number(age));
    ui->textHeight->setText(QString::number(height));
    ui->textWeight->setText(QString::number(weight));

    //ui->textWeight1->setText(QString::number(weightLeft));
    //ui->textWeight2->setText(QString::number(weightRight));

    double selisih = qAbs(weightLeft - weightRight);
    double total = weightLeft + weightRight;
    ui->textWeight6->setText(QString::number(selisih, 'f', 2) +"/"+ QString::number(total,'f',0)); // 2 angka di belakang koma

    ui->progBarLeft->setMaximum(static_cast<int>(weightLeft + weightRight));
    ui->progBarLeft->setValue(static_cast<int>(weightLeft));

    ui->progBarRight->setMaximum(static_cast<int>(weightLeft + weightRight));
    ui->progBarRight->setValue(static_cast<int>(weightRight));

    // ✅ Slider keseimbangan kiri/kanan
    double diff = weightLeft - weightRight;
    int sliderPos = 0;
    if (total > 0) {
        sliderPos = static_cast<int>((diff / total) * 100);
        // -100 (full kanan), 0 (seimbang), +100 (full kiri)
    }
    ui->sliderBalance->setRange(-100, 100);
    ui->sliderBalance->setValue(sliderPos);
}

*/

void ResultDialog::setChartImage(const QPixmap &pix){
    // optionally scale-to-fit label while keeping aspect ratio
    ui->lblChart->setPixmap(pix.scaled(ui->lblChart->size(),
                                          Qt::KeepAspectRatio,
                                          Qt::SmoothTransformation));
}

void ResultDialog::saveScreenshot() {
    // Sembunyikan tombol agar tidak ikut terscreenshot (opsional)
    ui->btnScreenshoot->setVisible(false);
    qApp->processEvents();

    QPixmap shot = this->grab();

    ui->btnScreenshoot->setVisible(true);
    qApp->processEvents();

    // 🔹 Bersihkan nama client dari karakter ilegal
    QString safeName = clientName;
    safeName.replace(QRegularExpression("[\\\\/:*?\"<>|]"), "_");  // ganti simbol ilegal dengan "_"
    safeName.replace(" ", "_"); // ganti spasi dengan underscore

    // 🔹 Default path ke folder Pictures
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);

    // 🔹 Nama file default
    QString defaultFile = QString("%1/%2_result.png").arg(defaultPath, safeName);

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save Screenshot",
        defaultFile,
        "Images (*.png *.jpg)"
        );

    if (fileName.isEmpty()) return;

    if (shot.save(fileName)) {
        QMessageBox::information(this, "Screenshot",
                                 QString("Screenshot berhasil disimpan:\n%1").arg(fileName));
    } else {
        QMessageBox::warning(this, "Screenshot", "Gagal menyimpan screenshot.");
    }
}

/*
void ResultDialog::saveScreenshot(){
    // Sembunyikan tombol agar tidak ikut terscreenshot (opsional)
    ui->btnScreenshoot->setVisible(false);
    qApp->processEvents();

    QPixmap shot = this->grab();

    ui->btnScreenshoot->setVisible(true);
    qApp->processEvents();

    QString fileName = QFileDialog::getSaveFileName(this, "Save Screenshot",
                                                    QString("result%1.png").arg(clientName), "Images (*.png *.jpg)");
    if (fileName.isEmpty()) return;

    if (shot.save(fileName)) {
        QMessageBox::information(this, "Screenshot", "Screenshot saved successfully!");
    } else {
        QMessageBox::warning(this, "Screenshot", "Failed to save screenshot.");
    }
}
*/

void ResultDialog::on_btnClose_clicked()
{
    this->close();
}

