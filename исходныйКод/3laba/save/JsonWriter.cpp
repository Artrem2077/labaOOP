#include "JsonWriter.h"
#include "JsonKeys.h"

nlohmann::json JsonWriter::dataToJson(SaveData& data) {
    std::string diffStr;
    switch (data.difficulty) {
        case DifficultyType::Easy:
            diffStr = JsonKeys::DiffEasy;
            break;
        case DifficultyType::Normal:
            diffStr = JsonKeys::DiffNormal;
            break;
        case DifficultyType::Hard:
            diffStr = JsonKeys::DiffHard;
            break;
    }

    nlohmann::json modsArray = nlohmann::json::array();
    for (int i = 0; i < data.modifiers.size(); i++) {
        std::string modStr;
        switch (data.modifiers[i]) {
            case DifficultyModifier::OneAbilityPerTurn:
                modStr = JsonKeys::ModOneAbility;;
                break;
            case DifficultyModifier::RandomStatusEachTurn:
                modStr = JsonKeys::ModRandomStat;
                break;
            case DifficultyModifier::KeepStatusesBetweenLevels:
                modStr = JsonKeys::ModKeepStats;
                break;
            case DifficultyModifier::NoAbilityUpgrade:
                modStr = JsonKeys::ModNoUpgrade;;
                break;
        }
        modsArray.push_back(modStr);
    }
    return {
        {JsonKeys::LevelIndex, data.levelIndex},
        {JsonKeys::Difficulty, diffStr},
        {JsonKeys::Modifiers , modsArray},
        {JsonKeys::LevelField, levelToJson(data.level)}
    };
}


nlohmann::json JsonWriter::levelToJson(LevelData& data) {
    nlohmann::json cellsArray = nlohmann::json::array();
    for (int y = 0; y < data.cells.size(); ++y) {
        for (int x = 0; x < data.cells[y].size(); ++x) {
            cellsArray.push_back(cellToJson(data.cells[y][x]));
        }
    }

    nlohmann::json unitsArray = nlohmann::json::array();
    for (int i = 0; i < data.enemies.size(); ++i) {
        unitsArray.push_back(unitToJson(data.enemies[i]));
    }

    nlohmann::json factoriesArray = nlohmann::json::array();
    for (int i = 0; i < data.factories.size(); ++i) {
        factoriesArray.push_back(factoryToJson(data.factories[i]));
    }

    return {
        {JsonKeys::Width, data.width},
        {JsonKeys::Height, data.height},
        {JsonKeys::Cells, cellsArray},
        {JsonKeys::Player,unitToJson(data.player)},
        {JsonKeys::Enemies, unitsArray},
        {JsonKeys::Factories, factoriesArray}
    };
}

nlohmann::json JsonWriter::unitToJson(UnitData& data) {
    std::string teamStr = (data.team == Team::Enemy) ? JsonKeys::TeamEnemy : JsonKeys::TeamPlayer;

    nlohmann::json abilitiesArray = nlohmann::json::array();
    for (int i = 0; i < data.ability.size(); ++i) {
        abilitiesArray.push_back(abilityToJson(data.ability[i]));
    }

    nlohmann::json statusesArray = nlohmann::json::array();
    for (int i = 0; i < data.status.size(); ++i) {
        statusesArray.push_back(statusToJson(data.status[i]));
    }

    nlohmann::json inventoryArray = nlohmann::json::array();
    for (int i = 0; i < data.items.size(); ++i) {
        inventoryArray.push_back(itemToJson(data.items[i]));
    }

    return {
        {JsonKeys::Team, teamStr}, {JsonKeys::Pos, posToJson(data.pos)},
        {JsonKeys::Hp, data.Hp}, {JsonKeys::MaxHp, data.maxHp},
        {JsonKeys::Energy, data.Eng}, {JsonKeys::MaxEnergy, data.maxEng},
        {JsonKeys::Speed, data.Sped}, {JsonKeys::MaxSpeed, data.maxSped},
        {JsonKeys::Attack, data.Atack}, {JsonKeys::Vision, data.Visiom},
        {JsonKeys::Exp, data.Exp}, {JsonKeys::Rank, data.Rank},
        {JsonKeys::Abilities, abilitiesArray},
        {JsonKeys::Statuses, statusesArray},
        {JsonKeys::Inventory, inventoryArray}
    };
}

nlohmann::json JsonWriter::cellToJson(CellData& data) {
    std::string typeStr = (data.type == CellType::Passable) ?
    JsonKeys::CellPassable : JsonKeys::CellImpassable;

    nlohmann::json statusesArray = nlohmann::json::array();
    for (int i = 0; i < data.statuses.size(); ++i) {
        std::string stStr = caseStatusType(data.statuses[i]);
        statusesArray.push_back(stStr);
    }

    return {
        {JsonKeys::Type, typeStr},
        {JsonKeys::MoveCost, data.moveCost},
        {JsonKeys::Visible, data.visible},
        {JsonKeys::Known, data.known},
        {JsonKeys::Statuses, statusesArray}
    };
}

nlohmann::json JsonWriter::factoryToJson(FactoryData& data){
    nlohmann::json j;
    j[JsonKeys::Pos] = posToJson(data.topLeft);
    j[JsonKeys::Hp] = data.hp;
    j[JsonKeys::MaxHp]  = data.maxHp;
    j[JsonKeys::Period] = data.period;
    j[JsonKeys::Ticks]  = data.ticks;
    return j;
}

nlohmann::json JsonWriter::statusToJson(StatusData& data) {
    std::string typeStr = caseStatusType(data.type);
    return {
        {JsonKeys::Type, typeStr},
        {JsonKeys::Param1, data.param1},
        {JsonKeys::Param2, data.param2}
    };
}

nlohmann::json JsonWriter::abilityToJson(AbilityData& data) {
    std::string typeStr;
    switch (data.type) {
        case AbilityType::Heal:
            typeStr = JsonKeys::AbHeal;
            break;
        case AbilityType::HitAround:
            typeStr = JsonKeys::AbHitAround;
            break;
        case AbilityType::RangedHit:
            typeStr = JsonKeys::AbRangedHit;
            break;
        case AbilityType::Teleport:
            typeStr = JsonKeys::AbTeleport;
            break;
    }
    return {{JsonKeys::Type, typeStr}, {JsonKeys::LevelField, data.level}};
}

nlohmann::json JsonWriter::itemToJson(ItemSlotData& data){
    std::string typeStr;
    switch (data.type) {
        case ItemType::HealthPotion:
            typeStr = JsonKeys::ItHealth;
            break;
        case ItemType::EnergyPotion:
            typeStr = JsonKeys::ItEnergy; 
            break;
        case ItemType::AttackPotion:
            typeStr = JsonKeys::ItAttack;
            break;
    }
    return {{JsonKeys::Type, typeStr}, {JsonKeys::Count, data.count}};
}

nlohmann::json JsonWriter::posToJson(Position& p){
    return {{JsonKeys::X,p.getX()},{JsonKeys::Y,p.getY()}};    
}

std::string JsonWriter::caseStatusType(StatusType type){
    switch (type) {
        case StatusType::Slow:
            return JsonKeys::Slow;
        case StatusType::Overload:
            return JsonKeys::Overload;
        case StatusType::Burning:
            return JsonKeys::Burning;
        case StatusType::Shield:
            return JsonKeys::Shield;
        case StatusType::AttackUp:
            return JsonKeys::AttackUp;
        case StatusType::ItemDrop:
            return JsonKeys::ItemDrop;
    }
    return "";
}