/********************************************************************************
** Form generated from reading UI file 'control_network_adjustment.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONTROL_NETWORK_ADJUSTMENT_H
#define UI_CONTROL_NETWORK_ADJUSTMENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_control_network_adjustment
{
public:
    QWidget *centralwidget;
    QTableView *tableView;
    QGraphicsView *graphicsView;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *control_network_adjustment)
    {
        if (control_network_adjustment->objectName().isEmpty())
            control_network_adjustment->setObjectName("control_network_adjustment");
        control_network_adjustment->resize(800, 460);
        centralwidget = new QWidget(control_network_adjustment);
        centralwidget->setObjectName("centralwidget");
        tableView = new QTableView(centralwidget);
        tableView->setObjectName("tableView");
        tableView->setGeometry(QRect(0, 0, 401, 441));
        graphicsView = new QGraphicsView(centralwidget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(400, 0, 401, 341));
        control_network_adjustment->setCentralWidget(centralwidget);
        menubar = new QMenuBar(control_network_adjustment);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 18));
        control_network_adjustment->setMenuBar(menubar);
        statusbar = new QStatusBar(control_network_adjustment);
        statusbar->setObjectName("statusbar");
        control_network_adjustment->setStatusBar(statusbar);

        retranslateUi(control_network_adjustment);

        QMetaObject::connectSlotsByName(control_network_adjustment);
    } // setupUi

    void retranslateUi(QMainWindow *control_network_adjustment)
    {
        control_network_adjustment->setWindowTitle(QCoreApplication::translate("control_network_adjustment", "control_network_adjustment", nullptr));
    } // retranslateUi

};

namespace Ui {
    class control_network_adjustment: public Ui_control_network_adjustment {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONTROL_NETWORK_ADJUSTMENT_H
