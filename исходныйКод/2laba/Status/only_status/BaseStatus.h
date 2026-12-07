#ifndef BASESTATUS_H
#define BASESTATUS_H

#include "Status.h"

class BaseStatus : public Status {
public:
    int getDuration() const { return 0; }
    int getValue() const { return 0; }

    void stack(const Status&) {}

    void turnStart(Unit&) {}
    void turnEnd(Unit&) {}
    void abilityUseAttempt() {}

    bool canMove() const { return true; }
    bool canUseAbility() const { return true; }
    int absorbDamage(int damage) { return damage; }
    int getAttackModifier() const { return 0; }
};

#endif