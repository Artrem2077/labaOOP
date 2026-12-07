#ifndef FACTORYDATA_H
#define FACTORYDATA_H

#include "Position.h"

struct FactoryData {
    Position topLeft;
    int hp, maxHp;
    int period, ticks;
};

#endif