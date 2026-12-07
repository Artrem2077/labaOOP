#ifndef ROBOTFACTORY_H
#define ROBOTFACTORY_H

#include "Position.h"
#include "Health.h"
#include "FactoryConfig.h"  

class RobotFactory {
    
    Position top_left_;
    Health health_;
    int spawn_period_;
    int count_period_;
public:
    RobotFactory(Position top_left, int Hp = 200, int period = 5);
    Position getTopLeft() const {return top_left_;}
    Health& getHealth() {return health_;}
    const Health& getHealth() const {return health_;}
    

    int getHeigh() {return FactoryConfig::FactoryHeight;}
    int getWeight() {return FactoryConfig::FactoryWeight;}
    int getDrop() {return FactoryConfig::gainedXP;}
    bool bussi(Position pos) const;
    bool isDead() const {return health_.getValue() == 0;}
    bool tickAndCheck();

    int  getSpawnPeriod() {return spawn_period_;}
    int  getCountPeriod() {return count_period_;}
    void setCountPeriod(int tick) {count_period_ = tick;}
};

#endif