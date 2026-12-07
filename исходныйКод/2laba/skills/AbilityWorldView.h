#ifndef ABILITYWORLDVIEW_H
#define ABILITYWORLDVIEW_H

#include "Position.h"
#include <vector>
#include "RobotFactory.h"
#include "StatusType.h"

class Unit;

class AbilityWorldView{
public:
    virtual ~AbilityWorldView() = default;

    virtual bool isInside(Position pos) const = 0;
    virtual bool isPassable(Position pos) const = 0;
    virtual bool isMainCharacter(const Unit& unit) const = 0;

    virtual Unit* getRobotAt(Position pos) const = 0;
    virtual std::vector<StatusType> getCellStatuses(Position pos) const = 0;

    virtual RobotFactory* getFactoryAt(Position pos) const = 0;

    virtual std::vector<Unit*> getRobotsInSquare(Position center, int radius) const = 0;
    virtual std::vector<RobotFactory*> getFactoriesInSquare(Position center, int radius) const = 0; 
    virtual void removeCellStatus(Position pos, const std::vector<StatusType>& applied) = 0;
};



#endif