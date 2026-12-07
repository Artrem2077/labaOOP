#ifndef DIFFICULTYSETTINGS_H
#define DIFFICULTYSETTINGS_H

#include "DifficultyType.h"
#include "DifficultyModifier.h"
#include <vector>

class DifficultySettings{
    DifficultyType difficulty_;
    std::vector<DifficultyModifier> modifiers_;
    int enemy_rank_bonus_;
public:
    DifficultySettings(): DifficultySettings(DifficultyType::Normal){}
    DifficultySettings(DifficultyType difficulty);

    void setModifiers(std::vector<DifficultyModifier>& mods) {modifiers_ = mods;}
    DifficultyType getDifficulty() {return difficulty_;}
    std::vector<DifficultyModifier> getDifficultyModifier() const {return modifiers_;}
    int getEnemyRankBonus() {return enemy_rank_bonus_;}
    bool hasModifier(DifficultyModifier mod);

private:
    void createRandomModifiers(int count);
};

#endif