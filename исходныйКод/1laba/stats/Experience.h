#ifndef EXPERIENCE_H
#define EXPERIENCE_H
#include "StatsConfig.h"

class Experience{
    int current_experience_;
    int rank_;
public:
    Experience(int current_experience = 0, int rank = 1):
    current_experience_(current_experience), rank_(rank){}
    
    void addXp(int added_xp){current_experience_+=added_xp;}

    int getToNextRank() const {return StatsConfig::XpGainModifier * rank_;}
    bool ReadyRankUp() const {return current_experience_ >= getToNextRank();}

    void rankUp();

    int getCurrentExperience() const {return current_experience_;}
    int getRank() const {return rank_;}
    void setState(int exp, int rank);
};

#endif