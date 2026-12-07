#ifndef ITEM_H
#define ITEM_H

#include "ItemType.h"
#include <string>

class Unit;

class Item {
public:
    virtual ~Item() = default;

    virtual ItemType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual void use(Unit& user) = 0;
};

#endif