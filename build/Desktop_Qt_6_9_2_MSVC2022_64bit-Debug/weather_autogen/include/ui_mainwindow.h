/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include "air_quality.h"
#include "broadcast.h"
#include "condition.h"
#include "search.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    search *widget1;
    condition *widget2;
    air_quality *widget3;
    broadcast *widget4;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 450);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        centralwidget->setStyleSheet(QString::fromUtf8(""));
        widget1 = new search(centralwidget);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(20, 10, 761, 51));
        widget2 = new condition(centralwidget);
        widget2->setObjectName("widget2");
        widget2->setGeometry(QRect(20, 80, 341, 141));
        widget3 = new air_quality(centralwidget);
        widget3->setObjectName("widget3");
        widget3->setGeometry(QRect(20, 250, 341, 171));
        widget3->setStyleSheet(QString::fromUtf8(""));
        widget4 = new broadcast(centralwidget);
        widget4->setObjectName("widget4");
        widget4->setGeometry(QRect(370, 70, 411, 351));
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui


#include "air_quality.h"
#include "broadcast.h"

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
