#ifndef LEVELLOADER_H
#define LEVELLOADER_H

#include "Level.h"
#include "LevelData.h"
#include "Spawner.h"

class LevelLoader{
    Spawner spawn;
public:
    LevelData levelToData(Level& level);
    Level dataToLevel(LevelData& data);
private:
    CellData exportCell(Cell& cell);
    UnitData exportUnit(Unit& unit);
    FactoryData exportFactory(RobotFactory& factory);
};

#endif