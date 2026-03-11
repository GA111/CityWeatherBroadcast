#ifndef CONDITION_H
#define CONDITION_H

#include <QWidget>
#include"weatherdata.h"

namespace Ui {
class condition;
}

class condition : public QWidget
{
    Q_OBJECT

public:
    explicit condition(QWidget *parent = nullptr);
    ~condition();

public slots:
    // 接收MainWindow传递的Today数据的槽函数
    void receiveTodayData(const Today &todayData);

private:
    Ui::condition *ui;
    //温度值
    QString tmp;
    //湿度值
    QString notice;
    //城市
    QString city;
    //天气图片
    QString pic;

    void updateUI();

};

#endif // CONDITION_H
