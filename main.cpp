#include "qt_silenced_includes.h"
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Sudoku");
    QApplication::setOrganizationName("coolraoul");
    QApplication::setApplicationVersion("1.0.0");

    MainWindow w;
    w.show();
    return app.exec();
}
