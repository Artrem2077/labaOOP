#ifndef ITEMSLOT_H
#define ITEMSLOT_H

#include "Item.h"

#include <memory>

class ItemSlot{
    std::unique_ptr<Item> item_;
    int count_;
public:
    ItemSlot(std::unique_ptr<Item> new_item):
    item_(std::move(new_item)), count_(1){}

    int getCount() const {return count_;}
    Item* getItem() const {return item_.get();}

    void addCount(int amount = 1) {count_ += amount;}
    void subCount() { if (count_ > 0) count_--;}
    
    bool isEmpty() const{ return count_<=0;}
    ItemType getType() const{return item_->getType();}
};

#endif
