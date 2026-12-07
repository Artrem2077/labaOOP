#include "Inventory.h"
#include "ItemFactory.h"
#include "Unit.h"

void Inventory::add(std::unique_ptr<Item> new_item){
    for(int i = 0; i<slots_.size();i++){
        if(new_item->getType() == slots_[i].getType()){
            slots_[i].addCount(1);
            return;
        }
    }
    slots_.push_back(std::move(new_item));
}

void Inventory::useItem(int ind, Unit& user){
    if(!chekIndex(ind)){
        return;
    }

    slots_[ind].getItem()->use(user);
    slots_[ind].subCount();
    clearIntem(ind);
}

int Inventory::getCount(int ind) const{
    if(chekIndex(ind)){
        return slots_[ind].getCount();
    }
    return 0;
}

Item* Inventory::getItem(int ind) const{
    if(chekIndex(ind)){
        return slots_[ind].getItem();
    }
    return nullptr;
}

bool Inventory::chekIndex(int ind) const{
    if(ind >=0 && ind < slots_.size()){
        return true;
    }
    return false;
}

void Inventory::clearIntem(int ind){
    if(slots_[ind].isEmpty()){
        slots_.erase(slots_.begin()+ind);
    }
}

void Inventory::addRandomItem() {
    ItemFactory factory;
    add(factory.createRandomItem());
}