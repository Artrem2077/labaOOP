#include "DifficultySettings.h"
#include "DifficultyConfig.h"

DifficultySettings::DifficultySettings(DifficultyType difficulty):
difficulty_(difficulty), enemy_rank_bonus_(0){

    int random_mods_count = 0;
    switch(difficulty_){
        case DifficultyType::Easy:
            enemy_rank_bonus_ = DifficultyConfig::EasyEnemyRankBonus;
            random_mods_count = DifficultyConfig::EasyRandomModifiersCount;
            break;
        case DifficultyType::Normal:
            enemy_rank_bonus_ = DifficultyConfig::NormalEnemyRankBonus;
            random_mods_count = DifficultyConfig::NormalRandomModifiersCount;
            break;
        case DifficultyType::Hard:
            enemy_rank_bonus_ = DifficultyConfig::HardEnemyRankBonus;
            random_mods_count = DifficultyConfig::HardRandomModifiersCount;
            break;
    }
    createRandomModifiers(random_mods_count);
}


void DifficultySettings::createRandomModifiers(int count) {
    std::vector<DifficultyModifier> list = {
        DifficultyModifier::OneAbilityPerTurn,
        DifficultyModifier::RandomStatusEachTurn,
        DifficultyModifier::KeepStatusesBetweenLevels,
        DifficultyModifier::NoAbilityUpgrade
    };
    
    for (int i = 0; i < count; i++) {
        int randInd = std::rand() % list.size();
        modifiers_.push_back(list[randInd]);
        list.erase(list.begin() + randInd);
    }
}

bool DifficultySettings::hasModifier(DifficultyModifier mod){
    for(int i = 0; i < modifiers_.size();i++){
        if(modifiers_[i] == mod){
            return true;
        }
    }
    return false;
}