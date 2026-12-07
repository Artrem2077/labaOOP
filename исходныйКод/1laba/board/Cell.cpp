#include "Cell.h"
#include <cstdlib>

Cell::Cell(CellType cellType, int movment_cost): 
    cellType_(cellType), movment_cost_(movment_cost),
    visible_(false), is_known_(false){}


void Cell::setVisible(bool status){
    visible_ = status;
    if (status && !isPassable()) {
        is_known_ = true;
    }
}

void Cell::removeRandomStatus(const std::vector<StatusType>& appliedStatuses){
    if (appliedStatuses.empty()) return;
    int randInd = std::rand() % appliedStatuses.size();

    StatusType typeToRemove = appliedStatuses[randInd];
    for (int i = 0; i < statuses_.size(); ++i) {
        if (statuses_[i] == typeToRemove) {
            statuses_.erase(statuses_.begin() + i);
            break;
        }
    }
}