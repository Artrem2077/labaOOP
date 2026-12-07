#ifndef COMBATSYSTEM_H
#define COMBATSYSTEM_H

#include "Unit.h"
#include "RobotFactory.h"

class CombatSystem {
public:
    bool process(Unit& robot, Unit* other_robot,
    RobotFactory* factorie);
    
private:
    bool processRobot(Unit& robot, Unit* other_robot);
    bool processFactory(Unit& robot,RobotFactory* factorie);

};

#endif