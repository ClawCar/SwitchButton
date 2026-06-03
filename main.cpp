#include "SwitchButton.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    SwitchButton w;
    w.show();

    return a.exec();
}
