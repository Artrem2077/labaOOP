#ifndef GAME_HPP
#define GAME_HPP

#include "Game.h"
#include "Spawner.h"
#include <iostream>

template<typename LevelProvider, typename Renderer>
void Game<LevelProvider, Renderer>::run(){
    while (true) {
        GameMenu menu(*input_, *renderer_);
        MenuChoice choice = menu.show(); 

        if(choice ==  MenuChoice::Quit) return;

        bool gameStarted = false;

        if(choice == MenuChoice::NewGame){
            difficulty_ = DifficultySettings(menu.askDifficulty());
            startNewGame();
            gameStarted = true;
        }if(choice == MenuChoice::LoadGame){
            std::string path = menu.askSavePath();
            if (!loadGame(path)) {
                renderer_->showMessage("Ошибка загрузки!\n");
                return;
            }
            gameStarted = true;
        }
        if (gameStarted) loop();
    }
}
template<typename LevelProvider, typename Renderer>
void Game<LevelProvider, Renderer>::startNewGame() {
    level_index_ = 0;
    int rankBonus = difficulty_.getEnemyRankBonus();
    current_level_ = std::make_unique<Level>(provider_.getLevel(level_index_,rankBonus));
    controller_ = std::make_unique<GameController>(*current_level_, *renderer_, *input_, difficulty_);

    controller_->setSave([this](){this->saveGame();});

    controller_->getAbilityPlayer();
}

template<typename LevelProvider, typename Renderer>
void Game<LevelProvider, Renderer>::advanceLevel() {

    LevelData oldData = loader_.levelToData(*current_level_);
    UnitData playerData = oldData.player;

    playerData.Eng = playerData.maxEng;

    if (!difficulty_.hasModifier(DifficultyModifier::KeepStatusesBetweenLevels)) {
        playerData.status.clear();
    }

    level_index_++;    
    int rankBonus = difficulty_.getEnemyRankBonus();
    current_level_ = std::make_unique<Level>(provider_.getLevel(level_index_,rankBonus));

    Position playerPos = current_level_->getPlayer()->getPosition();

    Spawner spawner;
    std::unique_ptr<Unit> savedPlayer = spawner.spawnFromData(playerData);
    savedPlayer->setPosition(playerPos);
    current_level_->replacePlayer(std::move(savedPlayer));

    controller_ = std::make_unique<GameController>(*current_level_,*renderer_, *input_, difficulty_);

    controller_->setSave([this](){this->saveGame();});
}

template<typename LevelProvider, typename Renderer>
void Game<LevelProvider, Renderer>::loop() {
    while (true) {
        LevelResult result = controller_->processTurn();

        if (controller_->isLoad()) {
            if (!loadGame(save_path_)) {
                renderer_->showMessage("Ошибка загрузки! Файл не найден.\n");
            }
            continue;
        }

        if (result == LevelResult::PlayerLost) {
            renderer_->showMessage("=== ПОРАЖЕНИЕ ===\n");
            return;
        }

        if (result == LevelResult::PlayerWon) {
            if (isLastLevel()) {
                renderer_->showMessage("=== ПОБЕДА ===\n");
                return;
            }
            advanceLevel();
            continue;
        }

        if (controller_->Quit()) {
            return;
        }
    }
}

template<typename LevelProvider, typename Renderer>
void Game<LevelProvider, Renderer>::saveGame() {

    SaveData data;
    data.levelIndex = level_index_;
    data.difficulty = difficulty_.getDifficulty();
    data.modifiers = difficulty_.getDifficultyModifier();
    data.level = loader_.levelToData(*current_level_);

    SaveSystem sav;
    if (sav.save(data,  save_path_)) {
        renderer_->showMessage("Сохранено в " + save_path_+ "\n");
    } else {
        renderer_->showMessage("Ошибка сохранения\n");
    }
    renderer_->showMessage("Нажмите Enter, чтобы продолжить...");
    input_->getString(); 
}

template<typename LevelProvider, typename Renderer>
bool Game<LevelProvider, Renderer>::loadGame(const std::string& path) {
    SaveSystem sav;
    std::optional<SaveData> data = sav.load(path);
    if (!data) return false;

    level_index_ = data->levelIndex;
    difficulty_ = DifficultySettings(data->difficulty);
    difficulty_.setModifiers(data->modifiers);

    current_level_ = std::make_unique<Level>(loader_.dataToLevel(data->level));

    controller_ = std::make_unique<GameController>(*current_level_, *renderer_, *input_, difficulty_);

    controller_->setSave([this](){this->saveGame();});

    return true;
}

#endif