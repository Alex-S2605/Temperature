#include "united_calculation.h"
#include "data_module.h"

#include <QDebug>

UnitedCalculation::UnitedCalculation() {}

UnitedCalculation::~UnitedCalculation() {
    qDebug() << "UnitedCalculation::~UnitedCalculation";
}

void UnitedCalculation::slotUnitedBordersCalc(int inBegin, int inEnd) {
    // qDebug() << "UnitedCalculation::slotUnitedBordersCalc begin" << inBegin << inEnd << thread();
    double t0;
    double t1;
    for (int iBorder = inBegin; iBorder < inEnd; iBorder++) {
        T_My_Border * pBorder = &Data_Module::myBorder[iBorder];
        if (pBorder->c0 == -1) {
            t0 = Data_Module::sourceT;
        }
        else {
            t0 = Data_Module::myThreadCells[pBorder->r0 * Data_Module::letterWidth
                                         + pBorder->c0]->mTemperature;
        }
        t1 = Data_Module::myThreadCells[pBorder->r1 * Data_Module::letterWidth
                                     + pBorder->c1]->mTemperature;
        pBorder->dt = (t0 - t1) * Data_Module::conductivity * Data_Module::step;
    }
    emit signalUnitedBordersIsOver();
    // qDebug() << "UnitedCalculation::slotUnitedBordersCalc IsOver";
}

void UnitedCalculation::slotUnitedCellsCalc(int inBegin, int inEnd) {
    // qDebug() << "UnitedCalculation::slotUnitedCellsStart" << inBegin << inEnd;
    for (int i = inBegin; i < inEnd; i++) {
        auto * cell0 = Data_Module::myActiveThreadCells[i];
        // qDebug() << "UnitedCalculation::slotUnitedCellsStart" << r << c << cell0 << cell0->B0 << cell0->B1 << cell0->B2 << cell0->B3
        //          << cell0->iB0 << cell0->iB1 << cell0->iB2 << cell0->iB3;
        if (cell0->mB0 > -1) {
            double dt = -Data_Module::myBorder[cell0->mB0].dt;
            cell0->mTemperature += dt;
            // qDebug() << "calc cell R" << dt << cell0->temperature;
        }
        if (cell0->mB1 > -1) {
            double dt = Data_Module::myBorder[cell0->mB1].dt;
            cell0->mTemperature += dt;
            // qDebug() << "calc cell L" << dt << cell0->temperature << Data_Module::myBorder[cell0->iB1].r0 << Data_Module::myBorder[cell0->iB1].c0;
        }
        if (cell0->mB2 > -1) {
            cell0->mTemperature -= Data_Module::myBorder[cell0->mB2].dt;
            // qDebug() << "calc cell B" << Data_Module::myBorder[cell0->iB2].dt << cell0->temperature;
        }
        if (cell0->mB3 > -1) {
            cell0->mTemperature += Data_Module::myBorder[cell0->mB3].dt;
            // qDebug() << "calc cell T" << Data_Module::myBorder[cell0->iB3].dt << cell0->temperature;
        }
    }
    emit signalUnitedCellsIsOver();
}
