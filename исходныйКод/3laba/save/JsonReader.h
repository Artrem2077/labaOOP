#ifndef JSONREADER_H
#define JSONREADER_H

#include "SaveData.h"
#include "json.hpp"
#include <optional>

class JsonReader{
public:
    std::optional<SaveData> jsonToData(nlohmann::json& j);
private:    
    std::optional<LevelData> jsonToLevel(nlohmann::json& j);
    std::optional<UnitData> jsonToUnit(nlohmann::json& j);
    std::optional<CellData> jsonToCell(nlohmann::json& j);
    std::optional<FactoryData> jsonToFactory(nlohmann::json& j);
    std::optional<StatusData> jsonToStatus(nlohmann::json& j);
    std::optional<AbilityData> jsonToAbility(nlohmann::json& j);
    std::optional<ItemSlotData> jsonToItem(nlohmann::json& j);
    std::optional<Position> jsonToPos(nlohmann::json& j);
};

#endif