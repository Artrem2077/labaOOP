#include "RangedHit.h"

bool RangedHit::canUse(const Unit& user, const Position& target, const AbilityWorldView& view){

    if(user.getPosition().chebyshevDistanceTo(target) > radius_) return false;
    if(user.getBody().getStats().getEnergy().getValue() < energy_cost_){
        return false;
    }

    if (!view.isInside(target)){
        return false;
    }

    Unit* target_robot = view.getRobotAt(target);
    if (target_robot != nullptr) {
        if (target_robot == &user) return false;
        if (target_robot->getTeam() == user.getTeam()) return false;
        return true;
    }

    return view.getFactoryAt(target) != nullptr;
}

void RangedHit::use(Unit& user, const Position& target, AbilityWorldView& view){
    user.getBody().spendEnergy(energy_cost_);

    int damage = user.getAttack() + damage_bonus_;

    damageUnits(user,damage,view,target);
    damageFactories(user,damage,view,target);
}

void RangedHit::damageUnits(Unit& user, int damage,
AbilityWorldView& view, const Position& target){
    Unit* target_robot = view.getRobotAt(target);
    if (target_robot != nullptr) {
        bool died = target_robot->takeDamage(damage);
        
        if (died) {
            user.getBody().gainEXP(target_robot->getBody().getDrop());
        } else {
            target_robot->getStatuses().applyStatus(StatusType::Burning);
        }
    }
}

void RangedHit::damageFactories(Unit& user, int damage,
AbilityWorldView& view,const Position& target){
    RobotFactory* factory = view.getFactoryAt(target);
    if (factory != nullptr) {
        bool was_alive = !factory->isDead();
        factory->getHealth().damage(damage);
        if (was_alive && factory->isDead()) {
            user.getBody().gainEXP(factory->getDrop());
        }
    }
}

void RangedHit::upgrade() {
    level_++;
    damage_bonus_ += AbilityConfig::RangedHitDamageLevelUp;
}