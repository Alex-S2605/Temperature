#include "data_module.h"
#include "main_window.h"

#include <QApplication>
#include <QFile>
#include <QString>
#include <QTextStream>
#include <QDebug>
#include <cmath>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Data_Module::cellSize = 8;
    QFile inFile("id.in");
    inFile.open(QFile::ReadOnly | QFile::Text);
    QTextStream stream(&inFile);
    stream >> Data_Module::letterHeight;
    stream.readLine(500);
    stream >> Data_Module::letterlargeR;
    Data_Module::letterWidth = Data_Module::letterlargeR * 2 + 1;
    stream.readLine(500);
    stream >> Data_Module::letterSmallR;
    stream.readLine(500);
    stream >> Data_Module::sourceT;
    stream.readLine(500);
    stream >> Data_Module::startBorderT;
    stream.readLine(500);
    stream >> Data_Module::conductivity;
    stream.readLine(500);
    stream >> Data_Module::stepDegree;
    stream.readLine(500);
    inFile.close();
    Data_Module::step = Data_Module::stepDegree >= 0 ? 1 << Data_Module::stepDegree
                                                           : 1. / (1 << -Data_Module::stepDegree);
    qDebug() << Data_Module::letterHeight << Data_Module::letterWidth << Data_Module::letterlargeR
             << Data_Module::letterSmallR << Data_Module::stepDegree << Data_Module::step;
    Data_Module::myCells.resize(Data_Module::letterHeight * Data_Module::letterWidth);
    for (int r = 0; r < Data_Module::letterHeight; r++) { // Отрисовка буквы
        for (int c = 0; c < Data_Module::letterWidth; c++) {
            Data_Module::myCells[r * Data_Module::letterWidth + c] = nullptr;
            if (r < Data_Module::letterlargeR) {
                int32_t  ur = Data_Module::letterlargeR - r;
                ur = ur * ur;
                uint32_t  uc = Data_Module::letterlargeR - c;
                uc = uc * uc;
                ur = sqrt(ur + uc);
                if (ur <= Data_Module::letterlargeR && ur > Data_Module::letterSmallR) {
                    Data_Module::myCells[r * Data_Module::letterWidth + c] = new MyCell;
                }
            }
            else if (r >= Data_Module::letterHeight - Data_Module::letterlargeR) {
                int32_t  ur = Data_Module::letterlargeR - (Data_Module::letterHeight - r) + 1;
                ur = ur * ur;
                uint32_t  uc = Data_Module::letterlargeR - c;
                uc = uc * uc;
                ur = sqrt(ur + uc);
                if (ur <= Data_Module::letterlargeR && ur > Data_Module::letterSmallR) {
                    Data_Module::myCells[r * Data_Module::letterWidth + c] = new MyCell;
                }
            }
            else if (abs(c - Data_Module::letterlargeR) > Data_Module::letterSmallR) {
                    Data_Module::myCells[r * Data_Module::letterWidth + c] = new MyCell;
            }
        }
    }
