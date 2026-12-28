#include "main_window.h"
#include "data_module.h"
#include "unit_thread.h"

#include <QMouseEvent>
#include <QStatusBar>
#include <QToolTip>

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , mPreviousRow(0)
    , mPreviousColumn(0)
    , mThreadMulti(nullptr)
    , mPlay(None)
    , mStopOneThreadPlay(false)
    , mPToStart(false)
{
    /*
    // Добавьте после создания L_Image:
    L_Image->setMouseTracking(true);  // Включаем отслеживание мыши без нажатия
    setMouseTracking(true);           // Для всего окна

    // Добавьте создание метки для отображения температуры
    L_TemperatureInfo = new QLabel("Температура: --°C");
    statusBar()->addWidget(L_TemperatureInfo);  // Добавляем в статусбар
*/
    Data_Module::Time = 0;
    QWidget * W_Nain = new QWidget;
    QHBoxLayout * HBL_Main = new QHBoxLayout;
    mL_Image = new MyLabel;
    mMyWidth = (Data_Module::letterWidth + 4) * Data_Module::cellSize;
    mMyHeight = (Data_Module::letterHeight + 4) * Data_Module::cellSize;
    // im = QImage(Data_Module::letterWidth * 6 + 20, Data_Module::letterHeight * 6 + 20, QImage::Format_Grayscale16);
    mIm = QImage(mMyWidth, mMyHeight, QImage::Format_ARGB32);
    mIm.fill(Qt::darkGreen);
    QRgb rgb;
    uint8_t c8;
    for(int i = 0; i < mMyHeight; i++) {
        for (int j = 0; j < Data_Module::cellSize * 2; j++) {
            c8 = 255;
            rgb = qRgb(c8, 0, 0);
            mIm.setPixel(j, i, rgb);
        }
    }

    QVBoxLayout * VBL_Right = new QVBoxLayout;
    QHBoxLayout * HBL_Row = new QHBoxLayout;
    HBL_Row->addWidget(new QLabel("Строка "));
    mSB_Row = new QSpinBox;
    mSB_Row->setRange(0, Data_Module::letterHeight - 1);
    mSB_Row->setValue(0);
    HBL_Row->addWidget(mSB_Row);
    VBL_Right->addLayout(HBL_Row);
    QHBoxLayout * HBL_Column = new QHBoxLayout;
    HBL_Column->addWidget(new QLabel("Столбец "));
    mSB_Column = new QSpinBox;
    mSB_Column->setRange(0, Data_Module::letterWidth - 1);
    mSB_Column->setValue(0);
    HBL_Column->addWidget(mSB_Column);
    VBL_Right->addLayout(HBL_Column);

    // drawLetter();
    mL_Image->setPixmap(QPixmap::fromImage(mIm));
    HBL_Main->addWidget(mL_Image);

    mL_Temperature = new QLabel;
    VBL_Right->addWidget(mL_Temperature);

    mL_Time = new QLabel("0.000");
    VBL_Right->addWidget(mL_Time);
    mL_Acceleration = new QLabel("--------");
    VBL_Right->addWidget(mL_Acceleration);
    mPB_Step = new QPushButton;
    mPB_Step->setText("  Step  ");
    mPB_Step->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_Step->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_Step);
    mPB_RealTimePlay = new QPushButton;
    mPB_RealTimePlay->setText("  Real Time Play  ");
    mPB_RealTimePlay->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_RealTimePlay->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_RealTimePlay);
    mPB_OneThreadPlay = new QPushButton;
    mPB_OneThreadPlay->setText("  One Thread Play  ");
    mPB_OneThreadPlay->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_OneThreadPlay->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_OneThreadPlay);
    mPB_MultiThreadPlay = new QPushButton;
    mPB_MultiThreadPlay->setText("  Multi Thread Play  ");
    mPB_MultiThreadPlay->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_MultiThreadPlay->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_MultiThreadPlay);
    mL_ThreadsNumber = new QLabel("Потоков");
    VBL_Right->addWidget(mL_ThreadsNumber);
    mPB_Pause = new QPushButton;
    mPB_Pause->setText("  Пауза  ");
    mPB_Pause->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_Pause->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_Pause);
    mPB_ToStart = new QPushButton;
    mPB_ToStart->setText("  К началу  ");
    mPB_ToStart->setFixedSize(200, 40);  // ширина 100, высота 40 пикселей
    mPB_ToStart->setStyleSheet("background-color: lightblue;");
    VBL_Right->addWidget(mPB_ToStart);
    HBL_Main->addLayout(VBL_Right);
    W_Nain->setLayout(HBL_Main);
    setCentralWidget(W_Nain);
    mPlayTimer.setInterval(Data_Module::step * 1000);
    connect(mPB_Step, &QAbstractButton::pressed, this, &MainWindow::slotOneStep, Qt::QueuedConnection);
    connect(mPB_RealTimePlay, &QAbstractButton::pressed, this, &MainWindow::slotRealTimePlay, Qt::QueuedConnection);
    connect(&mPlayTimer, &QTimer::timeout, this, &MainWindow::slotStepExecute, Qt::QueuedConnection);
    connect(mPB_OneThreadPlay, &QAbstractButton::pressed, this, &MainWindow::slotOneThreadPlay, Qt::QueuedConnection);
    connect(this, &MainWindow::signalOneThreadPlay, this, &MainWindow::slotOneThreadPlay, Qt::QueuedConnection);
    connect(mPB_MultiThreadPlay, &QAbstractButton::pressed, this, &MainWindow::slotMultiThreadStart, Qt::QueuedConnection);
    connect(mPB_Pause, &QAbstractButton::pressed, this, &MainWindow::slotPause, Qt::QueuedConnection);
    connect(mPB_ToStart, &QAbstractButton::pressed, this, &MainWindow::slotToStart, Qt::QueuedConnection);
    mPB_Pause->setEnabled(false);
    mPB_ToStart->setEnabled(false);
    drawLetter();
    // L_Image->setPixmap(QPixmap::fromImage(im));
    connect(mSB_Row, &QSpinBox::valueChanged, this, [=]() { drawLetter(); }, Qt::QueuedConnection);
    connect(mSB_Column, &QSpinBox::valueChanged, this, [=]() { drawLetter(); }, Qt::QueuedConnection);
    connect(mL_Image, &MyLabel::signalCoord, this, &MainWindow::slotCoord, Qt::QueuedConnection);
}

