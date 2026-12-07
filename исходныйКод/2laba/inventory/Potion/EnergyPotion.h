#ifndef ENERGYPOTION_H
#define ENERGYPOTION_H

#include "Item.h"
#include "ItemConfig.h"

class EnergyPotion : public Item {
    int energy_ = ItemConfig::EnergyPotionEnergy;
public:
    ItemType getType() const { return ItemType::EnergyPotion; }
    std::string getName() const { return "Зелье энергии"; }
    void use(Unit& user);
};

#endif