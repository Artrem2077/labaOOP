#include "MovmentSystem.h"

MovmentSystem::MovmentSystem(GameBoard& board, EntitiesController& entities,CombatSystem& combat):
    game_board_(board), entities_(entities), combat_(combat){}

bool MovmentSystem::tryMov(Unit& robot, Position direction){
    Position new_position = robot.getPosition() + direction;

    if (!robot.getStatuses().canMove()){
        return false;
    }
    if(!game_board_.isInside(new_position)){
        return false;
    }

    if(!game_board_.isPassable(new_position)){
        return false;
    }

    Unit* other = entities_.findRobot(new_position);
    RobotFactory* factory = entities_.findRobotFactory(new_position);

    if (other != nullptr || factory != nullptr) {
        return combat_.process(robot, other, factory);
    }

    return move(robot, new_position);
}

bool MovmentSystem::CanMovRobot(Unit& robot) {
    Position pos = robot.getPosition();
    int MovPoint = robot.getBody().getMovementPoints().getValue();

    Position dir[] =  {{0,-1},{0,1},{-1,0},{1,0}};
    for(int i = 0; i < 4; i++){
        Position target = pos + dir[i];
        if(!game_board_.isInside(target)) continue;
        if(!game_board_.isPassable(target)) continue;
        if (entities_.findRobot(target) != nullptr || entities_.findRobotFactory(target) != nullptr) {
            if (MovPoint >= robot.getBody().getCostInteract()) return true;
            continue;
        }
        if(MovPoint >= game_board_.getCell(target).getMovmentCost()) return true;
    }
    return false;
}

bool MovmentSystem::move(Unit& robot, Position new_position){
    
    int price = game_board_.getCell(new_position).getMovmentCost();

    if(!robot.getBody().getMovementPoints().hasEnough(price)){
        return false;
    }
    robot.getBody().getMovementPoints().spend(price);
    robot.setPosition(new_position);

    entities_.applyCellStatuses(robot,new_position);

    return true;
}