MainWindow::~MainWindow() {
}
/*
void MainWindow::enterEvent(QEnterEvent *event)
{
    // При входе мыши в окно включаем отслеживание
    L_Image->setMouseTracking(true);
    QMainWindow::enterEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    // Получаем позицию мыши относительно L_Image
    QPoint pos = L_Image->mapFrom(this, event->position().toPoint());

    // Проверяем, находится ли курсор в пределах изображения
    if (pos.x() >= 0 && pos.x() < im.width() &&
        pos.y() >= 0 && pos.y() < im.height()) {

        // координаты пикселя в координаты ячейки
        // 2 клетки от края (как в setPicselColor)
        int cellCol = pos.x() / Cl_Data_Module::cellSize - 2;
        int cellRow = pos.y() / Cl_Data_Module::cellSize - 2;

        // Проверяем, попадает ли в область буквы
        if (cellRow >= 0 && cellRow < Cl_Data_Module::letterHeight &&
            cellCol >= 0 && cellCol < Cl_Data_Module::letterWidth) {

            // Получаем ячейку
            cl_My_Cell * cell = Cl_Data_Module::myCells[cellRow * Cl_Data_Module::letterWidth + cellCol];

            if (cell) {
                // Обновляем информацию о температуре
                QString tempText = QString("Температура: %1°C (ячейка [%2,%3])")
                                       .arg(cell->temperature, 0, 'f', 3)
                                       .arg(cellRow)
                                       .arg(cellCol);
                L_TemperatureInfo->setText(tempText);

                QToolTip::showText(event->globalPosition().toPoint(),
                                   QString("T = %1°C").arg(cell->temperature, 0, 'f', 3));
            } else {
                L_TemperatureInfo->setText("Температура: --°C (пустая ячейка)");
            }
        } else {
            L_TemperatureInfo->setText("Температура: --°C (вне области)");
        }
    } else {
        L_TemperatureInfo->setText("Температура: --°C");
    }

    QMainWindow::mouseMoveEvent(event);
}

*/
void MainWindow::setPicselColor(uint16_t inR, uint16_t inC, double inT) {
    double cT = (inT - Data_Module::startBorderT) * 256 / (Data_Module::sourceT - Data_Module::startBorderT);
    if (cT > 255.) {
        cT = 255.;
    }
    uint8_t iCT = cT;
    uint16_t baseC = (inC + 2) * Data_Module::cellSize;
    uint16_t baseR = (inR + 2) * Data_Module::cellSize;
    uint16_t maxC = baseC + Data_Module::cellSize;
    uint16_t maxR = baseR + Data_Module::cellSize;
    for(int i = baseR; i < maxR; i++) { // по вертикали
        for (int j = baseC; j < maxC; j++) { // по горизонтали
            mIm.setPixel(j, i, qRgb(iCT, 0, 255 - iCT));
        }
    }
}

