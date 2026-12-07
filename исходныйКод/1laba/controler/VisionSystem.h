#ifndef VISIONSYSTEM_H
#define VISIONSYSTEM_H

#include "GameBoard.h"
#include "Unit.h"

class VisionSystem {
public:
    void updateVisibil(GameBoard& board, const Unit& player);
    bool isVisibleToPlayer(const GameBoard& board, const Unit& player, Position pos);
};

#endif