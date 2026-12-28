#ifndef BORDER_SIGNAL_H
#define BORDER_SIGNAL_H

#include <QObject>

class BorderSignal : public QObject
{
    Q_OBJECT
public:
    BorderSignal(QObject *parent = nullptr);

signals:
    void signalBordersStart(int inBegin, int inEnd);
    void signalCellsStart(int inBegin, int inEnd);
};

#endif // BORDER_SIGNAL_H
