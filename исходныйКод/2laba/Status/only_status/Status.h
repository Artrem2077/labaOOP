#ifndef STATUS_H
#define STATUS_H

#include "StatusType.h"
#include "StatusData.h"
#include <string>

class Unit;

class Status{
public:
    virtual ~Status() = default;

    virtual StatusType getType() const = 0;
    
    virtual int getDuration() const = 0;
    virtual int getValue() const = 0;

    virtual void stack(Status& other) = 0;
    virtual void turnStart(Unit& target) = 0;
    virtual void turnEnd(Unit& target) = 0;
    virtual void abilityUseAttempt() = 0;

    virtual bool canMove() const = 0;
    virtual bool canUseAbility() const = 0;
    virtual int absorbDamage(int damage) = 0;
    virtual int getAttackModifier() const = 0;
    virtual bool isExpired() const = 0;
    virtual std::string getInfoString(const std::string& icon) = 0;
    virtual StatusData toData() const = 0;
};

#endif