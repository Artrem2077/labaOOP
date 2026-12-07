#include "UnitStatuses.h"
#include "Status.h"
#include "Unit.h"
#include <algorithm>
#include "StatusFactory.h"

void UnitStatuses::add(std::unique_ptr<Status> new_status){
    for(int i = 0; i < statuses_.size();i++){
        if(statuses_[i]->getType() == new_status->getType()){
            statuses_[i]->stack(*new_status);
            return;
        }
    }
    statuses_.push_back(std::move(new_status));
}

void UnitStatuses:: clearStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
        [](const std::unique_ptr<Status>& s) { return s->isExpired(); }),
        statuses_.end()
    );
}

void UnitStatuses::turnStart(Unit& target){
    for(int i = 0; i < statuses_.size();i++){
        statuses_[i]->turnStart(target);
    }
    clearStatuses();
}

void UnitStatuses::turnEnd(Unit& target){
    for(int i = 0; i < statuses_.size();i++){
        statuses_[i]->turnEnd(target);
    }
    clearStatuses();
}

void UnitStatuses::abilityUseAttempt(){
    for(int i = 0; i < statuses_.size();i++){
        statuses_[i]->abilityUseAttempt();
    }
    clearStatuses();
}

bool UnitStatuses::canMove() const{
    for(int i = 0; i < statuses_.size();i++){
        if(!statuses_[i]->canMove()){
            return false;
        }
    }
    return true;
}

bool UnitStatuses::canUseAbility() const{
    for(int i = 0; i < statuses_.size();i++){
        if(!statuses_[i]->canUseAbility()){
            return false;
        }
    }
    return true;
}

int UnitStatuses::absorbDamage(int amount){
    for(int i = 0; i < statuses_.size();i++){
        amount = statuses_[i]->absorbDamage(amount);
    }

    clearStatuses();
    return amount;
}

void UnitStatuses::applyStatus(StatusType type){
    StatusFactory statFact;
    auto new_status = statFact.create(type);
    if (new_status) {
        add(std::move(new_status));
    }
}

int UnitStatuses::getAttackModif() const{
    int all = 0;
    for(int i = 0; i < statuses_.size();i++){
        all += statuses_[i]->getAttackModifier();
    }
    return all;
}