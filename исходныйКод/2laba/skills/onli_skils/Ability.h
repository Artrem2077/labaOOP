#ifndef ABILITY_H
#define ABILITY_H

#include "AbilityType.h"
#include "AbilityWorldView.h"

class Unit;

class Ability{
public:
    virtual AbilityType getTypeAbility() const = 0; 
    virtual int  getEnergyCost() const = 0;
    virtual bool needsTarget() const = 0;
    virtual int  getLevel() const = 0;


    virtual bool canUse(const Unit& user, const Position& target,
    const AbilityWorldView& view) = 0;
    virtual void use(Unit& user, const Position& target,
    AbilityWorldView& view) = 0;
    virtual void upgrade() = 0;

    virtual ~Ability() = default;
};

#endif