#include <iostream>
#include <windows.h>
#include <QApplication>
#include "MindMap.h"
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    // SetConsoleOutputCP(CP_UTF8);

    QApplication app(argc, argv);
    MainWindow w;
    w.show();

    return app.exec();
}