/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTableWidget *table;
    QHBoxLayout *controlsLayout;
    QPushButton *btnSolve;
    QPushButton *btnClear;
    QPushButton *btnSample;
    QSpacerItem *spacer;
    QLabel *lblStatus;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(972, 573);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        table = new QTableWidget(centralwidget);
        table->setObjectName("table");
        table->setRowCount(0);
        table->setColumnCount(0);
        table->horizontalHeader()->setVisible(false);
        table->verticalHeader()->setVisible(false);

        verticalLayout->addWidget(table);

        controlsLayout = new QHBoxLayout();
        controlsLayout->setObjectName("controlsLayout");
        btnSolve = new QPushButton(centralwidget);
        btnSolve->setObjectName("btnSolve");

        controlsLayout->addWidget(btnSolve);

        btnClear = new QPushButton(centralwidget);
        btnClear->setObjectName("btnClear");

        controlsLayout->addWidget(btnClear);

        btnSample = new QPushButton(centralwidget);
        btnSample->setObjectName("btnSample");

        controlsLayout->addWidget(btnSample);

        spacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        controlsLayout->addItem(spacer);

        lblStatus = new QLabel(centralwidget);
        lblStatus->setObjectName("lblStatus");
        lblStatus->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        controlsLayout->addWidget(lblStatus);


        verticalLayout->addLayout(controlsLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 972, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Sudoku", nullptr));
        btnSolve->setText(QCoreApplication::translate("MainWindow", "R\303\251soudre (Ctrl+R)", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "Vider (Ctrl+L)", nullptr));
        btnSample->setText(QCoreApplication::translate("MainWindow", "Exemple (Ctrl+E)", nullptr));
        lblStatus->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
