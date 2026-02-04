#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowIcon(QIcon(":/new/prefix1/icons/bodygravity.ico"));
    QApplication::setWindowIcon(QIcon(":/new/prefix1/icons/bodygravity.ico"));
    w.show();
    return a.exec();
}
