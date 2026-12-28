#ifndef UnitedCalculation_H
#define UnitedCalculation_H

#include <QObject>

class UnitedCalculation : public QObject
{
    Q_OBJECT
public:
    UnitedCalculation();
    ~UnitedCalculation();

public slots:
    void slotUnitedBordersCalc(int inBegin, int inEnd);
    void slotUnitedCellsCalc(int inBegin, int inEnd);

signals:
    void signalUnitedBordersIsOver();
    void signalUnitedCellsIsOver();
};

#endif // UnitedCalculation_H
