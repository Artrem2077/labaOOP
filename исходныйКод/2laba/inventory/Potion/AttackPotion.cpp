#include "AttackPotion.h"
#include "Unit.h"
#include "StatusFactory.h"

void AttackPotion::use(Unit& user) {
    user.getStatuses().applyStatus(StatusType::AttackUp); 
}