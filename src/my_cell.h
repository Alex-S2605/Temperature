#ifndef MY_CELL_H
#define MY_CELL_H

#include <stdint.h>

struct T_My_Border {
    int r0, c0, r1, c1; // r - строка (сверху вниз), c - столбец. Ячейка 0, ячейка 1
    double dt; // Перенос температуры к соответствующей ячейке
};

class MyCell
{
public:
    MyCell(double inTemperature = 0.);

public:
    int mR, mC;
    // T_My_Border * B0;
    // T_My_Border * B1;
    // T_My_Border * B2;
    // T_My_Border * B3; // границы с соседними ячейками. По порядку: право; лево; низ; верх
    int mB0;
    int mB1;
    int mB2;
    int mB3; // границы с соседними ячейками. По порядку: право; лево; низ; верх
    double mTemperature; // Температура
};

#endif // MY_CELL_H
