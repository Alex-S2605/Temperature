#ifndef UNIT_THREAD_H
#define UNIT_THREAD_H

#include "border_signal.h"
#include "united_calculation.h"

#include <QObject>
#include <QThread>

class UnitThread : public QObject
{
    Q_OBJECT
public:
    UnitThread();
    ~UnitThread();

public slots:
    void slotOnStarted();
    void slotMultiThreadStop();
    // void slotUnitedBordersStart(int inBegin, int inEnd);
    // void slotUnitedCellsStart(int inBegin, int inEnd);

private:
    QVector <BorderSignal *> mBorderSignalVect;
    QVector <UnitedCalculation *> mUCalcVect;
    QVector <QThread *> mUCalcThread;
    QVector <int> mBordersFirst;
    QVector <int> mBordersLimit;
    int mBordersIsOver;
    int mCellsIsOver;
    QVector <int> mCellsFirst;
    QVector <int> mCellsLimit;
    int mCountStep;
    quint32 mCountStepAll;
    bool mIsWork;

private slots:
    void slotUnitedBordersStart();
    void slotUnitedBordersIsOver();
    void slotUnitedCellsStart();
    void slotUnitedCellsIsOver();

signals:
    void signalUnitedBordersIsOver();
    void signalUnitedCellsIsOver();
    void signalToDraw(int);
    void signalIsStop();
};

#endif // UNIT_THREAD_H