void MainWindow::picselInf() {
    int inR = mSB_Row->value();
    int inC = mSB_Column->value();
    auto * previousCell = Data_Module::myCells[mPreviousRow * Data_Module::letterWidth + mPreviousColumn];
    if (previousCell == nullptr && (mPreviousRow != inR || mPreviousColumn != inC)) {
        uint16_t baseC = (mPreviousColumn + 2) * Data_Module::cellSize;
        uint16_t baseR = (mPreviousRow + 2) * Data_Module::cellSize;
        uint16_t maxC = baseC + Data_Module::cellSize;
        uint16_t maxR = baseR + Data_Module::cellSize;
        for(int k = baseR; k < maxR; k++) { // по вертикали
            for (int l = baseC; l < maxC; l++) { // по горизонтали
                mIm.setPixel(l, k, qRgb(0, 128, 0));
            }
        }
    }
    auto * cell = Data_Module::myCells[inR * Data_Module::letterWidth + inC];
    uint16_t baseC = (inC + 2) * Data_Module::cellSize;
    uint16_t baseR = (inR + 2) * Data_Module::cellSize;
    uint16_t maxC = baseC + Data_Module::cellSize;
    uint16_t maxR = baseR + Data_Module::cellSize;
    for(int i = baseR; i < maxR; i++) { // по вертикали
        for (int j = baseC; j < maxC; j++) { // по горизонтали
            // im.setPixel(j, i, Qt::white);
            mIm.setPixel(j, i, Qt::darkGreen);
        }
    }
    if (cell != nullptr) {
        mL_Temperature->setText("Температура " + QString::number(cell->mTemperature, 'f', 6));
    }
    else {
        mL_Temperature->setText("Температура ------");
    }
    mPreviousRow = inR;
    mPreviousColumn = inC;
}

void MainWindow::drawLetter() {
    for(int i = 0; i < Data_Module::letterHeight; i++) {
        for (int j = 0; j < Data_Module::letterWidth; j++) {
            auto * cell0 = Data_Module::myCells[i * Data_Module::letterWidth + j];
            if (cell0) {
                setPicselColor(i, j, cell0->mTemperature);
            }
        }
    }
    picselInf();
    mL_Image->setPixmap(QPixmap::fromImage(mIm));
}