// Вывод буквы в файл
    QFile outFile("o.out");
    outFile.open(QFile::WriteOnly | QFile::Text);
    QTextStream outStream(&outFile);
    for (int r = 0; r < Data_Module::letterHeight; r++) {
        for (int c = 0; c < Data_Module::letterWidth; c++) {
            if (Data_Module::myCells[r * Data_Module::letterWidth + c]) {
                outStream << 'X';
            }
            else {
                outStream << ' ';
            }
        }
        outStream << '\n';
    }
    outFile.close();
    // Инициализация ячеек
    for (int r = 0; r < Data_Module::letterHeight; r++) {
        for (int c = 0; c < Data_Module::letterWidth; c++) {
            auto * cell0 = Data_Module::myCells[r * Data_Module::letterWidth + c];
            if (cell0) { // Ячейка занята
                cell0->mR = r;
                cell0->mC = c;
                cell0->mTemperature = Data_Module::startBorderT;
                cell0->mB0 = -1;
                cell0->mB1 = -1;
                cell0->mB2 = -1;
                cell0->mB3 = -1;
                Data_Module::myActiveCells << cell0; // Массив ячеек для расчёта
            }
        }
    }
    // Заполнение вектора границ
    int ib = -1;
    for (int r = 0; r < Data_Module::letterHeight; r++) {
        for (int c = 0; c < Data_Module::letterWidth; c++) {
            auto * cell0 = Data_Module::myCells[r * Data_Module::letterWidth + c];
            if (cell0) { // Ячейка занята
                // Правая граница
                if (c < Data_Module::letterWidth -1) { // Это не самая правая ячейка
                    auto * cell1 = Data_Module::myCells[r * Data_Module::letterWidth + c + 1];
                    // if (r == 42 && c == 14) qDebug() << "c < Data_Module::letterWidth -1" << r << c << c + 1 << cell1;
                    if (cell1) { // Справа есть ячейка
                        T_My_Border border;
                        border.r0 = r;
                        border.r1 = r;
                        border.c0 = c;
                        border.c1 = c + 1;
                        Data_Module::myBorder << border;
                        ib++;
                        // T_My_Border * pBorder = &Data_Module::myBorder[Data_Module::myBorder.size() - 1];
                        // cell0->B0 = pBorder;
                        // cell1->B1 = pBorder;
                        cell0->mB0 = ib;
                        cell1->mB1 = ib;
                        // qDebug() << "Cl_Data_Module::myBorder border R" << Cl_Data_Module::myBorder.size() - 1
                        //          << pBorder << border.r0 << border.c0 << border.r1 << border.c1
                        //          << Cl_Data_Module::myBorder[ib].r0
                        //          << Cl_Data_Module::myBorder[ib].c0
                        //          << Cl_Data_Module::myBorder[ib].r1
                        //          << Cl_Data_Module::myBorder[ib].c1;
                    }
                }
                // Левая граница
                if (c == 0) { // Это самая левая ячейка
                    T_My_Border border;
                    border.r0 = r;
                    border.c0 = -1;
                    border.r1 = r;
                    border.c1 = 0;
                    Data_Module::myBorder << border;
                    ib++;
                    // T_My_Border * pBorder = &Data_Module::myBorder[Data_Module::myBorder.size() - 1];
                    // cell0->B1 = pBorder;
                    cell0->mB1 = ib;
                    // qDebug() << "Data_Module::myBorder border L" << Data_Module::myBorder.size() - 1
                    //          << pBorder << border.r0 << border.c0 << border.r1 << border.c1;
                }
                // Нижняя граница
                if (r < Data_Module::letterHeight - 1) { // Кроме нижнего ряда
                    auto * cell1 = Data_Module::myCells[(r + 1) * Data_Module::letterWidth + c];
                    // if (c == 42 && r == 14)
                    if (cell1) { // Снизу есть ячейка
                        T_My_Border border;
                        border.r0 = r;
                        border.c0 = c;
                        border.r1 = r + 1;
                        border.c1 = c;
                        Data_Module::myBorder << border;
                        ib++;
                        // T_My_Border * pBorder = &Data_Module::myBorder[Data_Module::myBorder.size() - 1];
                        // cell0->B2 = pBorder;
                        // cell1->B3 = pBorder;
                        cell0->mB2 = ib;
                        cell1->mB3 = ib;
                        // qDebug() << "Data_Module::myBorder border B" << Data_Module::myBorder.size() - 1
                        //          /*<< pBorder*/ << border.r0 << border.c0 << border.r1 << border.c1;
                    }
                }
            }
        }
    }
// Вывод характерных ячеек и их границ
    // Data_Module::debugCell(0, 0);
    // Data_Module::debugCell(1, 0);
    // Data_Module::debugCell(15, 42); // Строка Столбец


    // for (int i = 0; i < Data_Module::myCells.size(); i++) {
    //     cl_My_Cell * cell = Data_Module::myCells[i];
    //     if (cell) qDebug () << "main cell" << i << cell << cell->r << cell->c << cell->temperature
    //              << cell->B0 << cell->B1 << cell->B2 << cell->B3;
    // }


    QFont font = QApplication::font();
    font.setPointSize(14);
    a.setFont(font);
    MainWindow w;
    w.show();
    return a.exec();
    // Удаление ячеек
    for (int r = 0; r < Data_Module::letterHeight; r++) {
        for (int c = 0; c < Data_Module::letterWidth; c++) {
            if (Data_Module::myCells[r * Data_Module::letterWidth + c]) {
                delete Data_Module::myCells[r * Data_Module::letterWidth + c];
            }
        }
    }
}
