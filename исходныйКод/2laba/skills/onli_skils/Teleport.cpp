#include "Teleport.h"

bool Teleport::canUse(const Unit& user, const Position& target, const AbilityWorldView& view){
    if(user.getBody().getStats().getEnergy().getValue() < energy_cost_){
        return false;
    }

    if (!view.isInside(target) || !view.isPassable(target)){
        return false;
    }

    if (view.getRobotAt(target) != nullptr){
        return false;
    }
    if (view.getFactoryAt(target) != nullptr){
        return false;
    }
    int dist = user.getPosition().chebyshevDistanceTo(target);
    return dist >= 1 && dist <= radius_;
}

void Teleport::use(Unit& user, const Position& target, AbilityWorldView& view) {
    user.getBody().spendEnergy(energy_cost_);
    user.setPosition(target);

    std::vector<StatusType> cellStatuses = view.getCellStatuses(target);
    std::vector<StatusType> appliedStatuses;

    if(!cellStatuses.empty()){
        for(int i = 0;i<cellStatuses.size();i++){
            if(cellStatuses[i] == StatusType::ItemDrop){
                if(view.isMainCharacter(user)){
                    user.getInventory().addRandomItem();
                    appliedStatuses.push_back(cellStatuses[i]);
                }
            }else{
                user.getStatuses().applyStatus(cellStatuses[i]);
                appliedStatuses.push_back(cellStatuses[i]);
            }
        }
        view.removeCellStatus(target,appliedStatuses);
    }
}

void Teleport::upgrade(){
    level_++;
    energy_cost_-=AbilityConfig::TeleportDiscountLevelUpCost;

    if (energy_cost_ < AbilityConfig::TeleportMinCost){
        energy_cost_ = AbilityConfig::TeleportMinCost;
    }
}