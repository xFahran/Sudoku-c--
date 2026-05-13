#pragma once

// On coupe uniquement le bruit Qt (MinGW + -Wconversion/-Wsign-conversion)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wsign-conversion"
#endif

// QtCore
#include <QElapsedTimer>
#include <QRegularExpression>
#include <QRandomGenerator>

// QtGui
#include <QFontDatabase>
#include <QPainter>

// QtWidgets
#include <QApplication>          // <<< nécessaire pour main.cpp
#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QLineEdit>
#include <QShortcut>
#include <QStyledItemDelegate>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
