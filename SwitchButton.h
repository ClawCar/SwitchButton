#ifndef SWITCHBUTTON_H
#define SWITCHBUTTON_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QPropertyAnimation> // 属性动画类


namespace Ui {
class SwitchButton;
}
class SwitchButton : public QWidget
{
    Q_OBJECT

public:
    explicit SwitchButton(QWidget *parent = 0);
    ~SwitchButton();
public slots:
    void onPropertyAnimationValueChange(const QVariant & value);
protected:
    void paintEvent(QPaintEvent *event)override;
    void mousePressEvent(QMouseEvent *event)override;
    void resizeEvent(QResizeEvent *event)override;

private:
    Ui::SwitchButton *ui;

    bool isOff = true; // 默认开发为关闭状态
    QBrush offBgBrush = Qt::black; // 默认关闭状态下的背景颜色为白色
    QBrush onBgBrush = Qt::blue; // 默认打开状态下的背景颜色为白色

    QBrush offIndicatorBrush = Qt::red; // 默认关闭状态下的滑块背景颜色为白色
    QBrush onIndicatorBrush = Qt::green; // 默认开启状态下的滑块背景颜色为白色

    QString offText = "OFF"; // 关闭时显示的字体
    QString onText = "ON";  // 打开时显示的字体
    int fontSize = 30;  // 设置显示字体的大小

    QPropertyAnimation* propertyAnimation = nullptr;
    int currentX; // 设置当前的X坐标
};

#endif // SWITCHBUTTON_H
