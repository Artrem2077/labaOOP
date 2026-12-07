#ifndef LEVELPROVIDER_H
#define LEVELPROVIDER_H

#include "level.h"

class LevelProvider{
public:
    virtual ~LevelProvider()= default;

    virtual int getLevelCount() = 0;
    virtual Level getLevel(int idx,int rankBonus = 0)=0;
};

#endif