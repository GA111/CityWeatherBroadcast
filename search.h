#ifndef SEARCH_H
#define SEARCH_H

#include <QWidget>

namespace Ui {
class search;
}

class search : public QWidget
{
    Q_OBJECT

public:
    explicit search(QWidget *parent = nullptr);
    ~search();

signals:
    void cityCodeReady(const QString &code);  // 发送城市编码的信号

private slots:
    void on_search_btn_clicked();              // 搜索按钮点击槽函数

private:
    QMap<QString,QString> cityList;
    Ui::search *ui;

    QString cityCode;
};

#endif // SEARCH_H
