#ifndef GAMEMENU_H
#define GAMEMENU_H

#include "MenuChoice.h"
#include "DifficultyType.h"
#include "InputHandler.h"
#include "RendererType.h"
#include <string>

class GameMenu{
    InputHandler& input_;
    RendererType& renderer_;
public:
    GameMenu(InputHandler& input, RendererType& renderer): input_(input), renderer_(renderer) {}

    MenuChoice show();
    DifficultyType askDifficulty();
    std::string askSavePath();
    std::string askLevelMode();
private:
    int askInt(int min, int max);
};

#endif