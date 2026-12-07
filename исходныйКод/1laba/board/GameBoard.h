#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "Cell.h"
#include "Position.h"
#include "Cell_and_board_config.h"
#include <vector>

class GameBoard{
    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_;
public:
    GameBoard(int width, int height);

    int getWidth() const { return width_;}
    int getHeight() const { return height_;}

    Cell& getCell(Position pos) {return cells_[pos.getY()][pos.getX()];} 
    const Cell& getCell(Position pos) const {return cells_[pos.getY()][pos.getX()];}

    void setCell(const Cell& cell ,Position pos) {cells_[pos.getY()][pos.getX()] = cell;}
    void generate(int statusDensity =0);
    void resetVisibil();

    bool isInside(Position pos) const;
    bool isPassable(Position pos) const;
private:
    bool isBorder(Position pos) const;
    void fillCostCeills();
    Position findFreePosit();
    void createOneLine();
    void creatLines();
    Position addLineSegment(Position current, int direction, int axis);
    void generateStatuses(int density);
};

#endif