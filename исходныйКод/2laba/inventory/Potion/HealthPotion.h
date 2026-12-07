#ifndef HEALTHPOTION_H
#define HEALTHPOTION_H

#include "Item.h"
#include "ItemConfig.h"

class HealthPotion : public Item{
    int heal_ = ItemConfig::HealthPotionHeal;
public:
    ItemType getType() const { return ItemType::HealthPotion; }
    std::string getName() const { return "Зелье лечения"; }
    void use(Unit& user);
};

#endif