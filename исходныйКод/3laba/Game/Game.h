#ifndef GAME_H
#define GAME_H

#include "Level.h"
#include "LevelProvider.h"
#include "GameController.h"
#include "LevelLoader.h"
#include "SaveSystem.h"
#include "SaveData.h"
#include "DifficultySettings.h"
#include "InputHandler.h"
#include "GameMenu.h"
#include <memory>
#include <string>

template<typename LevelProvider, typename Renderer>
class Game {
    LevelProvider& provider_;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<InputHandler> input_;
    std::string save_path_;

    std::unique_ptr<Level> current_level_;
    std::unique_ptr<GameController> controller_;
    LevelLoader loader_;
    DifficultySettings difficulty_;
    int level_index_ = 0;

public:
    Game(LevelProvider& provider,std::unique_ptr<Renderer> renderer,std::unique_ptr<InputHandler> input, std::string savePath)
    : provider_(provider), renderer_(std::move(renderer)), input_(std::move(input)), save_path_(savePath) {}

    void run();
private:
    void startNewGame();
    void advanceLevel();
    void loop();

    void saveGame();
    bool loadGame(const std::string& path);

    bool isInfinite() { return provider_.getLevelCount() < 0; }
    bool isLastLevel() {return !isInfinite() && level_index_ + 1 >= provider_.getLevelCount();}
};

#include "Game.hpp"

#endif