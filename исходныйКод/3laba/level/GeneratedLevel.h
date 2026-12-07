#ifndef GENERATEDLEVEL_H
#define GENERATEDLEVEL_H

#include "LevelProvider.h"
#include "LevelBuilder.h"

template<int LevelCount = -1>
class GeneratedLevel: public LevelProvider{
    LevelBuilder builder_;
public:
    int getLevelCount() {return LevelCount;}
    Level getLevel(int idx,int rankBonus = 0) {return builder_.buildByIndex(idx,rankBonus);}
};

#endif