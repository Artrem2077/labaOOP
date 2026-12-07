#include "Experience.h"

void Experience::rankUp(){
    current_experience_ -= getToNextRank();
    rank_++;
}

void Experience::setState(int exp, int rank) {
    current_experience_ = exp;
    rank_ = rank;
}