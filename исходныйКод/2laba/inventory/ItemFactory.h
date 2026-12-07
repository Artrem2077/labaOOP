#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H

#include "ItemType.h"
#include "Item.h"

#include <memory>

class ItemFactory {
public:
    std::unique_ptr<Item> create(ItemType type);
    std::unique_ptr<Item> createRandomItem();
};

#endif