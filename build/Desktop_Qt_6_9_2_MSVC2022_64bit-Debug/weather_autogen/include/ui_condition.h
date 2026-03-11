/********************************************************************************
** Form generated from reading UI file 'condition.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONDITION_H
#define UI_CONDITION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_condition
{
public:
    QLabel *weather_pic;
    QLabel *weatcher_tmp;
    QLabel *weather_city;
    QLabel *weather_condition;

    void setupUi(QWidget *condition)
    {
        if (condition->objectName().isEmpty())
            condition->setObjectName("condition");
        condition->resize(341, 169);
        condition->setStyleSheet(QString::fromUtf8(""));
        weather_pic = new QLabel(condition);
        weather_pic->setObjectName("weather_pic");
        weather_pic->setGeometry(QRect(30, 20, 101, 101));
        weatcher_tmp = new QLabel(condition);
        weatcher_tmp->setObjectName("weatcher_tmp");
        weatcher_tmp->setGeometry(QRect(148, 20, 71, 61));
        weather_city = new QLabel(condition);
        weather_city->setObjectName("weather_city");
        weather_city->setGeometry(QRect(230, 20, 91, 61));
        weather_condition = new QLabel(condition);
        weather_condition->setObjectName("weather_condition");
        weather_condition->setGeometry(QRect(150, 90, 181, 61));

        retranslateUi(condition);

        QMetaObject::connectSlotsByName(condition);
    } // setupUi

    void retranslateUi(QWidget *condition)
    {
        condition->setWindowTitle(QCoreApplication::translate("condition", "Form", nullptr));
        weather_pic->setText(QCoreApplication::translate("condition", "\345\244\251\346\260\224\345\233\276\347\211\207", nullptr));
        weatcher_tmp->setText(QCoreApplication::translate("condition", "\346\270\251\345\272\246", nullptr));
        weather_city->setText(QCoreApplication::translate("condition", "\345\237\216\345\270\202", nullptr));
        weather_condition->setText(QCoreApplication::translate("condition", "\345\244\251\346\260\224\347\212\266\345\206\265", nullptr));
    } // retranslateUi

};

namespace Ui {
    class condition: public Ui_condition {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONDITION_H
