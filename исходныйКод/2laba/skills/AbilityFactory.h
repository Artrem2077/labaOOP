#ifndef ABILITYFACTORY_H
#define ABILITYFACTORY_H

#include "AbilityType.h"
#include "Ability.h"
#include <memory>
#include <vector>

class AbilityFactory{
public:
    std::unique_ptr<Ability> create(AbilityType type);
    std::unique_ptr<Ability> createRandomEnemyAbility();
    std::vector<AbilityType> getPlayerChoosableTypes();
};

#endif