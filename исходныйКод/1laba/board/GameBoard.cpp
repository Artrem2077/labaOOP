#include "GameBoard.h"
#include <stdexcept>

GameBoard::GameBoard(int width, int height):
    width_(width), height_(height){
        if(width < Cell_and_board_config::MinSize ||
        width > Cell_and_board_config::MaxSize||
        height < Cell_and_board_config::MinSize ||
        height > Cell_and_board_config::MaxSize ){
            throw std::invalid_argument("Invalid size");
        }
        cells_.resize(height_, std::vector<Cell>(width_));
}

bool GameBoard::isInside(Position pos) const{
    return (pos.getX() >=0 && pos.getX() < width_) &&
    (pos.getY() >=0 && pos.getY() < height_);
}

bool GameBoard::isPassable(Position pos) const{
    return isInside(pos) && getCell(pos).isPassable();
}

void GameBoard::resetVisibil(){
    for(int y = 0; y <cells_.size(); y++){
        for(int x = 0; x < cells_[y].size();x++){
            cells_[y][x].setVisible(false);
        }
    }
}
bool GameBoard::isBorder(Position pos) const {
    return (pos.getX() == 0 || pos.getX() == (width_ -1)) ||
    (pos.getY() == 0 || pos.getY() == (height_ -1));
}

void GameBoard::generate(int statusDensity){
    fillCostCeills();
    creatLines();
    generateStatuses(statusDensity);
}

void GameBoard::fillCostCeills(){
    for(int y = 0; y < height_;y++){
        for(int x = 0; x < width_;x++){

            int deviat = (rand() %(2* Cell_and_board_config::DispersionMovCost +1) -
            Cell_and_board_config::DispersionMovCost);
            int cost = Cell_and_board_config::BaseMovCost + deviat;
            if(cost < 0) cost = 1;
            
            cells_[y][x].setMovmentCost(cost);
        }
    }
}

Position GameBoard::findFreePosit(){
    Position pos(-1,-1);
    for(int i = 0; i < Cell_and_board_config::LineStartChance;i++){
        int x = rand() % width_;
        int y = rand() % height_;
        Position findPos(x,y);
        if(isBorder(findPos)) continue;
        if(!getCell(findPos).isPassable()) continue;
        pos = findPos;
        break;
    }
    return pos;
}
Position GameBoard::addLineSegment(Position current, int direction, int axis){
    Position next;
    if(axis ==0){
        next = Position(current.getX() + direction, current.getY());
    }else{
        next = Position(current.getX(), current.getY() + direction);
    }
    return next;
}

void GameBoard::createOneLine(){
    Position pos = findFreePosit();
    if(pos.getX()==-1) return;

    getCell(pos).setCellType(CellType::Impassable);

    int axis = rand() %2;
    int direction = (rand() % 2 ==0) ? 1 : -1;

    for(int i = 0; i< Cell_and_board_config::LineChance;i++){
        Position next = addLineSegment(pos, direction, axis);

        if(!isInside(next)){
            direction = -direction;
            next = addLineSegment(pos, direction, axis);
            if(!isInside(next)){
                continue;
            }
        }
        if(isBorder(next)) continue;
        if(!getCell(next).isPassable()) continue;

        getCell(next).setCellType(CellType::Impassable);
        pos = next;
    }
}

void GameBoard::creatLines(){
    for(int i = 0; i < Cell_and_board_config::LineCount;i++){
        createOneLine();
    }
}

void GameBoard::generateStatuses(int density) {
    StatusType types[] = { StatusType::Slow, StatusType::Overload,
        StatusType::Burning, StatusType::Shield, StatusType::ItemDrop};
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (!cells_[y][x].isPassable()) continue;
            int chance = rand() % Cell_and_board_config::StatusChanceRoll;
            int count = 0;

            if(chance<=Cell_and_board_config::StatusTwoThreshold+density){
                count = 2;
            }else if(chance<=Cell_and_board_config::StatusOneThreshold + density){
                count = 1;
            }
            for (int i = 0; i < count; i++) {
                int type = rand() % 5;
                cells_[y][x].addStatus(types[type]);
            }
        }
    }
}