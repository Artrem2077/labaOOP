#include "level.h"
#include "EntityUtils.h"

bool Level::checkCellBaseParametr(Position target){
    bool check = true;
    if(!board_.isInside(target)){
        check = false;
    }
    if(!board_.isPassable(target)){
        check = false;
    }
    EntityUtils untils;
    if(untils.findRobot(units_,target) != nullptr){
        check = false;
    }
    if(untils.findFactory(factories_,target) != nullptr){
        check = false;
    }
    return check;
}
void Level::replacePlayer(std::unique_ptr<Unit> player){
    units_.erase(std::remove_if(units_.begin(), units_.end(),
        [this](const std::unique_ptr<Unit>& u) { return u.get() == player_; }),
    units_.end());
    setPlayer(std::move(player));
}

void Level::setPlayer(std::unique_ptr<Unit> player) {
    player_ = player.get();
    units_.push_back(std::move(player));
}