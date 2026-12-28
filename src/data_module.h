#ifndef DATA_MODULE_H
#define DATA_MODULE_H

#include "my_cell.h"

#include <QVector>
#include <QTime>
typedef QVector <MyCell *> typeVectorCells;
typedef QVector <T_My_Border> typeVectorBorder;

class Data_Module
{
public:
    Data_Module();
    static int cellSize; // Размер пикселя
    static int letterHeight; // Высота
    static int letterWidth; // Ширина
    static int letterlargeR; // Большой радиус закругления Ширина буквы = 2 * LetterlargeR + 1
    static int letterSmallR; // Малый радиус закругления
    static double sourceT; // Температура источника. Постоянна на протяжении всего времени.
    static double startBorderT; // Температура тела вначале
    static double conductivity; // Условная теплопроводность. Сколько градусов передаст ячейка за 1 секунду при разнице температур ячеек в 1 градус
    static int stepDegree; // 2 в этой степени будет шаг моделирования.
    static double step; // Шаг моделирования.
    static double Time; // Время моделирования.
    static QTime startTime; // Время начала решения
    static typeVectorCells myThreadCells; // Массив ячеек для расчётов в потоке
    static typeVectorCells myActiveThreadCells; // Массив ячеек для расчётов в потоке без пустых
    static typeVectorCells myCells; // Массив ячеек для отрисовки
    static typeVectorCells myActiveCells; // Массив ячеек для расчёта
    static typeVectorBorder myBorder; // Массив границ
    static int threadsNumber; // Число потоков
    static bool drawIsOver; // Отрисовка закончена

    static void debugCell(int r, int c);

};

#endif // DATA_MODULE_H
