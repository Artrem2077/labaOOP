#include "RobotFactory.h"

RobotFactory::RobotFactory(Position top_left, int Hp, int period):
    top_left_(top_left), health_(Hp, Hp), spawn_period_(period), count_period_(0){}

bool RobotFactory::bussi(Position pos) const{
    int x = pos.getX() - top_left_.getX();
    int y = pos.getY() - top_left_.getY();

    return (x >= 0 && x < FactoryConfig::FactoryWeight)
    && (y >= 0 && y < FactoryConfig::FactoryHeight); 
}

bool RobotFactory::tickAndCheck(){
    count_period_++;
    if(count_period_>=spawn_period_){
        count_period_ = 0;
        return true;
    }
    return false;
}