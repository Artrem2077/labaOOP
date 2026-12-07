#ifndef INVENTORY_H
#define INVENTORY_H

#include "ItemSlot.h"

#include <vector>
#include <memory>

class Unit;

class Inventory{
    std::vector<ItemSlot> slots_;
public:
    void add(std::unique_ptr<Item> new_item);
    void addRandomItem();

    void useItem(int ind, Unit& user);
    int getCount(int ind) const;

    Item* getItem(int ind) const;

    bool empty() const {return slots_.empty();}
    int size() const {return slots_.size();}
    void clearIntem(int ind);
private:
    bool chekIndex(int ind) const;
};


#endif