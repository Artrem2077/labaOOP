#include "BoardAbilityView.h"
#include "GameBoard.h"
#include "EntitiesController.h"

std::vector<Unit*> BoardAbilityView::getRobotsInSquare(Position center, int radius) const {
    std::vector<Unit*> result;
    for (int y = center.getY() - radius; y <= center.getY() + radius; y++) {
        for (int x = center.getX() - radius; x <= center.getX() + radius; x++) {
            Position p(x, y);
            if (!board_.isInside(p) || !board_.isPassable(p)) continue;
            Unit* u = entities_.findRobot(p);
            if (u != nullptr) result.push_back(u);
        }
    }
    return result;
}

std::vector<RobotFactory*> BoardAbilityView::getFactoriesInSquare(Position center, int radius) const{
    std::vector<RobotFactory*> result;
    
    for (int y = center.getY() - radius; y <= center.getY() + radius; y++) {
        for (int x = center.getX() - radius; x <= center.getX() + radius; x++) {
            RobotFactory* f = entities_.findRobotFactory(Position(x, y));
            if (f != nullptr) {
                result.push_back(f);
            }
        }
    }
    return result;
}
std::vector<StatusType> BoardAbilityView::getCellStatuses(Position pos) const{
    return board_.getCell(pos).getStatuses();
}

void BoardAbilityView::removeCellStatus(Position pos, const std::vector<StatusType>& applied){
    board_.getCell(pos).removeRandomStatus(applied);
}

bool BoardAbilityView::isMainCharacter(const Unit& unit) const{
    return &unit == entities_.getPlayer();
}