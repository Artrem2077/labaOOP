#include "AbilityUI.h"
#include <iostream>

AbilityType AbilityUI::selectStartingAbility(const std::vector<AbilityType>& options){
    std::cout << "\n=== Выбор стартовой способности ===\n";

    for (int  i = 0; i < options.size(); i++) {
        std::cout << (i + 1) << ". " << ability_render_.name(options[i]) << "\n";
    }

    while (true)
    {
        int n = input_.getInt();
        if(n >=1 && n <=options.size()){
            return options[n - 1];
        }
    }
}

void AbilityUI::LevelUp(RobotAbilities& abilities, bool allow_upgrade){

    int base = abilities.size();
    printHavAbilities(abilities);

    std::vector<AbilityType> available = findAvailaAbilit(abilities);
    if (available.empty() && !allow_upgrade) return;

    printAvailaeAbilit(available,base);

    onlyLevelUp(abilities,base,available,allow_upgrade);
}

void AbilityUI::printHavAbilities(const RobotAbilities& abilities){
    std::cout << "Текущие способности:\n";
    for (int i = 0; i < abilities.size(); ++i) {
        std::cout << (i + 1) << ". " << ability_render_.summary(abilities.get(i)) << "\n";
    }
}

std::vector<AbilityType> AbilityUI::findAvailaAbilit(const RobotAbilities& abilities){
    std::vector<AbilityType> available;
    
    for (AbilityType t : factory_.getPlayerChoosableTypes()){
        bool have = false;
        for (int i = 0; i < abilities.size(); i++) {
            if (abilities.get(i)->getTypeAbility() == t){
                have = true;
                break;
            }
        }
        if (!have) available.push_back(t);
    }
    return available;
}

void AbilityUI::printAvailaeAbilit(const std::vector<AbilityType>& available, int base_ind){
    if (!available.empty()) {
        std::cout << "\nНовые способности:\n";

        for (int i = 0; i < available.size(); ++i) {
            std::cout << (base_ind + i + 1) << ". " << ability_render_.name(available[i]) << "\n";
        }
    }
}

void AbilityUI::onlyLevelUp(RobotAbilities& abilities,
int base_ind, const std::vector<AbilityType>& available,bool allow_upgrade){
    int max_choice = base_ind + available.size();

    while (true) {
        int n = input_.getInt();
        if(n < 0 || n > max_choice){
            continue;
        }
        if(n <= base_ind){
            if (!allow_upgrade) {
                std::cout << "Улучшать способности запрещено!\n";
                continue;
            }
            abilities.get(n-1)->upgrade();
        }else{
            int i = n - base_ind -1;
            abilities.add(factory_.create(available[i]));
        }
        return;
    }
}
