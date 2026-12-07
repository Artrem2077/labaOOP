#ifndef CONSOLEBASERENDERER_H
#define CONSOLEBASERENDERER_H

#include "RendererType.h"
#include "BoardRenderer.h"
#include "StatsRenderer.h"

class ConsoleBaseRenderer: public RendererType{
    BoardRenderer board_renderer_;
    StatsRenderer stats_renderer_;
public:
    ConsoleBaseRenderer(const RenderStyle& style): board_renderer_(style) {}

    void render(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player,const DifficultySettings& difficulty) override;

    void SwapMode();
    void showMessage(const std::string& message);
private:
    void grawGame(std::vector<std::string> stats,
    std::vector<std::string> table);  
};

#endif