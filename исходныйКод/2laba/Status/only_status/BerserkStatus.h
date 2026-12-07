#ifndef BERSERKSTATUS_H
#define BERSERKSTATUS_H

#include "BaseStatus.h"

class BerserkStatus : public BaseStatus{
    int tims_turn_;
    int gamage_bonus_;
public:
    BerserkStatus(int times,int gamage):tims_turn_(times),gamage_bonus_(gamage){}

    StatusType getType() const {return StatusType::AttackUp;}

    int getDuration() const { return tims_turn_; }
    int getValue() const { return gamage_bonus_; }
    void stack(Status& other);
    
    void turnEnd(Unit& target) {tims_turn_--;}
    int getAttackModifier() const { return gamage_bonus_;}

    bool isExpired() const {return tims_turn_<=0;}
    std::string getInfoString(const std::string& icon);
    StatusData toData() const{ return { StatusType::AttackUp, tims_turn_, gamage_bonus_};}
};

#endif