#ifndef UNITSTATUSES_H
#define UNITSTATUSES_H

#include <memory>
#include <vector>

#include "Status.h"

class UnitStatuses{
    std::vector<std::unique_ptr<Status>> statuses_;
public:
    void add(std::unique_ptr<Status> new_status);
    void clearStatuses();

    void turnStart(class Unit& target);
    void turnEnd(class Unit& target);
    void abilityUseAttempt();

    bool canMove() const;
    bool canUseAbility() const;
    
    int absorbDamage(int amount);
    int getAttackModif() const;

    std::vector<std::unique_ptr<Status>>& getAll() { return statuses_;}
    const std::vector<std::unique_ptr<Status>>& getAll() const { return statuses_;}
    void applyStatus(StatusType type);
};

#endif