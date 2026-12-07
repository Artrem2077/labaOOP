#include "Unit.h"

Unit::Unit(Team team, Position position, std::unique_ptr<Robot> body)
    : position_(position), team_(team), body_(std::move(body)) {}

void Unit::interaction(Unit& other) {
    if (!body_->tryPayInteractionCost()) return;
    if (team_ == other.team_) {
        other.body_->heal(body_->getInteractionHeal());
    } else {
        other.takeDamage(getAttack());
    }
}

bool Unit::takeDamage(int amount){
    int remainder = statuses_.absorbDamage(amount);
    bool died = body_->takeDamage(remainder);
    return died;
}

int Unit::getAttack() const{
    return body_->getAttack() + statuses_.getAttackModif();
}