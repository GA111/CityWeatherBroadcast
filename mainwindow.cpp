#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QMessageBox>
#include<QJsonDocument>
#include<QJsonObject>
#include<QJsonArray>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //设置无边框窗口
    setWindowFlag(Qt::FramelessWindowHint);
    //设置固定窗口大小
    setFixedSize(width(),height());

    //设置主窗口的背景图片，其他窗口为透明背景
    this->setStyleSheet(R"(
        #MainWindow {
            border-image: url(:/res/background.png);
        }
        #centralwidget,
        #widget1,
        #widget2,
        #widget3,
        #widget4 {
            background: transparent;
        }
    )");

    //天气匹配图片map初始化
    picMap={
        {"暴雪",":/res/type/BaoXue.png"},{"暴雨",":/res/type/BaoYu"},{"暴雨到大暴雨",":/res/type/BaoYuDaoDaBaoYu"},
        {"大暴雨",":/res/type/DaBaoYu"},{"大暴雨到特大暴雨",":/res/type/DaBaoYuDaoTeDaBaoYu"},{"大到暴雪",":/res/type/DaDaoBaoXue"},
        {"大到暴雨",":/res/type/DaDaoBaoXue"},{"大雪",":/res/type/DaXue"},{"冻雨",":/res/type/DongYu"},
        {"多云",":/res/type/DuoYun"},{"浮尘",":/res/type/FuChen"},{"雷阵雨",":/res/type/LeiZhenYu"},
        {"雷阵雨暴雨冰雹",":/res/type/LeiZhenYuBaoYuBingBao"},{"霾",":/res/type/Mai"},{"强沙尘暴",":/res/type/QiangShaChenBao"},
        {"晴",":/res/type/Qing"},{"沙尘暴",":/res/type/ShaChenBao"},{"特大暴雨",":/res/type/TeDaBaoYu"},
        {"雾",":/res/type/Wu"},{"小到中雪",":/res/type/XiaoDaoZhongXue"},{"小到中雨",":/res/type/XiaoDaoZhongYu"},
        {"小雪",":/res/type/XiaoXue"},{"小雨",":/res/type/XiaoYu"},{"雪",":/res/type/Xue"},
        {"扬沙",":/res/type/YangSha"},{"阴",":/res/type/Yin"},{"雨",":/res/type/Yu"},
        {"雨夹雪",":/res/type/YuJiaXue"},{"阵雪",":/res/type/ZhenXue"},{"中到大雪",":/res/type/ZhongDaoDaXue"},
        {"中到大雨",":/res/type/ZhongDaoDaYu"},{"中雪",":/res/type/ZhongXue"},{"中雨",":/res/type/ZhongYu"}
    };



    //===================实现condition与mainwindow数据交互=================
    connect(this, &MainWindow::sendTodayData, ui->widget2, &condition::receiveTodayData);
    //===================实现airquality与mainwindow数据交互=================
    connect(this, &MainWindow::sendTodayData, ui->widget3, &air_quality::receiveTodayData);
    //===================实现boradcast与mainwindow数据交互=================
    connect(this, &MainWindow::senddayData, ui->widget4, &broadcast::receivedayData);
    //===================实现search与mainwindow数据交互=================
   connect(ui->widget1, &search::cityCodeReady, this, &MainWindow::onCityCodeFound);


    //构建右键菜单
    mExitMenu = new QMenu(this);
    mExitAct = new QAction();

    mExitAct->setText("退出");
    mExitAct->setIcon(QIcon(":/res/close.png"));

    mExitMenu->addAction(mExitAct);

    connect(mExitAct, &QAction::triggered,this,[=]{
        qApp->exit(0);

    });

    //HTTP
    mNetAccessManger = new QNetworkAccessManager(this);
    connect(mNetAccessManger,&QNetworkAccessManager::finished,this,&MainWindow::onReplied);

    //默认主页为北京天气
    getWeatherTnfo("101010100");


}

MainWindow::~MainWindow()
{
    delete ui;
}

//===========重写鼠标事件===============
void MainWindow::contextMenuEvent(QContextMenuEvent *event){
    //弹出右键菜单
    mExitMenu->exec(QCursor::pos());

    //事件处理，停止向上传递
    event->accept();
}
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    mOffset = event->globalPosition().toPoint()-this->pos();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    this->move(event->globalPosition().toPoint()-mOffset);
}


