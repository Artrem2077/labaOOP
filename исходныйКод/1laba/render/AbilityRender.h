#ifndef ABILITYRENDER_H
#define ABILITYRENDER_H

#include "AbilityType.h"
#include "Ability.h"
#include <string>

class AbilityRender{
public:
    std::string name(AbilityType type) const;
    std::string summary(const Ability* ability) const;
};


#endif