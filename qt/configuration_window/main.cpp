#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setStyle("Fusion");  
    QFile style_file(":/style.qss");
    if (style_file.open(QIODevice::ReadOnly | QIODevice::Text))
        a.setStyleSheet(QString::fromUtf8(style_file.readAll()));
    MainWindow w;
    w.show();
    return a.exec();
}
