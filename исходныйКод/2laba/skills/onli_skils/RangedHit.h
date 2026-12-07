#ifndef RANGEDHIT_H
#define RANGEDHIT_H

#include "Ability.h"
#include "Unit.h"
#include "AbilityConfig.h"

class RangedHit : public Ability{
    int level_ = 1;
    int radius_ = AbilityConfig::RangedHitRadius;
    int damage_bonus_ = AbilityConfig::RangedHitBaseDamageBonus;
    int energy_cost_ = AbilityConfig::RangedHitEnergyCost;
public:
    AbilityType getTypeAbility() const { return AbilityType::RangedHit;}

    int getEnergyCost() const { return energy_cost_;}
    bool needsTarget() const { return true;}
    int getLevel() const { return level_;}

    bool canUse(const Unit& user, const Position& target, 
        const AbilityWorldView& view);
    void use(Unit& user, const Position& target,
        AbilityWorldView& view);

    void upgrade();
private:
    void damageUnits(Unit& user, int damage,
    AbilityWorldView& view,const Position& target);
    
    void damageFactories(Unit& user, int damage,
    AbilityWorldView& view,const Position& target);
};

#endif