#ifndef MYLABEL_H
#define MYLABEL_H

#include <QLabel>
#include <QMouseEvent>

class MyLabel : public QLabel
{
    Q_OBJECT
public:
    explicit MyLabel(QWidget* parent = nullptr);

protected:
    virtual void mousePressEvent(QMouseEvent *ev);

signals:
    void signalCoord(int, int);

};
#endif // MYLABEL_H
