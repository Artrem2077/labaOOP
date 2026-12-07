#include "HealthPotion.h"
#include "Unit.h"

void HealthPotion::use(Unit& user) {
    user.getBody().heal(heal_);
}