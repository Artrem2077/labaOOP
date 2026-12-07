#ifndef MOVMENTSYSTEM_H
#define MOVMENTSYSTEM_H

#include "Unit.h"
#include "GameBoard.h"
#include "Position.h"
#include "EntitiesController.h"
#include "CombatSystem.h"

class MovmentSystem{
    GameBoard& game_board_;
    EntitiesController& entities_;
    CombatSystem& combat_;
public:
    MovmentSystem(GameBoard& board, EntitiesController& entities, CombatSystem& combat);

    bool tryMov(Unit& robot, Position direction);
    bool CanMovRobot(Unit& robot);
    bool move(Unit& robot, Position new_position);
};

#endif