#ifndef BOARDRENDERER_H
#define BOARDRENDERER_H

#include "GameBoard.h"
#include "Unit.h"
#include "RobotFactory.h"
#include "Position.h"
#include "RenderMode.h"
#include "RenderStyle.h"
#include "EntityUtils.h"
#include <vector>
#include <memory>
#include <string>


class BoardRenderer{
    RenderMode mode_ = RenderMode::Basic;
    EntityUtils untils;
    RenderStyle style_;
public:
    BoardRenderer() : BoardRenderer(RenderStyle()) {} 
    BoardRenderer(const RenderStyle& style) : style_(style) {}

    std::vector<std::string> getTablLines(const GameBoard& board,
        const std::vector<std::unique_ptr<Unit>>& robots,
        const std::vector<std::unique_ptr<RobotFactory>>& factories,
        const Unit& player);
    void SwapMode();
private:
    std::string getTopField(int width);
    std::string getOXline(int width);
    std::string getNumberRow(int row);
    bool isCellHidden(const GameBoard& board, Position pos) const;

    std::string getLineType(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player, int y);

    std::string getLineHp(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, int y);

    std::string printHpCount(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Position pos);

    std::string getTypeCell(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player, const Position pos);

    std::string getLineHpCount(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, int y);

    std::string alignmentHpCount(std::string countHp);

    std::string getColorCode(const GameBoard& board, Position pos,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories);

    bool hasEntity(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, Position pos);
};

#endif