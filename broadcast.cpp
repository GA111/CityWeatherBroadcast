#include "broadcast.h"
#include "ui_broadcast.h"
#include<QGridLayout>
#include<QDate>
#include<QBuffer>
#include<QDebug>
#include <QFont>
#include <QColor>
#include <QPen>
#include <QBrush>
#include<QVBoxLayout>
broadcast::broadcast(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::broadcast)
    , highChart(nullptr)
    , lowChart(nullptr)
    , highSeries(nullptr)
    , lowSeries(nullptr)
    , highChartView(nullptr)
    , lowChartView(nullptr)
    , axisX(nullptr)
    , axisYHigh(nullptr)
    , axisYLow(nullptr)
{
    ui->setupUi(this);


    //设置所有基本样式
    // 定义样式字符串
    QString borderStyle = "font-size: 15px; text-align:center; color: #FFFFFF;";
    // label 放入列表
    QList<QLabel*> labelList = {ui->label1,ui->label2,ui->label3,ui->label4,ui->label5,ui->label6,
                                 ui->label7,ui->label8,ui->label9,ui->label10,ui->label11,ui->label12,
                                 ui->label13,ui->label14,ui->label15,ui->label16,ui->label17,ui->label18};
    // 定义二维列表：每一行对应一个label列表
    rowLabelLists = {
        {ui->label1,ui->label2,ui->label3,ui->label4,ui->label5,ui->label6},   // 行0
        {ui->label7,ui->label8,ui->label9,ui->label10,ui->label11,ui->label12}, // 行1
        {ui->label13,ui->label14,ui->label15,ui->label16,ui->label17,ui->label18}// 行2
    };

    // 遍历label列表,设置样式
    foreach (QLabel* label, labelList) {
        if (label) {  // 判空保护
            label->setStyleSheet(borderStyle);
            label->setContentsMargins(0, 0, 0, 0);  // 上下左右内边距都设为0
            label->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
            label->setWordWrap(true);
        }
    }


    //label1~label6 后六天：星期+日期
    QMap<QString, QString> weekMap = {{"Mon", "周一"}, {"Tue", "周二"}, {"Wed", "周三"},
                                      {"Thu", "周四"}, {"Fri", "周五"}, {"Sat", "周六"}, {"Sun", "周日"}};
    QDate today = QDate::currentDate();
    for(int i=0;i<rowLabelLists[0].size();++i)
    {
        day.append(today.addDays(i).toString("MM-dd"));
        weekday.append(weekMap[QString(today.addDays(i).toString("ddd"))]);
    }
    for(int i=0;i<rowLabelLists[0].size();i++)
    {
        rowLabelLists[0][i]->setFixedSize(50,50);
        rowLabelLists[0][i]->setText(day[i]+"<br>"+weekday[i]);
    }

    // 初始化折线图
    initChart();



    //设置label7~label12的天气图片+天气分行
    // 定义行1（label7~12）对应的图片路径和文字
    QList<QPair<QString, QString>> weatherData = {
        {":/res/type/Qing.png", "晴"},      // label7（rowLabelLists[1][0]）
        {":/res/type/DuoYun.png", "多云"},  // label8（rowLabelLists[1][1]）
        {":/res/type/XiaoYu.png", "小雨"},   // label9（rowLabelLists[1][2]）
        {":/res/type/ZhongYu.png", "中雨"}, // label10（rowLabelLists[1][3]）
        {":/res/type/Xue.png", "雪"},       // label11（rowLabelLists[1][4]）
        {":/res/type/Wu.png", "雾"}        // label12（rowLabelLists[1][5]）
    };

    // 批量设置图文:遍历rowLabelLists[1]（即label7~12）
    QList<QLabel*> weatherLabels = rowLabelLists[1]; // 直接取行1的label列表
    for (int i = 0; i < weatherLabels.size() && i < weatherData.size(); ++i) {
        QLabel* label = weatherLabels[i];
        QString picPath = weatherData[i].first;
        QString text = weatherData[i].second;
        setWeatherLabel(label, picPath, text); // 调用通用函数
    }


}

broadcast::~broadcast()
{
    delete ui;
    // 释放折线图资源
    delete highChartView;
    delete lowChartView;
}



