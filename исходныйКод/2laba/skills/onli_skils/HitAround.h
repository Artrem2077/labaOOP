#ifndef HITAROUND_H
#define HITAROUND_H

#include "Ability.h"
#include "Unit.h"
#include "AbilityConfig.h"

class HitAround: public Ability{
    int level_ = 1;
    int radius_ = AbilityConfig::HitAroundRadius;
    int energy_cost_ = AbilityConfig::HitAroundEnergyCost;
public:

    AbilityType getTypeAbility() const { return AbilityType::HitAround;}

    int getEnergyCost() const { return energy_cost_;}
    bool needsTarget() const { return false;}
    int getLevel() const { return level_;}

    bool canUse(const Unit& user, const Position& target, 
        const AbilityWorldView& view);
    void use(Unit& user, const Position& target,
        AbilityWorldView& view);

    void upgrade();
private:
    void damageUnits(Unit& user, int damage, AbilityWorldView& view);
    void damageFactories(Unit& user, int damage, AbilityWorldView& view);
};

#endif