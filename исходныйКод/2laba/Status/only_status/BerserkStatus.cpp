#include "BerserkStatus.h"

void BerserkStatus::stack(Status& other){
    tims_turn_+=other.getDuration();
    gamage_bonus_ =other.getValue();
    
}

std::string BerserkStatus::getInfoString(const std::string& icon){
    return icon + " " + std::to_string(tims_turn_);
}