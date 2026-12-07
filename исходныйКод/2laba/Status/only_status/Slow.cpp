#include "Slow.h"

void Slow::stack(Status& other){
    tims_turn_+=other.getDuration();
}

std::string Slow::getInfoString(const std::string& icon){
    return icon + " " + std::to_string(tims_turn_);
}