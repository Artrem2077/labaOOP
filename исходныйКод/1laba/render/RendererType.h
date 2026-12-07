#ifndef RENDERTYPE_H
#define RENDERTYPE_H

#include "GameBoard.h"
#include "Unit.h"
#include "RobotFactory.h"
#include "DifficultySettings.h"
#include <vector>
#include <memory>

class RendererType {
public:
    virtual ~RendererType() = default;
    virtual void render(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player,const DifficultySettings& difficulty) = 0;

    virtual void SwapMode() = 0;
    virtual void showMessage(const std::string& message) = 0;
};

#endif