#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "BaseStatus.h"

class Overload : public BaseStatus{
    bool active_ = true;
public:
    StatusType getType() const {return StatusType::Overload;}

    void stack(Status& other){active_ = true;}
    void abilityUseAttempt(){active_ = false;}

    bool canUseAbility() const {return false;}

    bool isExpired() const {return !active_;}
    std::string getInfoString(const std::string& icon) {return icon;}
    StatusData toData() const{ return { StatusType::Overload, active_, 0};}
};




#endif