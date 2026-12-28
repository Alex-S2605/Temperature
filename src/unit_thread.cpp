#include "unit_thread.h"
#include "data_module.h"

#include <QDebug>

UnitThread::UnitThread()
    : mIsWork(true)
{}

UnitThread::~UnitThread() {
    qDebug() << "UnitThread::~UnitThread begin";
    foreach(QThread * thr, mUCalcThread) thr->quit();
    qDebug() << "UnitThread::~UnitThread after quit";
    foreach(QThread * thr, mUCalcThread) thr->wait();
    qDebug() << "UnitThread::~UnitThread end";
    // Здесь уничтожить всё, что создавалось
}

void UnitThread::slotOnStarted() {
    qDebug() << "UnitThread::slotOnStarted begin";
    Data_Module::drawIsOver = true;
    mCountStep = 0;
    mCountStepAll = 0;
    Data_Module::startTime = QTime::currentTime();
    Data_Module::myThreadCells.clear();
    foreach (MyCell * cell, Data_Module::myCells) {
        if (cell == nullptr) {
            Data_Module::myThreadCells << nullptr;
        }
        else {
            auto * newCell = new MyCell;
            *newCell = *cell;
            Data_Module::myThreadCells << newCell;
            Data_Module::myActiveThreadCells << newCell;
            // qDebug() << "UnitThread::slotOnStarted newCell" << newCell->r << newCell->c << newCell->temperature;
        }
    }
    int bordersBegin = 0;
    int cellsBegin = 0;
    for (int i = 0; i < Data_Module::threadsNumber; i++) {
        auto * borderSignal = new BorderSignal(this);
        mBorderSignalVect << borderSignal;
        QThread * thr = new QThread(this);
        qDebug() << "UnitThread::slotOnStarted thr" << i << thr << borderSignal;
        auto * unitedCalculation = new UnitedCalculation;
        connect(borderSignal, &BorderSignal::signalBordersStart,
                unitedCalculation, &UnitedCalculation::slotUnitedBordersCalc, Qt::QueuedConnection);
        connect(unitedCalculation, &UnitedCalculation::signalUnitedBordersIsOver,
                this, &UnitThread::slotUnitedBordersIsOver, Qt::QueuedConnection);
        connect(borderSignal, &BorderSignal::signalCellsStart,
                unitedCalculation, &UnitedCalculation::slotUnitedCellsCalc, Qt::QueuedConnection);
        connect(unitedCalculation, &UnitedCalculation::signalUnitedCellsIsOver,
                this, &UnitThread::slotUnitedCellsIsOver, Qt::QueuedConnection);
        unitedCalculation->moveToThread(thr);
        mUCalcThread << thr;
        connect(thr, &QThread::finished, unitedCalculation, &QObject::deleteLater);
        thr->start();
        mBordersFirst << bordersBegin;
        bordersBegin += (Data_Module::myBorder.size() - bordersBegin) / (Data_Module::threadsNumber - i);
        mBordersLimit << bordersBegin;
        mCellsFirst << cellsBegin;
        cellsBegin += (Data_Module::myActiveThreadCells.size() - cellsBegin) / (Data_Module::threadsNumber - i);
        mCellsLimit << cellsBegin;
        qDebug() << "main_window::slotMultiThreadPlay for " << bordersBegin << cellsBegin;
    }
    qDebug() << "main_window::slotMultiThreadPlay" << Data_Module::myBorder.size() << Data_Module::myActiveThreadCells.size();
    slotUnitedBordersStart();
}

void UnitThread::slotUnitedBordersStart() {
    // qDebug() << "UnitThread::slotUnitedBordersStart begin";
    mBordersIsOver = 0;
    for (int i = 0; i < Data_Module::threadsNumber; i++) {
        // qDebug() << "UnitThread::slotUnitedBordersStart" << mBordersFirst[i] << bordersLimit[i];
        emit mBorderSignalVect[i]->signalBordersStart(mBordersFirst[i], mBordersLimit[i]);
    }
}

void UnitThread::slotUnitedBordersIsOver() {
    mBordersIsOver++;
    // qDebug() << "UnitThread::slotUnitedBordersIsOver" << iBordersIsOver;
    if (mBordersIsOver >= Data_Module::threadsNumber) {
        // Этап расчёта границ закончен
        // qDebug() << "UnitThread::slotUnitedBordersIsOver IsOver" << iBordersIsOver;
        slotUnitedCellsStart();
    }
}

void UnitThread::slotUnitedCellsStart() {
    // qDebug() << "UnitThread::slotUnitedCellsStart begin";
    mCellsIsOver = 0;
    for (int i = 0; i < Data_Module::threadsNumber; i++) {
        // qDebug() << "UnitThread::slotUnitedCellsStart" << cellsFirst[i] << cellsLimit[i];
        emit mBorderSignalVect[i]->signalCellsStart(mCellsFirst[i], mCellsLimit[i]);
    }

}

void UnitThread::slotUnitedCellsIsOver() {
    mCellsIsOver++;
    // qDebug() << "UnitThread::slotUnitedCellsIsOver" << iCellsIsOver;
    if (mCellsIsOver >= Data_Module::threadsNumber) {
        // Этап расчёта ячеек закончен
        // qDebug() << "UnitThread::slotUnitedCellsIsOver IsOver" << iCellsIsOver;
        mCountStep++;
        mCountStepAll++;
        if (Data_Module::drawIsOver) {
            Data_Module::drawIsOver = false;
            foreach (MyCell * cell, Data_Module::myCells) {
                if (cell != nullptr) {
                    cell->mTemperature = Data_Module::myThreadCells[cell->mR * Data_Module::letterWidth + cell->mC]->mTemperature;
                }
            }
            emit signalToDraw(mCountStep);
            // if (!isWork) {
            //     qDebug() << "l_unit_thread::slotUnitedCellsIsOver emit  signalIsStop";
            //     emit  signalIsStop();
            //     return;
            // }
            mCountStep = 0;
        }
        if (mIsWork) {
            slotUnitedBordersStart();
        }
        else {
            emit signalIsStop();
            Data_Module::drawIsOver = false;
            foreach (MyCell * cell, Data_Module::myCells) {
                if (cell != nullptr) {
                    cell->mTemperature = Data_Module::myThreadCells[cell->mR * Data_Module::letterWidth + cell->mC]->mTemperature;
                }
            }
            emit signalToDraw(mCountStep);
        }
        // Код ниже для случая, если моделирование надо остановить через 1000 секунд
        // if (mCountStepAll >= 1000 / Data_Module::step) {
        //     emit signalIsStop();
        //     Data_Module::drawIsOver = false;
        //     foreach (MyCell * cell, Data_Module::myCells) {
        //         if (cell != nullptr) {
        //             cell->mTemperature = Data_Module::myThreadCells[cell->mR * Data_Module::letterWidth + cell->mC]->mTemperature;
        //         }
        //     }
        //     emit signalToDraw(mCountStep);
        // }
        // else slotUnitedBordersStart();
    }
}

void UnitThread::slotMultiThreadStop() {
    qDebug() << "UnitThread::slotMultiThreadStop";
    mIsWork = false;
}
