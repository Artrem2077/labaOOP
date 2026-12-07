#ifndef SPAWNER_H
#define SPAWNER_H

#include "Team.h"
#include "Position.h"
#include "Unit.h"
#include "RobotFactory.h"
#include "AbilityFactory.h"
#include "UnitData.h"
#include "FactoryData.h"
#include "ItemFactory.h"
#include "StatusFactory.h"
#include <memory>

class Spawner{
    AbilityFactory ability_factory_;
    ItemFactory item_factory_;
    StatusFactory status_factory_;
public:
    std::unique_ptr<Unit> spawnRobot(Team team, Position pos, int rank);
    std::unique_ptr<RobotFactory> spawnFactoryRobot(Position top_left);
    std::unique_ptr<Unit> spawnPlayer(Position pos, int rank);

    std::unique_ptr<Unit> spawnFromData(UnitData& data);
    std::unique_ptr<RobotFactory> spawnFactoryFromData(FactoryData& data);
};

#endif