void broadcast::initChart()
{
    // 顶部标题
    QWidget *titleWidget = new QWidget(this);
    QHBoxLayout *titleLayout = new QHBoxLayout(titleWidget);
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(30);  // 两个标题之间的间距

    QLabel *highTitleLabel = new QLabel("最高温");
    highTitleLabel->setStyleSheet("color: rgb(255,210,0); font-size:13px; font-weight:bold;");
    highTitleLabel->setAlignment(Qt::AlignCenter);

    QLabel *lowTitleLabel = new QLabel("最低温");
    lowTitleLabel->setStyleSheet("color: rgb(0,210,255); font-size:13px; font-weight:bold;");
    lowTitleLabel->setAlignment(Qt::AlignCenter);

    titleLayout->addWidget(highTitleLabel);
    titleLayout->addWidget(lowTitleLabel);

    //高温图表（黄色）
    highSeries = new QLineSeries(this);
    QPen highPen(QColor(255, 210, 0));
    highPen.setWidth(3);
    highSeries->setPen(highPen);

    QValueAxis *axisXHigh = new QValueAxis();
    axisXHigh->setRange(0, 5);
    axisXHigh->setLabelsVisible(false);
    axisXHigh->setLineVisible(false);
    axisXHigh->setGridLineVisible(false);

    axisYHigh = new QValueAxis();
    axisYHigh->setRange(5, 30);
    axisYHigh->setLabelsVisible(false);
    axisYHigh->setLineVisible(false);
    axisYHigh->setGridLineVisible(false);

    highChart = new QChart();
    highChart->setBackgroundVisible(false);
    highChart->setPlotAreaBackgroundVisible(false);
    highChart->setMargins(QMargins(5, 5, 5, 5));
    highChart->legend()->hide();
    highChart->addSeries(highSeries);
    highChart->addAxis(axisXHigh, Qt::AlignBottom);
    highChart->addAxis(axisYHigh, Qt::AlignLeft);
    highSeries->attachAxis(axisXHigh);
    highSeries->attachAxis(axisYHigh);

    highChartView = new QChartView(highChart);
    highChartView->setRenderHint(QPainter::Antialiasing);
    highChartView->setStyleSheet("background: transparent; border: none;");
    highChartView->setFixedHeight(55);

    // 低温图表（蓝色）
    lowSeries = new QLineSeries(this);
    QPen lowPen(QColor(0, 210, 255));
    lowPen.setWidth(3);
    lowSeries->setPen(lowPen);

    QValueAxis *axisXLow = new QValueAxis();
    axisXLow->setRange(0, 5);
    axisXLow->setLabelsVisible(false);
    axisXLow->setLineVisible(false);
    axisXLow->setGridLineVisible(false);

    axisYLow = new QValueAxis();
    axisYLow->setRange(-10, 15);           // 临时范围
    axisYLow->setLabelsVisible(false);
    axisYLow->setLineVisible(false);
    axisYLow->setGridLineVisible(false);

    lowChart = new QChart();
    lowChart->setBackgroundVisible(false);
    lowChart->setPlotAreaBackgroundVisible(false);
    lowChart->setMargins(QMargins(5, 5, 5, 5));
    lowChart->legend()->hide();
    lowChart->addSeries(lowSeries);
    lowChart->addAxis(axisXLow, Qt::AlignBottom);
    lowChart->addAxis(axisYLow, Qt::AlignLeft);
    lowSeries->attachAxis(axisXLow);
    lowSeries->attachAxis(axisYLow);

    lowChartView = new QChartView(lowChart);
    lowChartView->setRenderHint(QPainter::Antialiasing);
    lowChartView->setStyleSheet("background: transparent; border: none;");
    lowChartView->setFixedHeight(55);

    // 标题在上，图表在下
    QLayout *oldLayout = ui->widget->layout();
    if (oldLayout) delete oldLayout;

    QVBoxLayout *mainLayout = new QVBoxLayout(ui->widget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(1);
    mainLayout->addWidget(titleWidget);      // 顶部标题
    mainLayout->addWidget(highChartView);    // 高温图
    mainLayout->addWidget(lowChartView);     // 低温图
    ui->widget->setLayout(mainLayout);
}




// 更新折线图数据
void broadcast::updateChart(const Day dayData[6])
{
    if (!highSeries || !lowSeries) return;

    highSeries->clear();
    lowSeries->clear();

    // 清理旧标签
    auto cleanLabels = [](QChart *chart) {
        if (!chart || !chart->scene()) return;
        QList<QGraphicsItem*> items = chart->scene()->items();
        for (QGraphicsItem *item : items) {
            if (item->data(0).toString() == "tempLabel") {
                delete item;
            }
        }
    };
    cleanLabels(highChart);
    cleanLabels(lowChart);

    // 收集温度值用于动态调整轴范围
    QVector<double> highTemps, lowTemps;

    for (int i = 0; i < 6; ++i) {

        double hTemp = QString(dayData[i].high).remove("°").toDouble();
        double lTemp = QString(dayData[i].low).remove("°").toDouble();

        highTemps.append(hTemp);
        lowTemps.append(lTemp);

        highSeries->append(i, hTemp);
        lowSeries->append(i, lTemp);
    }

    // 动态调整Y轴范围，确保曲线居中且有足够空间显示标签
    if (!highTemps.isEmpty()) {
        double minHigh = *std::min_element(highTemps.begin(), highTemps.end());
        double maxHigh = *std::max_element(highTemps.begin(), highTemps.end());
        axisYHigh->setRange(minHigh - 2, maxHigh + 2);  // 上下各留2度余量
    }
    if (!lowTemps.isEmpty()) {
        double minLow = *std::min_element(lowTemps.begin(), lowTemps.end());
        double maxLow = *std::max_element(lowTemps.begin(), lowTemps.end());
        axisYLow->setRange(minLow - 2, maxLow + 2);
    }

    // 绘制温度标签
    for (int i = 0; i < 6; ++i) {
        double hTemp = highTemps[i];
        double lTemp = lowTemps[i];

        // 高温曲线,上方
        QGraphicsTextItem *hLabel = new QGraphicsTextItem(QString::number(hTemp, 'f', 0) + "°");
        hLabel->setDefaultTextColor(QColor(255, 210, 0));
        hLabel->setFont(QFont("Microsoft YaHei", 8, QFont::Bold));
        hLabel->setData(0, "tempLabel");

        QPointF hPos = highChart->mapToPosition(QPointF(i, hTemp), highSeries);
        hLabel->setPos(hPos + QPointF(-8, -22));
        highChart->scene()->addItem(hLabel);

        // 低温曲线,下方
        QGraphicsTextItem *lLabel = new QGraphicsTextItem(QString::number(lTemp, 'f', 0) + "°");
        lLabel->setDefaultTextColor(QColor(0, 210, 255));
        lLabel->setFont(QFont("Microsoft YaHei", 8, QFont::Bold));
        lLabel->setData(0, "tempLabel");

        QPointF lPos = lowChart->mapToPosition(QPointF(i, lTemp), lowSeries);
        lLabel->setPos(lPos + QPointF(-8, 8));
        lowChart->scene()->addItem(lLabel);
    }
}




void broadcast::setWeatherLabel(QLabel *label, const QString &picPath, const QString &text)
{
    if (!label) return; // 判空保护，避免空指针

    // 1. 加载图片并转为Base64
    QPixmap pixmap(picPath);
    if (pixmap.isNull()) {
        qDebug() << "图片加载失败：" << picPath;
        label->setText(text); // 图片加载失败时仅显示文字
        return;
    }
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    pixmap.save(&buffer, "PNG");
    QString imgBase64 = byteArray.toBase64();

    // 2. 拼接HTML（图片+文字分行，双参数动态替换）
    QString htmlContent = QString(
                              "<html>"
                              "<center>"  // 整体居中
                              "<img src='data:image/png;base64,%1' width='35' height='35'><br>"  // 图片占位符%1
                              "<span style='font-size:15px; color:#FFFFFF;'>%2</span>"          // 文字占位符%2
                              "</center>"
                              "</html>"
                              ).arg(imgBase64).arg(text);

    // 3. 设置label样式和内容
    label->setFixedSize(50, 60);       // 固定尺寸适配图文
    label->setTextFormat(Qt::RichText); // 强制解析HTML
    label->setAlignment(Qt::AlignCenter); // 整体居中
    label->setContentsMargins(0, 0, 0, 0); // 清除内边距
    label->setText(htmlContent);
}


void broadcast::receivedayData(const Today&todayData,const Day dayData[6])
{
    // 清空旧数据,避免多次接收导致数据叠加
    pic.clear();
    fl.clear();
    fx.clear();
    type.clear();

    //加入今天数据
    pic.append(todayData.pic);
    fl.append(todayData.fl);
    fx.append(todayData.fx);
    type.append(todayData.type);

    //加入后五天数据
    for(int i=1;i<6;++i){
        pic.append(dayData[i].pic);
        fl.append(dayData[i].fl);
        fx.append(dayData[i].fx);
        type.append(dayData[i].type);
    }

    qDebug()<<pic<<" "<<fl<<" "<<fx<<" "<<type;

    updateUI();
    updateChart(dayData); // 传递mday数组更新折线图
}

void broadcast::updateUI()
{
    // 更新天气图片+类型
    QList<QLabel*> weatherLabels = rowLabelLists[1];
    for (int i = 0; i < weatherLabels.size() && i < pic.size(); ++i) {
        QLabel* label = weatherLabels[i];
        if (label) {
            setWeatherLabel(label, pic[i], type[i]);
        }
    }

    // 更新风向+风力
    QList<QLabel*> windLabels = rowLabelLists[2];
    for (int i = 0; i < windLabels.size() && i < fx.size(); ++i) {
        QLabel* label = windLabels[i];
        if (label) {
            label->setFixedSize(50, 50);
            label->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
            label->setText(fx[i] + "<br>" + fl[i]);
        }
    }
}


