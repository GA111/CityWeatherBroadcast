#ifndef AIR_QUALITY_H
#define AIR_QUALITY_H

#include <QWidget>
#include<QGridLayout>
#include<QLabel>
#include"weatherdata.h"

namespace Ui {
class air_quality;
}

class air_quality : public QWidget
{
    Q_OBJECT

public:
    explicit air_quality(QWidget *parent = nullptr);
    ~air_quality();

private:
    Ui::air_quality *ui;
    //湿度
    QString hum;
    //风力值
    QString fl;
    //风向
    QString fx;
    //PM2.5值
    QString pm25;
    //空气质量值
    QString quality;
    //天气图片
    QString pic;

    void updateUI();

public:
    void addLabelPairToGrid(QGridLayout* gridLayout, QLabel* label1, QLabel* label2, int row, int col);

public slots:
    void receiveTodayData(const Today&todayData);
};


#endif // AIR_QUALITY_H
