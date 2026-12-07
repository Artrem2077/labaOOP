#ifndef TELEPORT_H
#define TELEPORT_H

#include "Ability.h"
#include "Unit.h"
#include "AbilityConfig.h"

class Teleport : public Ability{
    int level_ = 1;
    int radius_ = AbilityConfig::TeleportRadius;
    int energy_cost_ = AbilityConfig::TeleportEnergyCost;

public:
    AbilityType getTypeAbility() const { return AbilityType::Teleport;}

    int getEnergyCost() const { return energy_cost_;}
    bool needsTarget() const { return true;}
    int getLevel() const { return level_;}

    bool canUse(const Unit& user, const Position& target, 
    const AbilityWorldView& view);

    void use(Unit& user, const Position& target,
    AbilityWorldView& view);

    void upgrade();
};

#endif