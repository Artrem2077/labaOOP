#ifndef CELLDATA_H
#define CELLDATA_H

#include "CellType.h"
#include "StatusType.h"
#include <vector>

struct CellData{
    CellType type; 
    int moveCost;
    bool visible;
    bool known;
    std::vector<StatusType> statuses;
};

#endif