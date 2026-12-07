#ifndef CELL_H
#define CELL_H
#include "CellType.h"
#include "Cell_and_board_config.h"
#include "StatusType.h"
#include <vector>
class Cell{
    CellType cellType_;
    int movment_cost_;
    bool visible_;
    bool is_known_;

    std::vector<StatusType> statuses_;
public:
    Cell(CellType cellType = CellType::Passable,
    int  movment_cost = Cell_and_board_config::DefaultMovementCost);

    CellType getCellType() const {return cellType_;}
    int getMovmentCost() const {return movment_cost_;}
    bool isPassable() const {return cellType_ == CellType::Passable;}

    bool isVisible() const {return visible_;}
    bool isKnown() const {return is_known_;}

    void setCellType( CellType type ) {cellType_ = type;}
    void setMovmentCost(int cost) {movment_cost_ = cost;}
    void setVisible(bool status);
    void setKnown(bool known) {is_known_ = known;}

    const std::vector<StatusType>& getStatuses() const { return statuses_;}
    void addStatus(StatusType type) { statuses_.push_back(type);}
    bool hasStatuses() const { return !statuses_.empty();}
    void removeRandomStatus(const std::vector<StatusType>& appliedStatuses);
};

#endif