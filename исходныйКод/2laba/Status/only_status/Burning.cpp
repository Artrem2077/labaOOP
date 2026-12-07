#include "Burning.h"
#include "Unit.h"

void Burning::stack(Status& other){
    tims_turn_+=other.getDuration();
    gamage_ +=other.getValue();

}

void Burning::turnStart(Unit& target){
    target.takeDamage(gamage_);
}

std::string Burning::getInfoString(const std::string& icon){
    return icon + " " + std::to_string(tims_turn_);
}