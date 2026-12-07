#ifndef HEAL_H
#define HEAL_H

#include "Ability.h"
#include "Unit.h"
#include "AbilityConfig.h"

class Heal : public Ability{
    int level_= 1;
    int heal_value_ = AbilityConfig::HealBaseValue;
    int energy_cost_ = AbilityConfig::HealEnergyCost;

public:
    AbilityType getTypeAbility() const { return AbilityType::Heal;}

    int getEnergyCost() const { return energy_cost_;}
    bool needsTarget() const { return false;}
    int getLevel() const { return level_;}

    bool canUse(const Unit& user, const Position& target, 
        const AbilityWorldView& view);
    void use(Unit& user, const Position& target,
        AbilityWorldView& view);

    void upgrade();

};

#endif