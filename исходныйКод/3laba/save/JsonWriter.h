#ifndef JSONWRITER_H
#define JSONWRITER_H

#include "SaveData.h"
#include "json.hpp"

class JsonWriter{
public:
    nlohmann::json dataToJson(SaveData& data);
private:
    nlohmann::json levelToJson(LevelData& data);
    nlohmann::json unitToJson(UnitData& data);
    nlohmann::json cellToJson(CellData& data);
    nlohmann::json factoryToJson(FactoryData& data);
    nlohmann::json statusToJson(StatusData& data);
    nlohmann::json abilityToJson(AbilityData& data);
    nlohmann::json itemToJson(ItemSlotData& data);
    nlohmann::json posToJson(Position& p);
    std::string caseStatusType(StatusType type);
};

#endif