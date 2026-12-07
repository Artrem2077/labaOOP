#ifndef LEVELDATA_H
#define LEVELDATA_H

#include "UnitData.h"
#include "CellData.h"
#include "FactoryData.h"

struct LevelData {
    int width;
    int height;
    std::vector<std::vector<CellData>> cells;

    UnitData player;
    std::vector<UnitData> enemies;
    std::vector<FactoryData> factories;
};

#endif