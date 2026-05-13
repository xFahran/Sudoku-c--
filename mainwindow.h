#pragma once
#include "qt_silenced_includes.h"
#include <array>
#include <cstdint>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QTableWidgetItem;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Rendre Grid public pour l'utiliser dans des helpers hors classe
    using Grid = std::array<std::array<uint8_t, 9>, 9>;

private slots:
    void onSolve();
    void onClear();
    void onExample();

private:
    Ui::MainWindow *ui;
    std::array<std::array<bool, 9>, 9> given{};

    // Helpers UI
    void setupTable();
    QTableWidgetItem* makeItem() const;
    void setStatusInfo(const QString &msg) const;
    void setStatusWarn(const QString &msg) const;
    void setStatusError(const QString &msg) const;

    // I/O grille
    Grid readGrid(bool &ok, QString &err) const;
    void writeGrid(const Grid &grid);
    void markGivensFromTable();
    void applyGivenFonts();

    // Validation + exemples
    static Grid randomExample();
};
