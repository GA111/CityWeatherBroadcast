#include "condition.h"
#include "ui_condition.h"
#include<QPixmap>


condition::condition(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::condition)
{
    ui->setupUi(this);

    updateUI();
}

condition::~condition()
{
    delete ui;
}

void condition::receiveTodayData(const Today &todayData)
{
    // 将传递过来的数据赋值给自身成员变量
    pic  = todayData.pic;
    city = todayData.city;
    tmp =  todayData.wendu;
    notice = todayData.notice;

    // 更新UI显示
    updateUI();
}

void condition::updateUI()
{
    //设置天气图片
    QPixmap pixmap(pic);
    //缩放图片，保持与lable大小一致
    pixmap = pixmap.scaled(ui->weather_pic->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);  //后两个参数： 保持宽高比，避免变形;平滑缩放，PNG更清晰
    ui->weather_pic->setPixmap(pixmap);


    //设置温度
    ui->weatcher_tmp->setText(tmp);
    ui->weatcher_tmp->setStyleSheet("color: #FFFFFF; font-size: 25px;text-align:center");

    //设置城市
    ui->weather_city->setText(city);
    ui->weather_city->setStyleSheet("color: white; font-size: 15px;text-align:center");

    //设置天气状况标语
    ui->weather_condition->setWordWrap(true);
    ui->weather_condition->setText(notice);
    ui->weather_condition->setStyleSheet("font-size: 14px;color: white");
}
