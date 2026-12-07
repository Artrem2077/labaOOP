#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "GameBoard.h"
#include "EntitiesController.h"
#include "MovmentSystem.h"
#include "BoardAbilityView.h"
#include "VisionSystem.h"
#include "RendererType.h"
#include "DifficultySettings.h"

class AIController{
    GameBoard& game_board_;
    EntitiesController& entities_;
    MovmentSystem& movment_;
    VisionSystem& vision_;
    RendererType& renderer_;
    DifficultySettings& difficulty_;
public:
    AIController(GameBoard& board, EntitiesController& entities, MovmentSystem& movment,
        VisionSystem& vision,RendererType& render,DifficultySettings& difficulty);

    void OtherRobotTurn();
private:
    bool MoveRandomRobot(Unit& robot);
    void tryEnemyAbility(Unit& enemy);
    Position findTeleportTarget(Unit& enemy);

    bool UseHeal(Unit& enemy, int abilityInd, BoardAbilityView& view);
    bool UseTeleport(Unit& enemy, int abilityInd, BoardAbilityView& view);
};

#endif