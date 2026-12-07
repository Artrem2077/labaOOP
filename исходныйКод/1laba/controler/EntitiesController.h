#ifndef ENTITIESCONTROLLER_H
#define ENTITIESCONTROLLER_H

#include "Unit.h"
#include "RobotFactory.h"
#include "GameBoard.h"
#include "AbilityFactory.h"

#include "Spawner.h"
#include "level.h"
#include <vector>
#include <memory>

class EntitiesController{
    Level& level_;
    Spawner spawn_;
public:
    EntitiesController(Level& level): level_(level){}

    void spawnRobot(Team team, Position pos, int rank);
    
    void applyCellStatuses(Unit& unit, Position pos);
    void workingFactories();
    std::vector<Position> findFreePosotionAtFactory(Position top_left, int heigh, int weigh);

    void removeDeadRobots();
    void removeDeadFactories();

    Unit* findRobot(Position pos);    
    RobotFactory* findRobotFactory(Position pos);

    std::vector<std::unique_ptr<RobotFactory>>& getFactories(){ return level_.getFactories();}
    std::vector<std::unique_ptr<Unit>>& getRobots() { return level_.getUnits();}
    Unit* getPlayer() {return level_.getPlayer();}

};

#endif 