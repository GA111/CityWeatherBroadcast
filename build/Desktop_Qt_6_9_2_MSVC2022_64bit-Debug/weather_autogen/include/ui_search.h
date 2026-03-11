/********************************************************************************
** Form generated from reading UI file 'search.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SEARCH_H
#define UI_SEARCH_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_search
{
public:
    QLabel *search_date;
    QLineEdit *search_city;
    QPushButton *search_btn;

    void setupUi(QWidget *search)
    {
        if (search->objectName().isEmpty())
            search->setObjectName("search");
        search->resize(760, 70);
        search_date = new QLabel(search);
        search_date->setObjectName("search_date");
        search_date->setGeometry(QRect(529, 20, 211, 35));
        search_city = new QLineEdit(search);
        search_city->setObjectName("search_city");
        search_city->setGeometry(QRect(2, 21, 245, 30));
        search_btn = new QPushButton(search);
        search_btn->setObjectName("search_btn");
        search_btn->setGeometry(QRect(250, 20, 30, 30));
        search_btn->setStyleSheet(QString::fromUtf8("color:reg"));

        retranslateUi(search);

        QMetaObject::connectSlotsByName(search);
    } // setupUi

    void retranslateUi(QWidget *search)
    {
        search->setWindowTitle(QCoreApplication::translate("search", "Form", nullptr));
        search_date->setText(QString());
        search_btn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class search: public Ui_search {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SEARCH_H
