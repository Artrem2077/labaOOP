#include "Shield.h"

void Shield::stack(Status& other){
    shield_+=other.getValue();
    
}

int Shield::absorbDamage(int damage){
    if(damage>shield_){
        int tru_demag = damage - shield_;
        shield_ = 0;
        return tru_demag;
    }
    shield_ -= damage;
    return 0;
}

std::string Shield::getInfoString(const std::string& icon){
    return icon + " " + std::to_string(shield_);
}