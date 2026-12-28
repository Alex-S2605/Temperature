#include "data_module.h"

#include <math.h>
#include <QDebug>

int Data_Module::cellSize; // Размер пикселя
int Data_Module::letterHeight; // Высота
int Data_Module::letterWidth; // Ширина
int Data_Module::letterlargeR; // Большой радиус закругления Шприна буквы = 2 * LetterlargeR + 1
int Data_Module::letterSmallR; // Малый радиус закругления
double Data_Module::sourceT; // Температура источника. Постоянна на протяжении всего времени.
double Data_Module::startBorderT; // Температура тела вначале
double Data_Module::conductivity; // Условная теплопроводность. Сколько градусов передаст ячейка за 1 секунду при разнице температур ячеек в 1 градус
int Data_Module::stepDegree; // 2 в этой степени будет шаг моделирования.
double Data_Module::step; // Шаг моделирования.
double Data_Module::Time; // Время моделирования.
QTime Data_Module::startTime; // Время начала решения
typeVectorCells Data_Module::myThreadCells; // Массив ячеек для расчётов в потоке
typeVectorCells Data_Module::myActiveThreadCells; // Массив ячеек для расчётов в потоке без пустых
typeVectorCells Data_Module::myCells; // Массив ячеек для отрисовки
typeVectorCells Data_Module::myActiveCells; // Массив ячеек для расчёта
typeVectorBorder Data_Module::myBorder; // Массив границ
int Data_Module::threadsNumber; // Число потоков
bool Data_Module::drawIsOver; // Отрисовка закончена

Data_Module::Data_Module() {}

void Data_Module::debugCell(int r, int c) {
    auto * cell = myCells[r * letterWidth + c];
    if (cell) {
        qDebug() << "Data_Module::debugCell" << r << c << cell->mB0 << cell->mB1 << cell->mB2 << cell->mB3;
    }
    else qDebug() << "Data_Module::debugCell ---------";
}
