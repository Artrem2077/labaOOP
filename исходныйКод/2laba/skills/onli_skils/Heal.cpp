#include "Heal.h"
#include "Shield.h"

bool Heal::canUse(const Unit& user, const Position&, const AbilityWorldView&){
    return user.getBody().getStats().getEnergy().getValue() >= energy_cost_;
}

void Heal::use(Unit& user, const Position&, AbilityWorldView&){
    user.getBody().spendEnergy(energy_cost_);
    int overflow = user.getBody().heal(heal_value_);
    if(overflow > 0){
        user.getStatuses().add(std::make_unique<Shield>(overflow));
    }
}

void Heal::upgrade() {
    level_++;
    heal_value_ += AbilityConfig::HealLevelUp;
}