void MainWindow::onCityCodeFound(const QString &code)
{
    getWeatherTnfo(code);   // 使用新编码重新请求天气
}

//===================获取城市编码=======================
void MainWindow::getWeatherTnfo(QString cityCode)
{
    QUrl url("http://t.weather.itboy.net/api/weather/city/"+cityCode);
    mNetAccessManger->get(QNetworkRequest(url));
}

//==================Http请求Json数据解析========================
void MainWindow::parseJson(QByteArray &byteArry)
{
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(byteArry,&err);
    if(err.error!=QJsonParseError::NoError){
        return;
    }
    QJsonObject rootObject = doc.object();
    qDebug()<<rootObject.value("message").toString();

    //解析六天  温度 湿度 PM2.5 空气质量 注意 最高温 最低温 天气类型 风力 风向
    //第一天 今天(需要解析城市)
    QJsonObject todayForecast1 = rootObject.value("data").toObject().value("forecast").toArray().at(0).toObject();
    mToday.city = rootObject.value("cityInfo").toObject().value("city").toString();
    mToday.wendu = rootObject.value("data").toObject().value("wendu").toString()+"°";
    mToday.shidu = rootObject.value("data").toObject().value("shidu").toString();
    mToday.pm25 = rootObject.value("data").toObject().value("pm25").toInt();
    mToday.quality = rootObject.value("data").toObject().value("quality").toString();
    mToday.notice = todayForecast1.value("notice").toString();
    mToday.type = todayForecast1.value("type").toString();
    mToday.fl = todayForecast1.value("fl").toString();
    mToday.fx = todayForecast1.value("fx").toString();
    mToday.high = QString(todayForecast1.value("high").toString().split(" ").at(1)).replace("℃", "°");
    mToday.low =QString(todayForecast1.value("low").toString().split(" ").at(1)).replace("℃", "°");
    if(picMap.contains(mToday.type)){
        mToday.pic=picMap[mToday.type];
    }
    else{
        mToday.pic = ":/res/type/undefined.png";
    }
    //放入Day数组中
    mday[0].fl = mToday.fl;
    mday[0].fx = mToday.fx;
    mday[0].type = mToday.type;
    mday[0].high = mToday.high;
    mday[0].low = mToday.low;


    //第二天至第五天
    for(int i=1;i<6;++i)
    {
        QJsonObject todayForecast2 = rootObject.value("data").toObject().value("forecast").toArray().at(i).toObject();
        mday[i].fl =todayForecast2.value("fl").toString();
        mday[i].fx =todayForecast2.value("fx").toString();
        mday[i].type =todayForecast2.value("type").toString();
        mday[i].high =QString(todayForecast2.value("high").toString().split(" ").at(1)).replace("℃", "°");
        mday[i].low =QString(todayForecast2.value("low").toString().split(" ").at(1)).replace("℃", "°");
        if(picMap.contains(mday[i].type)){
            mday[i].pic=picMap[mday[i].type];
        }
        else{
            mday[i].pic = ":/res/type/undefined.png";
        }
    }


    //更新ui参数
    updateUI();

}

//================更新ui界面====================
//使用信号与槽机制，实现子类窗与父类窗数据交互，发送信号，槽函数做接收并交换数据
void MainWindow::updateUI()
{
    // 发射信号，把mToday数据传递给condition
    emit sendTodayData(mToday);
    // 发射信号，把mToday数据传递给air_quality
    emit sendTodayData(mToday);
   // 发射信号，把mDay数据传递给broadcast
    emit senddayData(mToday,mday);

}

void MainWindow::onReplied(QNetworkReply *reply)
{
    int stastus_code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if(reply->error()!=QNetworkReply::NoError || stastus_code!=200)
    {
        qDebug()<<reply->errorString().toLatin1().data();
        QMessageBox::warning(this,"天气","天气请求数据失败",QMessageBox::Ok);
    }
    else{
        QByteArray byteArray =  reply->readAll();
        qDebug()<<byteArray.data();
        parseJson(byteArray);
    }

    reply->deleteLater();
}
