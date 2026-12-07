#ifndef BURNING_H
#define BURNING_H

#include "BaseStatus.h"

class Burning : public BaseStatus{
    int tims_turn_;
    int gamage_;
public:
    Burning(int times,int gamage):tims_turn_(times),gamage_(gamage){}

    StatusType getType() const {return StatusType::Burning;}

    int getDuration() const { return tims_turn_; }
    int getValue() const{ return gamage_; }
    void stack(Status& other);
    void turnStart(Unit& target);
    void turnEnd(Unit& target) {tims_turn_--;}

    bool isExpired() const {return tims_turn_<=0;}
    std::string getInfoString(const std::string& icon);
    StatusData toData() const{ return { StatusType::Burning, tims_turn_, gamage_};}
};

#endif