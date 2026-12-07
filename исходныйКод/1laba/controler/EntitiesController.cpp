#include "EntitiesController.h"
#include "Cell.h"
#include <algorithm>
#include <cstdlib>
#include "EntityUtils.h"
void EntitiesController::spawnRobot(Team team, Position pos, int rank){

    std::unique_ptr<Unit> robot = spawn_.spawnRobot(team,pos,rank);
    applyCellStatuses(*robot,pos);

    level_.addUnit(std::move(robot));
}


void EntitiesController::removeDeadRobots(){
    Unit* player = getPlayer();
    std::vector<std::unique_ptr<Unit>>& robots = getRobots();
    robots.erase(
    std::remove_if(robots.begin(),robots.end(),
    [player](const std::unique_ptr<Unit>& r){return r->isDead() && r.get() !=player;}),
    robots.end());
}

void EntitiesController::removeDeadFactories(){
    std::vector<std::unique_ptr<RobotFactory>>&  factories = getFactories();
    factories.erase(
    std::remove_if(factories.begin(),factories.end(),
    [](const std::unique_ptr<RobotFactory>& r){return r->isDead();}),
    factories.end());
}

Unit* EntitiesController::findRobot(Position pos){
    EntityUtils untils;
    return untils.findRobot(getRobots(),pos);
}

RobotFactory* EntitiesController::findRobotFactory(Position pos){
    EntityUtils untils;
    return untils.findFactory(getFactories(),pos);
}


void EntitiesController::workingFactories(){
    std::vector<std::unique_ptr<RobotFactory>>&  factories = getFactories();
    for(int i = 0; i < factories.size();i++){
        if(!factories[i]->tickAndCheck()) continue;
        std::vector<Position> candidates = findFreePosotionAtFactory(factories[i]->getTopLeft(),
        factories[i]->getHeigh(), factories[i]->getWeight());
        if (candidates.empty()) continue;
        Position spawn_pos = candidates[ rand() % candidates.size()];
        spawnRobot(Team::Enemy, spawn_pos, 1);
    }
}

void EntitiesController::applyCellStatuses(Unit& unit, Position pos){
    Cell& cell = level_.getGameBoard().getCell(pos);
    if(!cell.hasStatuses()){
        return;
    }
    std::vector<StatusType> statuses= cell.getStatuses();
    std::vector<StatusType> appliedStatuses;

    for(int i = 0; i< statuses.size();i++){
        if(statuses[i] == StatusType::ItemDrop){
            if(&unit == getPlayer()){
                unit.getInventory().addRandomItem();
                appliedStatuses.push_back(statuses[i]);
            }
        }else{
            unit.getStatuses().applyStatus(statuses[i]);
            appliedStatuses.push_back(statuses[i]);
        }
    }
    cell.removeRandomStatus(appliedStatuses);

}

std::vector<Position> EntitiesController::findFreePosotionAtFactory(Position top_left, int heigh, int weigh){
    std::vector<Position> candidates;
    
    for(int y = -1; y <= heigh;y++){
        for(int x = -1; x <= weigh;x++){
            Position target(top_left.getX()+x, top_left.getY() + y);
            if(!level_.checkCellBaseParametr(target)) continue;
            candidates.push_back(target);
        }
    }
    return candidates;
}