#include "MovementPoints.h"

bool MovementPoints::spend(int amount){
    if (!hasEnough(amount)){
        return false;
    }
    value_ -= amount;
    return true;
}