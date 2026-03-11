#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QMenu>
#include<QAction>
#include<QContextMenuEvent>
#include<QMouseEvent>
#include<QPoint>
#include<QtNetwork/QNetworkAccessManager>
#include<QtNetwork/QNetworkReply>
#include<QDebug>
#include<QMap>
#include"weatherdata.h"
#include"condition.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

signals:
    // 发送Today数据的信号（修改为和槽函数匹配）
    void sendTodayData(const Today &mToday);
    void senddayData(const Today &mToday,const Day mday[6]);
    // 更新air_quality模块
    void updateAirQuality(const Today &mToday);
    // 更新broadcast模块
    void updateBroadcast(const Today&mToday,const Day mday[6]);


protected:
    //重写鼠标方法
    void contextMenuEvent(QContextMenuEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);

private slots:
    //网络请求回应槽函数
    void onReplied(QNetworkReply *reply);
    void onCityCodeFound(const QString &code);

private:
    //定义右键退出菜单
    QMenu *mExitMenu;
    //退出动作
    QAction *mExitAct;
    //鼠标与窗口偏移量
    QPoint mOffset;

    //网络,http
    QNetworkAccessManager *mNetAccessManger;
    Today mToday;
    Day mday[6];

    QMap<QString,QString> picMap;

    //获取天气数据
    void getWeatherTnfo(QString cityCode);
    //解析天气数据
    void parseJson(QByteArray&byteArry);
    //更新UI
    void updateUI();


};
#endif // MAINWINDOW_H
