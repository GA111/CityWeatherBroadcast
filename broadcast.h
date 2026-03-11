#ifndef BROADCAST_H
#define BROADCAST_H

#include <QWidget>
#include<QGridLayout>
#include<QLabel>
#include"weatherdata.h"
#include <QChart>
#include <QLineSeries>
#include <QChartView>
#include <QValueAxis>
#include <QVBoxLayout>
#include <QStringList>
#include <QScatterSeries>
#include <QtCharts/QScatterSeries>
QT_BEGIN_NAMESPACE
class QChartView;
class QChart;
QT_END_NAMESPACE

namespace Ui {
class broadcast;
}

class broadcast : public QWidget
{
    Q_OBJECT

public:
    explicit broadcast(QWidget *parent = nullptr);
    ~broadcast();

public slots:
    void receivedayData(const Today &todayData,const Day dayData[6]);


private:
    Ui::broadcast *ui;
    //六天的天气数据用list存储
    //风向
    QStringList fx;
    //风力
    QStringList fl;
    //天气图
    QStringList pic;
    //天气类型
    QStringList type;
    //星期
    QStringList weekday;
    //日期
    QStringList day;
    //label1~label18集合
    QList<QList<QLabel*>> rowLabelLists;

    //存储温度数据
    QStringList highTempList; // 最高温
    QStringList lowTempList;  // 最低温

    //折线图相关成员
    QLineSeries *highSeries;  // 最高温折线
    QLineSeries *lowSeries;   // 最低温折线

    QChartView *chartView;
    QChart *highChart;          // 高温曲线图表
    QChart *lowChart;           // 低温曲线图表
    QChartView *highChartView;  // 高温图表视图
    QChartView *lowChartView;   // 低温图表视图

    // 坐标轴
    QValueAxis *axisX;           // 共享X轴
    QValueAxis *axisYHigh;       // 高温Y轴
    QValueAxis *axisYLow;        // 低温Y轴


    //设置天气图+状况
    void setWeatherLabel(QLabel* label, const QString& picPath, const QString& text);

    //UI更新，broadcast同步mainwindow数据共用体
    void updateUI();

    //初始化折线图
    void initChart();
    //更新折线图数据
    void updateChart(const Day dayData[6]);
};

#endif // BROADCAST_H
