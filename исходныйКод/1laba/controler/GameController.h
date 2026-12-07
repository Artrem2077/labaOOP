#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "GameBoard.h"
#include "MovmentSystem.h"
#include "AIController.h"
#include "VisionSystem.h"
#include "CommandSystem.h"
#include "LevelResult.h"
#include "RendererType.h"
#include "InputHandler.h"
#include "EntitiesController.h"
#include "DifficultySettings.h"
#include "AbilityUI.h"
#include <functional>

class GameController{
    Level& level_;
    EntitiesController entities_;

    RendererType& renderer_;
    InputHandler& input_;
    DifficultySettings& difficulty_;
    
    CombatSystem combat_;
    MovmentSystem movment_;
    VisionSystem vision_;
    AIController ai_controller_;
    CommandSystem comand_sys_;

    AbilityUI ability_control_;
    std::function<void()> save_;
    
    bool quit_ = false;
    bool abilityUsedThisTurn_ = false;
    bool load_flag_ = false;
public:

    GameController(Level& level,RendererType& renderer,
        InputHandler& input,DifficultySettings& difficulty);    

    void getAbilityPlayer();
    LevelResult processTurn();
    bool Quit() {return quit_;}
    bool isLoad() { return load_flag_; } 

    void setSave(std::function<void()> funct) {save_= funct;}
private:

    void endTurn();
    void PlayerTurn();    
    bool tryUseAbility(AbilityType type, Position target);
    void handlePlayerRankUps();
    bool canPlayerDoSomething();
    
    bool PlayerDead();
    bool LevelComplete();
};

#endif
