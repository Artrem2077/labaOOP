#include "HitAround.h"

bool HitAround::canUse(const Unit& user, const Position&, const AbilityWorldView&){
    return user.getBody().getStats().getEnergy().getValue() >= energy_cost_;
}

void HitAround::use(Unit& user, const Position&, AbilityWorldView& view) {
    user.getBody().spendEnergy(energy_cost_);
    int damage = user.getAttack();
    
    damageUnits(user, damage, view);
    damageFactories(user, damage, view);
}

void HitAround::upgrade() {
    level_++;
    radius_++;
}

void HitAround::damageUnits(Unit& user, int damage, AbilityWorldView& view){
    for (Unit* target : view.getRobotsInSquare(user.getPosition(), radius_)) {
        if (target == &user) continue;
        if (target->ChekTeam(user)) continue;

        bool died = target->takeDamage(damage);
        if(died){
            user.getBody().gainEXP(target->getBody().getDrop());
        }else{
            target->getStatuses().applyStatus(StatusType::Overload);
        }
    }
}

void HitAround::damageFactories(Unit& user, int damage, AbilityWorldView& view){

    for (RobotFactory* f : view.getFactoriesInSquare(user.getPosition(), radius_)) {
        if (f == nullptr || f->isDead()) continue;

        bool was_alive = !f->isDead();
        f->getHealth().damage(damage);
        
        if (was_alive && f->isDead()) {
            user.getBody().gainEXP(f->getDrop());
        }
    }
}