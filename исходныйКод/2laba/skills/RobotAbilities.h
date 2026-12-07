#ifndef ROBOTABILITIES_H
#define ROBOTABILITIES_H

#include <memory>
#include <vector>
#include "Position.h"
#include "AbilityWorldView.h"

#include "Ability.h"

class Unit;

class RobotAbilities {
    std::vector<std::unique_ptr<Ability>> abilities_;
public:

    void add(std::unique_ptr<Ability> ability);

    Ability* get(int idx);
    const Ability* get(int idx) const;

    int size() const { return abilities_.size(); }
    bool empty() const { return abilities_.empty(); }

    bool use(int idx, Unit& user, const Position& target,
    AbilityWorldView& view);
};

#endif