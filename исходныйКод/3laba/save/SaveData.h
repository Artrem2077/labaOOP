#ifndef SAVEDATA_H
#define SAVEDATA_H

#include "LevelData.h"
#include "DifficultyType.h"
#include "DifficultyModifier.h"
#include <vector>

struct SaveData {
    int levelIndex;
    DifficultyType difficulty;
    std::vector<DifficultyModifier> modifiers;
    LevelData level;
};

#endif
