#ifndef ATTACKPOTION_H
#define ATTACKPOTION_H

#include "Item.h"

class AttackPotion : public Item {
public:
    ItemType getType() const { return ItemType::AttackPotion;}
    std::string getName() const { return "зелье ярости";}
    
    void use(Unit& user) override;
};

#endif