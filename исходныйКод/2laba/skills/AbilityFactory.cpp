#include "AbilityFactory.h"
#include "Heal.h"
#include "HitAround.h"
#include "RangedHit.h"
#include "Teleport.h"
#include <cstdlib>

std::unique_ptr<Ability> AbilityFactory::create(AbilityType type){
    switch (type) {
        case AbilityType::Heal:
            return std::make_unique<Heal>();
        case AbilityType::HitAround:
            return std::make_unique<HitAround>();
        case AbilityType::RangedHit:
            return std::make_unique<RangedHit>();
        case AbilityType::Teleport:
        return std::make_unique<Teleport>();
    }
    return nullptr;
}

std::unique_ptr<Ability> AbilityFactory::createRandomEnemyAbility(){
    AbilityType EnemyTypes[] = {
        AbilityType::Heal,
        AbilityType::Teleport
    };
    int Count = sizeof(EnemyTypes) / sizeof(EnemyTypes[0]);
    return create(EnemyTypes[std::rand() % Count]);
}

std::vector<AbilityType> AbilityFactory::getPlayerChoosableTypes(){
    return {AbilityType::HitAround, AbilityType::RangedHit,
    AbilityType::Heal, AbilityType::Teleport};
}