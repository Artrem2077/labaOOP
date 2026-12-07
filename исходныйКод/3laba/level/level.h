#ifndef LEVEL_H
#define LEVEL_H

#include <vector>
#include <memory>
#include "GameBoard.h"
#include "Unit.h"
#include "RobotFactory.h"

class Level{
    GameBoard board_;
    Unit* player_ = nullptr;
    std::vector<std::unique_ptr<Unit>> units_;
    std::vector<std::unique_ptr<RobotFactory>> factories_;
public:
    Level(GameBoard board): board_(board){}

    GameBoard& getGameBoard() {return board_;}
    Unit* getPlayer() {return player_;}
    std::vector<std::unique_ptr<Unit>>& getUnits() {return units_;}
    std::vector<std::unique_ptr<RobotFactory>>& getFactories() {return factories_;}

    void replacePlayer(std::unique_ptr<Unit> player);
    void setPlayer(std::unique_ptr<Unit> player);
    void addUnit(std::unique_ptr<Unit> unit) {units_.push_back(std::move(unit));}
    void addFactory(std::unique_ptr<RobotFactory> factory) {factories_.push_back(std::move(factory));}
    bool checkCellBaseParametr(Position target);
};

#endif