/********************************************************************************
** Form generated from reading UI file 'broadcast.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BROADCAST_H
#define UI_BROADCAST_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_broadcast
{
public:
    QGridLayout *gridLayout;
    QLabel *label1;
    QLabel *label2;
    QLabel *label3;
    QLabel *label4;
    QLabel *label5;
    QLabel *label6;
    QLabel *label7;
    QLabel *label8;
    QLabel *label9;
    QLabel *label10;
    QLabel *label11;
    QLabel *label12;
    QWidget *widget;
    QLabel *label13;
    QLabel *label14;
    QLabel *label15;
    QLabel *label16;
    QLabel *label17;
    QLabel *label18;

    void setupUi(QWidget *broadcast)
    {
        if (broadcast->objectName().isEmpty())
            broadcast->setObjectName("broadcast");
        broadcast->resize(390, 350);
        broadcast->setStyleSheet(QString::fromUtf8(""));
        gridLayout = new QGridLayout(broadcast);
        gridLayout->setObjectName("gridLayout");
        label1 = new QLabel(broadcast);
        label1->setObjectName("label1");

        gridLayout->addWidget(label1, 0, 0, 1, 1);

        label2 = new QLabel(broadcast);
        label2->setObjectName("label2");

        gridLayout->addWidget(label2, 0, 1, 1, 1);

        label3 = new QLabel(broadcast);
        label3->setObjectName("label3");

        gridLayout->addWidget(label3, 0, 2, 1, 1);

        label4 = new QLabel(broadcast);
        label4->setObjectName("label4");

        gridLayout->addWidget(label4, 0, 3, 1, 1);

        label5 = new QLabel(broadcast);
        label5->setObjectName("label5");

        gridLayout->addWidget(label5, 0, 4, 1, 1);

        label6 = new QLabel(broadcast);
        label6->setObjectName("label6");

        gridLayout->addWidget(label6, 0, 5, 1, 1);

        label7 = new QLabel(broadcast);
        label7->setObjectName("label7");

        gridLayout->addWidget(label7, 1, 0, 1, 1);

        label8 = new QLabel(broadcast);
        label8->setObjectName("label8");

        gridLayout->addWidget(label8, 1, 1, 1, 1);

        label9 = new QLabel(broadcast);
        label9->setObjectName("label9");

        gridLayout->addWidget(label9, 1, 2, 1, 1);

        label10 = new QLabel(broadcast);
        label10->setObjectName("label10");

        gridLayout->addWidget(label10, 1, 3, 1, 1);

        label11 = new QLabel(broadcast);
        label11->setObjectName("label11");

        gridLayout->addWidget(label11, 1, 4, 1, 1);

        label12 = new QLabel(broadcast);
        label12->setObjectName("label12");

        gridLayout->addWidget(label12, 1, 5, 1, 1);

        widget = new QWidget(broadcast);
        widget->setObjectName("widget");
        widget->setStyleSheet(QString::fromUtf8(""));

        gridLayout->addWidget(widget, 2, 0, 1, 6);

        label13 = new QLabel(broadcast);
        label13->setObjectName("label13");

        gridLayout->addWidget(label13, 3, 0, 1, 1);

        label14 = new QLabel(broadcast);
        label14->setObjectName("label14");

        gridLayout->addWidget(label14, 3, 1, 1, 1);

        label15 = new QLabel(broadcast);
        label15->setObjectName("label15");

        gridLayout->addWidget(label15, 3, 2, 1, 1);

        label16 = new QLabel(broadcast);
        label16->setObjectName("label16");

        gridLayout->addWidget(label16, 3, 3, 1, 1);

        label17 = new QLabel(broadcast);
        label17->setObjectName("label17");

        gridLayout->addWidget(label17, 3, 4, 1, 1);

        label18 = new QLabel(broadcast);
        label18->setObjectName("label18");

        gridLayout->addWidget(label18, 3, 5, 1, 1);


        retranslateUi(broadcast);

        QMetaObject::connectSlotsByName(broadcast);
    } // setupUi

    void retranslateUi(QWidget *broadcast)
    {
        broadcast->setWindowTitle(QCoreApplication::translate("broadcast", "Form", nullptr));
        label1->setText(QCoreApplication::translate("broadcast", "day1", nullptr));
        label2->setText(QCoreApplication::translate("broadcast", "day2", nullptr));
        label3->setText(QCoreApplication::translate("broadcast", "day3", nullptr));
        label4->setText(QCoreApplication::translate("broadcast", "day4", nullptr));
        label5->setText(QCoreApplication::translate("broadcast", "day5", nullptr));
        label6->setText(QCoreApplication::translate("broadcast", "day6", nullptr));
        label7->setText(QCoreApplication::translate("broadcast", "cod1", nullptr));
        label8->setText(QCoreApplication::translate("broadcast", "cod2", nullptr));
        label9->setText(QCoreApplication::translate("broadcast", "cod3", nullptr));
        label10->setText(QCoreApplication::translate("broadcast", "cod4", nullptr));
        label11->setText(QCoreApplication::translate("broadcast", "cod5", nullptr));
        label12->setText(QCoreApplication::translate("broadcast", "cod6", nullptr));
        label13->setText(QCoreApplication::translate("broadcast", "wind1", nullptr));
        label14->setText(QCoreApplication::translate("broadcast", "wind2", nullptr));
        label15->setText(QCoreApplication::translate("broadcast", "wind3", nullptr));
        label16->setText(QCoreApplication::translate("broadcast", "wind4", nullptr));
        label17->setText(QCoreApplication::translate("broadcast", "wind5", nullptr));
        label18->setText(QCoreApplication::translate("broadcast", "wind6", nullptr));
    } // retranslateUi

};

namespace Ui {
    class broadcast: public Ui_broadcast {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BROADCAST_H
