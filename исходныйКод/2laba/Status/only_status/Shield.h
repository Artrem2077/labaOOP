#ifndef SHIEL_H
#define SHIELD_H

#include "BaseStatus.h"


class Shield : public BaseStatus{
    int shield_;
public:
    Shield(int shield) : shield_(shield) {}

    StatusType getType() const {return StatusType::Shield;}

    int getValue() const { return shield_; }
    void stack(Status& other);

    int absorbDamage(int damage);

    bool isExpired() const {return shield_<=0;}
    std::string getInfoString(const std::string& icon);
    StatusData toData() const{ return { StatusType::Shield, shield_, 0};}
};

#endif