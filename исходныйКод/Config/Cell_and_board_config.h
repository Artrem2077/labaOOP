#ifndef CELLANSBOARDCONFIG_H
#define CELLANSBOARDCONFIG_H

namespace Cell_and_board_config{
    // Стоимость движения по клетке по умолчанию
    constexpr int DefaultMovementCost = 5;

    // допустимые значения поля
    constexpr int MinSize = 5;
    constexpr int MaxSize = 20;

    // стоиомсть движения при генерации
    constexpr int BaseMovCost = 4;
    constexpr int DispersionMovCost = 2;

    // генерация стен
    constexpr int LineCount = 2; 
    constexpr int LineChance = 5;
    constexpr int LineStartChance = 20;

    // генерация статусов на клеткаъ
    constexpr int StatusChanceRoll = 100;
    constexpr int StatusTwoThreshold = 20;
    constexpr int StatusOneThreshold = 40;

    constexpr int BaseStatusDensity  = 0;
    constexpr int StatusDensityStep  = 10;
    constexpr int MaxStatusDensity   = 50;
}


#endif