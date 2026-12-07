#ifndef BOARDABILITYVIEW_H
#define BOARDABILITYVIEW_H

#include "AbilityWorldView.h"
#include "GameBoard.h"
#include "EntitiesController.h"


class BoardAbilityView : public AbilityWorldView{
    GameBoard& board_;
    EntitiesController& entities_;
public:
    BoardAbilityView(GameBoard& board, EntitiesController& entities):
    board_(board), entities_(entities) {}

    bool isInside(Position pos) const {return board_.isInside(pos);}
    bool isPassable(Position pos) const {return board_.isPassable(pos);}
    bool isMainCharacter(const Unit& unit) const;
    
    Unit* getRobotAt(Position pos) const {return entities_.findRobot(pos);}
    std::vector<Unit*> getRobotsInSquare(Position center, int radius) const;

    RobotFactory* getFactoryAt(Position pos) const{ 
    return entities_.findRobotFactory(pos);}
    std::vector<RobotFactory*> getFactoriesInSquare(Position center, int radius) const; 
    
    std::vector<StatusType> getCellStatuses(Position pos) const;
    void removeCellStatus(Position pos, const std::vector<StatusType>& applied);

};

#endif 