#ifndef UNITTDATA_H
#define UNITTDATA_H

#include "Team.h"
#include "Position.h"
#include "StatusData.h"
#include "AbilityData.h"
#include "ItemSlotData.h"
#include <vector>

struct UnitData{
    Team team;
    Position pos;

    int Hp, maxHp;
    int Eng, maxEng;
    int Sped, maxSped;
    int Atack, Visiom;
    int Exp, Rank;

    std::vector<StatusData> status;
    std::vector<AbilityData> ability;
    std::vector<ItemSlotData> items;
};

#endif