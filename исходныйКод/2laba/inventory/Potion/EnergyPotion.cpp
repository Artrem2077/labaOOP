#include "EnergyPotion.h"
#include "Unit.h"

void EnergyPotion::use(Unit& user) {
    user.getBody().energized(energy_);
}