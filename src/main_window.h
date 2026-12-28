#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "united_calculation.h"
#include "border_signal.h"

#include <QMainWindow>
#include <QLabel>
#include "mylabel.h"
#include <QPushButton>
#include <QTimer>
#include <QThread>
#include <QSpinBox>

typedef enum {None, RealTime, OneThread, MultiThread} enPlay;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setPicselColor(uint16_t inR, uint16_t inC, double inT);
    void picselInf();
    void drawLetter();
    void toBegin();
    // void oneThreadPlay();

    MyLabel * mL_Image;
    QSpinBox * mSB_Row;
    QSpinBox * mSB_Column;
    int mPreviousRow;
    int mPreviousColumn;
    QLabel * mL_Temperature;
    QLabel * mL_Time;
    QLabel * mL_Acceleration;
    QPushButton * mPB_Step;
    QPushButton * mPB_RealTimePlay;
    QPushButton * mPB_OneThreadPlay;
    QPushButton * mPB_MultiThreadPlay;
    QPushButton * mPB_Pause;
    QPushButton * mPB_ToStart;
    QLabel * mL_ThreadsNumber;
    QImage mIm;
    int mMyWidth, mMyHeight;
    QTimer mPlayTimer;

    QVector <BorderSignal *> mBorderSignalVect;
    QVector <UnitedCalculation *> mCalcVect;
    QVector <QThread *> mCalcThread;
    QVector <int> mPordersFirst;
    QVector <int> mPordersLimit;
    int mBordersIsOver;
    int mCellsIsOver;
    QVector <int> mCellsFirst;
    QVector <int> mCellsLimit;
    QThread * mThreadMulti;
    enPlay mPlay;
    bool mStopOneThreadPlay;
    bool mPToStart;

private slots:
    void slotStepExecute();
    void slotOneStep();
    void slotRealTimePlay();
    void slotOneThreadPlay();
    void slotMultiThreadStart();
    void slotMultiThreadIsStop();
    void slotPause();
    void slotToStart();
    void slotDrawFromThread(int inCountStep);
    void slotCoord(int inX, int inY);

signals:
    void signalOneThreadPlay();
    void signalMultiThreadStop();

};

#endif // MAIN_WINDOW_H
