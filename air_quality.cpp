#include "air_quality.h"
#include "ui_air_quality.h"
#include"weatherdata.h"
#include<QGridLayout>
#include <QHBoxLayout>
#include<Qpair>

air_quality::air_quality(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::air_quality)
{
    ui->setupUi(this);

    QGridLayout *grid = new QGridLayout(this);
    grid->setHorizontalSpacing(5);
    grid->setVerticalSpacing(5);
    grid->setContentsMargins(0, 0, 0, 0);

    // 定义样式字符串
    QString borderStyle = "font-size: 12px; text-align:center; color: #FFFFFF;";
    // label 放入列表
    QList<QLabel*> labelList = {ui->label1, ui->label2,ui->label3,ui->label4,ui->label5,ui->label6,ui->label7,ui->label8};
    // 遍历label列表,设置样式
    foreach (QLabel* label, labelList) {
        if (label) {  // 判空保护
            label->setStyleSheet(borderStyle);
            label->setContentsMargins(0, 0, 0, 0);  // 上下左右内边距都设为0
            label->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
            label->setWordWrap(true);
        }
    }

    // 设置图片的固定显示尺寸
    const int IMAGE_SIZE = 35;  // 图片实际显示尺寸，可根据需要调整

    //设置风力图
    ui->label1->setFixedSize(45,45);
    QPixmap pix1(":/res/wind.png");
    pix1 = pix1.scaled(IMAGE_SIZE, IMAGE_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label1->setPixmap(pix1);

    //设置PM2.5
    ui->label3->setFixedSize(45,45);
    QPixmap pix2(":/res/pm25.png");
    pix2 = pix2.scaled(IMAGE_SIZE, IMAGE_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label3->setPixmap(pix2);

    //设置湿度
    //图
    ui->label5->setFixedSize(45,45);
    QPixmap pix3(":/res/humidity.png");
    pix3 = pix3.scaled(IMAGE_SIZE, IMAGE_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label5->setPixmap(pix3);

    //设置空气质量
    ui->label7->setFixedSize(45,45);
    QPixmap pix4(":/res/aqi.png");
    pix4 = pix4.scaled(IMAGE_SIZE, IMAGE_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label7->setPixmap(pix4);

    QList<QPair<QPair<QLabel*, QLabel*>, QPair<int, int>>> labelGroups = {
        {{ui->label1, ui->label2}, {0, 0}},  // 风力组，位置(0,0)
        {{ui->label3, ui->label4}, {0, 1}},  // PM2.5组，位置(0,1)
        {{ui->label5, ui->label6}, {1, 0}},  // 湿度组，位置(1,0)
        {{ui->label7, ui->label8}, {1, 1}}   // 空气质量组，位置(1,1)
    };

    // 循环处理所有组
    foreach (const auto& group, labelGroups) {
        QLabel* labelLeft = group.first.first;   //label组
        QLabel* labelRight = group.first.second; //gird设置位置
        int row = group.second.first;
        int col = group.second.second;

        addLabelPairToGrid(grid, labelLeft, labelRight, row, col);
    }

}



air_quality::~air_quality()
{
    delete ui;
}


//QHBox水平列，排成一行，Qgrid编排成田字格，可设置行+列，田字格
void air_quality::addLabelPairToGrid(QGridLayout *gridLayout, QLabel *label1, QLabel *label2, int row, int col)
{

    if (!gridLayout || !label1 || !label2) return;

    // 创建水平布局
    QHBoxLayout *hLayout = new QHBoxLayout();
    hLayout->setSpacing(0);          // 组内无间距
    hLayout->setContentsMargins(0, 0, 0, 0);  // 无内边距
    hLayout->addWidget(label1);
    hLayout->addWidget(label2);

    // 将HBox添加到Grid布局的指定行列
    gridLayout->addLayout(hLayout, row, col);
}

void air_quality::receiveTodayData(const Today &todayData)
{
    pic  = todayData.pic;
    hum = todayData.shidu;
    pm25 = QString::number(todayData.pm25);
    quality = todayData.quality;
    fl = todayData.fl;
    fx = todayData.fx;

    updateUI();
}


void air_quality::updateUI()
{
    //设置风力值
    ui->label2->setFixedSize(50,45);
    ui->label2->setText(fx+"<br>"+fl);

    //设置PM2.5值
    ui->label4->setFixedSize(50,45);
    ui->label4->setText("PM2.5<br>"+QString(pm25));

    //设置湿度值
    ui->label6->setFixedSize(50,45);
    ui->label6->setText("湿度<br>"+hum);

    //设置空气质量值
    ui->label8->setFixedSize(50,45);
    ui->label8->setText("空气质量<br>"+quality);

}



