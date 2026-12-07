#ifndef ABILITYCONTROL_H
#define ABILITYCONTROL_H

#include "InputHandler.h"
#include "AbilityRender.h"
#include "AbilityFactory.h"
#include "RobotAbilities.h"

class AbilityUI{
    InputHandler& input_;
    AbilityFactory factory_;
    AbilityRender ability_render_;
public:
    AbilityUI(InputHandler& input) : input_(input) {}

    void LevelUp(RobotAbilities& abilities, bool allow_upgrade = true);
    AbilityType selectStartingAbility(const std::vector<AbilityType>& options);
private:
    void printHavAbilities(const RobotAbilities& abilities);
    std::vector<AbilityType> findAvailaAbilit(const RobotAbilities& abilities);
    void printAvailaeAbilit(const std::vector<AbilityType>& available, int base_ind);
    void onlyLevelUp(RobotAbilities& abilities, int base_ind,
    const std::vector<AbilityType>& available,bool allow_upgrade);
};



#endif