void MainWindow::toBegin() {
    // Здесь приведение массива ячеек к исходному состоянию
    foreach (MyCell * cell0, Data_Module::myActiveCells) cell0->mTemperature = Data_Module::startBorderT;
    drawLetter();
    Data_Module::Time = 0;
    mL_Time->setText(QString::number(Data_Module::Time, 'f', 3));
    mL_Acceleration->setText("--------");
    mPB_ToStart->setEnabled(false);
}

void MainWindow::slotStepExecute() {
    if(!Data_Module::startTime.isValid()) Data_Module::startTime = QTime::currentTime();
    // Этап расчёта границ
    int sb = Data_Module::myBorder.size();
    qDebug() << "MainWindow::oneStep sb" << sb;
    double t0;
    double t1;
    for (int iBorder = 0; iBorder < sb; iBorder++) {
        T_My_Border * pBorder = &Data_Module::myBorder[iBorder];
        if (pBorder->c0 == -1) t0 = Data_Module::sourceT;
        else t0 = Data_Module::myCells[pBorder->r0 * Data_Module::letterWidth
                                         + pBorder->c0]->mTemperature;
        t1 = Data_Module::myCells[pBorder->r1 * Data_Module::letterWidth
                                     + pBorder->c1]->mTemperature;
        pBorder->dt = (t0 - t1) * Data_Module::conductivity * Data_Module::step;
        // if (pBorder->dt != 0) {
        //     qDebug() << "MainWindow::oneStep pBorder->dt ++++" << iBorder << pBorder->r0 << pBorder->c0 << t0
        //              << pBorder->r1 << pBorder->c1 << t1 << pBorder->dt;
        // }
    }

    qDebug() << "MainWindow::oneStep before cells";
    // Этап расчёта ячеек
    foreach (MyCell * cell0, Data_Module::myActiveCells) {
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
    // Отрисовка
    drawLetter();
    // L_Image->setPixmap(QPixmap::fromImage(im));
    Data_Module::Time += Data_Module::step;
    mL_Time->setText(QString::number(Data_Module::Time, 'f', 3));
    int msecsFromStart = Data_Module::startTime.msecsTo(QTime::currentTime());
    if (msecsFromStart == 0) {
        msecsFromStart = 1000;
    }
    double acceleration = Data_Module::Time / (msecsFromStart / 1000.);
    mL_Acceleration->setText(QString::number(acceleration, 'f', 3));
    qDebug() << "MainWindow::oneStep end" << Data_Module::Time;
}

void MainWindow::slotOneStep() {
    slotStepExecute();
    mPB_ToStart->setEnabled(true);
}

void MainWindow::slotRealTimePlay() {
    mPB_Step->setEnabled(false);
    mPB_RealTimePlay->setEnabled(false);
    mPB_OneThreadPlay->setEnabled(false);
    mPB_MultiThreadPlay->setEnabled(false);
    mPB_ToStart->setEnabled(true);
    mPlay = RealTime;
    mPB_Pause->setEnabled(true);
    mPlayTimer.start();
    mPlayTimer.blockSignals(false);
}

void MainWindow::slotOneThreadPlay() {
    mPlay = OneThread;
    if (mStopOneThreadPlay) {
        slotPause();
        mStopOneThreadPlay = false;
        return;
    }
    mPB_Step->setEnabled(false);
    mPB_RealTimePlay->setEnabled(false);
    mPB_OneThreadPlay->setEnabled(false);
    mPB_MultiThreadPlay->setEnabled(false);
    mPB_ToStart->setEnabled(true);
    mPB_Pause->setEnabled(true);
    slotStepExecute();

    emit signalOneThreadPlay();
}

void MainWindow::slotMultiThreadStart() {
    mPB_Step->setEnabled(false);
    mPB_RealTimePlay->setEnabled(false);
    mPB_OneThreadPlay->setEnabled(false);
    mPB_Pause->setEnabled(false);
    mPB_MultiThreadPlay->setEnabled(false);
    mPB_Pause->setEnabled(true);
    mPB_ToStart->setEnabled(true);
    Data_Module::threadsNumber = QThread::idealThreadCount();
    mL_ThreadsNumber->setText("Потоков " + QString::number(Data_Module::threadsNumber));
    mThreadMulti = new QThread(this);
    auto * unitThread = new UnitThread;
    unitThread->moveToThread(mThreadMulti);
    connect(mThreadMulti, &QThread::finished, unitThread, &QObject::deleteLater);
    connect(mThreadMulti, &QThread::started, unitThread, &UnitThread::slotOnStarted);
    connect(unitThread, &UnitThread::signalToDraw, this, &MainWindow::slotDrawFromThread, Qt::QueuedConnection);
    connect(this, &MainWindow::signalMultiThreadStop, unitThread, &UnitThread::slotMultiThreadStop, Qt::QueuedConnection);
    connect(unitThread, &UnitThread::signalIsStop, this, &MainWindow::slotMultiThreadIsStop, Qt::QueuedConnection);
    mThreadMulti->start();
    mPlay = MultiThread;
}

void MainWindow::slotMultiThreadIsStop(){
    qDebug() << "MainWindow::slotMultiThreadIsStop begin";
    mThreadMulti->quit();
    qDebug() << "MainWindow::slotMultiThreadIsStop after quit";
    mThreadMulti->wait();
    qDebug() << "MainWindow::slotMultiThreadIsStop after wait";
    mThreadMulti = nullptr;
    mPB_MultiThreadPlay->setEnabled(true);
    qDebug() << "MainWindow::slotMultiThreadIsStop end";
    if (mPToStart) {
        mPToStart = false;
        toBegin();
    }
}

void MainWindow::slotPause() {
    if (mPlay == RealTime) { // Здесь остановка RealTimePlay
        mPlayTimer.blockSignals(true);
        mPlayTimer.stop();
    }
    if (mPlay == OneThread) { // Здесь остановка OneThreadPlay
        mStopOneThreadPlay = true;
    }
    if (mPlay == MultiThread) { // Здесь остановка MultiThreadPlay
        qDebug() << "MainWindow::slotPause emit signalMultiThreadStop";
        emit signalMultiThreadStop();
    }
    mPB_Step->setEnabled(true);
    mPB_RealTimePlay->setEnabled(true);
    mPB_OneThreadPlay->setEnabled(true);
    mPB_MultiThreadPlay->setEnabled(true);
    mPB_Pause->setEnabled(false);
    mPB_ToStart->setEnabled(true);
    mPlay = None;
}

void MainWindow::slotToStart() {
    if (mPlay == MultiThread) {
        mPToStart = true;
        slotPause();
        return;
    }
    else if (mPlay != None) {
        slotPause();
    }
    toBegin();
}

void MainWindow::slotDrawFromThread(int inCountStep) {
    // Отрисовка
    drawLetter();
    // L_Image->setPixmap(QPixmap::fromImage(im));
    Data_Module::Time += Data_Module::step * inCountStep;
    mL_Time->setText(QString::number(Data_Module::Time, 'f', 3));
    int msecsFromStart = Data_Module::startTime.msecsTo(QTime::currentTime());
    if (msecsFromStart == 0) {
        msecsFromStart = 1000;
    }
    double acceleration = Data_Module::Time / (msecsFromStart / 1000.);
    mL_Acceleration->setText(QString::number(acceleration, 'f', 3));
    Data_Module::drawIsOver = true;
    // qDebug() << "MainWindow::slotDrawFromThread end" << inCountStep << Data_Module::Time;
}

void MainWindow::slotCoord(int inX, int inY) {
    mSB_Row->blockSignals(true);
    mSB_Row->setValue(inY);
    mSB_Row->blockSignals(false);
    mSB_Column->setValue(inX);
}
