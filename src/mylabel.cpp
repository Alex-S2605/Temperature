#include "mylabel.h"
#include "data_module.h"

MyLabel::MyLabel(QWidget* parent)
    : QLabel(parent)
{
}

void MyLabel::mousePressEvent(QMouseEvent *ev) {
    if (ev->button() == Qt::LeftButton) {
        qDebug() << "MyLabel::mousePressEvent" << ev->pos() << ev->position().x() << ev->position().y();
        int x = ev->position().x() / Data_Module::cellSize - 2;
        int y = ev->position().y() / Data_Module::cellSize - 2;
        if (x >= 0 && y >= 0) {
            emit signalCoord(x, y);
        }
    }
};
