#ifndef WEATHERDATA_H
#define WEATHERDATA_H
#include<QString>

class Today{
public:
    Today(){
        city = "北京";
        wendu = "10℃";
        shidu = "0%";
        pm25 = 0;
        quality = "良";

        type = "无数据";

        notice = "天朗气清";

        fl = "两级";
        fx = "南风";

        high = "18℃";
        low = "8℃";

        pic = ":/res/type/Qing.png";
    }
    QString city;
    QString wendu;
    QString shidu;
    int pm25;
    QString quality;

    QString type;
    QString notice;
    QString fl;
    QString fx;
    QString high;
    QString low;
    QString pic;
};

class Day{
public:
    Day(){
        type = "多云";
        high = "18℃";
        low = "8℃";
        fl = "两级";
        fx = "南风";
        pic = ":/res/type/Qing.png";
    }

    QString type;
    QString fl;
    QString fx;
    QString high;
    QString low;
    QString pic;
};

#endif // WEATHERDATA_H
