#include "RobotAbilities.h"

void RobotAbilities::add(std::unique_ptr<Ability> ability) {
    abilities_.push_back(std::move(ability));
}

Ability* RobotAbilities::get(int idx) {
    if (idx >= 0 && idx < (abilities_.size())) {
        return abilities_[idx].get();
    }
    return nullptr;
}

const Ability* RobotAbilities::get(int idx) const {
    if (idx >= 0 && idx < (abilities_.size())) {
        return abilities_[idx].get();
    }
    return nullptr;
}

bool RobotAbilities::use(int idx, Unit& user,
const Position& target, AbilityWorldView& view){

    Ability* a = get(idx);
    if (a == nullptr) return false;
    if (!a->canUse(user, target, view)) return false;
    a->use(user, target, view);
    return true;
}