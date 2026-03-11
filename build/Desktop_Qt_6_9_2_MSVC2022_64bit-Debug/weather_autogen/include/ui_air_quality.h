/********************************************************************************
** Form generated from reading UI file 'air_quality.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_AIR_QUALITY_H
#define UI_AIR_QUALITY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_air_quality
{
public:
    QLabel *label1;
    QLabel *label2;
    QLabel *label3;
    QLabel *label4;
    QLabel *label5;
    QLabel *label6;
    QLabel *label7;
    QLabel *label8;

    void setupUi(QWidget *air_quality)
    {
        if (air_quality->objectName().isEmpty())
            air_quality->setObjectName("air_quality");
        air_quality->resize(340, 170);
        air_quality->setStyleSheet(QString::fromUtf8(""));
        label1 = new QLabel(air_quality);
        label1->setObjectName("label1");
        label1->setGeometry(QRect(11, 11, 45, 19));
        label2 = new QLabel(air_quality);
        label2->setObjectName("label2");
        label2->setGeometry(QRect(92, 11, 45, 19));
        label3 = new QLabel(air_quality);
        label3->setObjectName("label3");
        label3->setGeometry(QRect(173, 11, 39, 19));
        label4 = new QLabel(air_quality);
        label4->setObjectName("label4");
        label4->setGeometry(QRect(254, 11, 39, 19));
        label5 = new QLabel(air_quality);
        label5->setObjectName("label5");
        label5->setGeometry(QRect(11, 89, 45, 19));
        label6 = new QLabel(air_quality);
        label6->setObjectName("label6");
        label6->setGeometry(QRect(92, 89, 45, 19));
        label7 = new QLabel(air_quality);
        label7->setObjectName("label7");
        label7->setGeometry(QRect(173, 89, 45, 19));
        label8 = new QLabel(air_quality);
        label8->setObjectName("label8");
        label8->setGeometry(QRect(254, 89, 75, 19));

        retranslateUi(air_quality);

        QMetaObject::connectSlotsByName(air_quality);
    } // setupUi

    void retranslateUi(QWidget *air_quality)
    {
        air_quality->setWindowTitle(QCoreApplication::translate("air_quality", "Form", nullptr));
        label1->setText(QCoreApplication::translate("air_quality", "\351\243\216\345\212\233\345\233\276", nullptr));
        label2->setText(QCoreApplication::translate("air_quality", "\351\243\216\345\212\233\345\200\274", nullptr));
        label3->setText(QCoreApplication::translate("air_quality", "PM\345\233\276", nullptr));
        label4->setText(QCoreApplication::translate("air_quality", "PM\345\200\274", nullptr));
        label5->setText(QCoreApplication::translate("air_quality", "\346\271\277\345\272\246\345\233\276", nullptr));
        label6->setText(QCoreApplication::translate("air_quality", "\346\271\277\345\272\246\345\200\274", nullptr));
        label7->setText(QCoreApplication::translate("air_quality", "\347\251\272\346\260\224\350\264\250", nullptr));
        label8->setText(QCoreApplication::translate("air_quality", "\347\251\272\346\260\224\350\264\250\351\207\217\345\200\274", nullptr));
    } // retranslateUi

};

namespace Ui {
    class air_quality: public Ui_air_quality {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_AIR_QUALITY_H
