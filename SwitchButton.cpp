#include "SwitchButton.h"
#include "ui_SwitchButton.h"

SwitchButton::SwitchButton(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SwitchButton)
{
    ui->setupUi(this);
    propertyAnimation = new QPropertyAnimation(this); // 创建一个属性动画对象
    propertyAnimation->setTargetObject(this); // 设置目标对象
    propertyAnimation->setDuration(300); // 设置动画过渡为300 毫秒
    currentX = height()/2;
    connect(propertyAnimation,&QPropertyAnimation::valueChanged,this,&SwitchButton::onPropertyAnimationValueChange);
}

SwitchButton::~SwitchButton()
{
    delete ui;
}

void SwitchButton::paintEvent(QPaintEvent *event){
    Q_UNUSED(event);
    QPainter painter(this); // 在当前界面中作画
    painter.setRenderHint(QPainter::Antialiasing,true); // 设置狂锯齿
    // 画背景矩形的样式
    painter.setPen(Qt::NoPen);  // 先画背景,扔掉画笔
    painter.setBrush(isOff ? offBgBrush : onBgBrush); // 设置画刷
    painter.drawRoundedRect(this->rect(), height()/2, height()/2); // 画矩形

    // 画滑块的样式
    painter.setBrush(isOff ? offIndicatorBrush : onIndicatorBrush);
    /*
    QPoint indicatorCenter; // 滑块圆心的位置

    if(isOff){
        indicatorCenter = QPoint(height()/2,height()/2); // 如果是关闭状态,圆心的位置为x,y 均为高度的一半
    }else{
        indicatorCenter = QPoint(width() - (height()/2),height()/2); // 如果是关闭状态,圆心的位置x = 宽度,y 均为高度的一半
    }
    painter.drawEllipse(indicatorCenter,height()/2 - 10,height()/2 - 10); // 画圆,减10的作用是让滑块和背景有一定间距
    */
    painter.drawEllipse(QPoint(currentX,height()/2),height()/2 - 10,height()/2 - 10); // 画圆,减10的作用是让滑块和背景有一定间距
    // 设置文字
    painter.setPen(Qt::white);
    painter.setFont(QFont("宋体",fontSize));
    painter.drawText(this->rect(),Qt::AlignCenter,isOff ? offText : onText);
}

void SwitchButton::mousePressEvent(QMouseEvent *event)
{
	Q_UNUSED(event);
    if(event->button() == Qt::LeftButton){ // 如果按下的是鼠标左键
        // 如果当前是关闭状态设置动画为前进动画，如果当前是开启状态设置动画为后退动画
        isOff ? propertyAnimation->setDirection(QVariantAnimation::Forward) : propertyAnimation->setDirection(QVariantAnimation::Backward);
        isOff = !isOff;
        //update(); // 刷新一下页面
        propertyAnimation->start();
    }
}

void SwitchButton::resizeEvent(QResizeEvent *event)
{
    propertyAnimation->setStartValue(height()/2); // 设置动画的开始值
    propertyAnimation->setEndValue(width() - (height()/2)); // 设置动画的结束值

}

void SwitchButton::onPropertyAnimationValueChange( const QVariant& value)
{
    currentX = value.toInt();
    update();
}
