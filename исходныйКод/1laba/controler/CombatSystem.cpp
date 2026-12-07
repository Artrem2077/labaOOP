#include "CombatSystem.h"

bool CombatSystem::process(Unit& robot, Unit* other_robot,
    RobotFactory* factorie){
    
    if(processRobot(robot, other_robot)) return true;
    if(processFactory(robot, factorie)) return true;
    return false;
}

bool CombatSystem::processRobot(Unit& robot, Unit* other_robot){
    if(other_robot != nullptr){
        int reward = other_robot->getBody().getDrop();
        bool was_alive = !other_robot->isDead();
        robot.interaction(*other_robot);
        if (was_alive && other_robot->isDead()){
            robot.getBody().gainEXP(reward);
        }
        return true;
    }
    return false;
}

bool CombatSystem::processFactory(Unit& robot,RobotFactory* factorie){
    if(factorie != nullptr){
        if(!robot.getBody().tryPayInteractionCost()) return false;
        if(robot.getTeam() == Team::Player){
            int reward = factorie->getDrop();
            int damage = robot.getAttack();
            bool was_alive = !factorie->isDead();
            factorie->getHealth().damage(damage);
            if(was_alive && factorie->isDead()){
                robot.getBody().gainEXP(reward);
            }
        }
        return true;
    }
    return false;
}