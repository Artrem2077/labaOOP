#ifndef SLOW_H
#define SLOW_H

#include "BaseStatus.h"


class Slow: public BaseStatus{
    int tims_turn_;
public:
    Slow(int times = 1) : tims_turn_(times) {}

    StatusType getType() const {return StatusType::Slow;}

    int getDuration() const { return tims_turn_; }
    void stack(Status& other);
    void turnEnd(Unit& target) {tims_turn_--;}

    bool canMove() const {return false;}

    bool isExpired() const {return tims_turn_ <= 0;}
    std::string getInfoString(const std::string& icon);
    StatusData toData() const{ return { StatusType::Slow, tims_turn_, 0};}
};

#endif