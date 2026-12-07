#include "JsonReader.h"
#include "JsonKeys.h"

std::optional<SaveData> JsonReader::jsonToData(nlohmann::json& j) {
    try {
        SaveData data;
        data.levelIndex = j.at(JsonKeys::LevelIndex).get<int>();
        if (data.levelIndex < 0) return std::nullopt;
        std::string diffStr = j.at(JsonKeys::Difficulty).get<std::string>();
        if (diffStr == JsonKeys::DiffEasy) data.difficulty = DifficultyType::Easy;
        else if (diffStr == JsonKeys::DiffNormal) data.difficulty = DifficultyType::Normal;
        else if (diffStr == JsonKeys::DiffHard) data.difficulty = DifficultyType::Hard;
        else return std::nullopt;

        nlohmann::json modsArray = j.at(JsonKeys::Modifiers);
        if (!modsArray.is_array()) return std::nullopt;

        for (int i = 0; i < modsArray.size(); ++i) {
            std::string modStr = modsArray[i].get<std::string>();
            if (modStr == JsonKeys::ModOneAbility)
                data.modifiers.push_back(DifficultyModifier::OneAbilityPerTurn);
            else if (modStr == JsonKeys::ModRandomStat)
                data.modifiers.push_back(DifficultyModifier::RandomStatusEachTurn);
            else if (modStr == JsonKeys::ModKeepStats)
                data.modifiers.push_back(DifficultyModifier::KeepStatusesBetweenLevels);
            else if (modStr == JsonKeys::ModNoUpgrade)
                data.modifiers.push_back(DifficultyModifier::NoAbilityUpgrade);
            else
                return std::nullopt;
        }

        nlohmann::json levelJson = j.at(JsonKeys::Level);
        std::optional<LevelData> lvl = jsonToLevel(levelJson);
        if (!lvl) return std::nullopt;
        data.level = *lvl;

        return data;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}


std::optional<LevelData> JsonReader::jsonToLevel(nlohmann::json& j) {
    try {
        LevelData lvl;
        lvl.width = j.at(JsonKeys::Width).get<int>();
        lvl.height = j.at(JsonKeys::Height).get<int>();

        if (lvl.width <= 0 || lvl.height <= 0) return std::nullopt;

        nlohmann::json cellsArray = j.at(JsonKeys::Cells);
        if (!cellsArray.is_array() || cellsArray.size() != size_t(lvl.width * lvl.height)) {
            return std::nullopt;
        }
        lvl.cells.resize(lvl.height, std::vector<CellData>(lvl.width));
        int idx = 0;
        for (int y = 0; y < lvl.height; ++y) {
            for (int x = 0; x < lvl.width; ++x) {
                std::optional<CellData> cell = jsonToCell(cellsArray[idx++]);
                if (!cell) return std::nullopt;
                lvl.cells[y][x] = *cell;
            }
        }

        nlohmann::json playerJson = j.at(JsonKeys::Player);
        std::optional<UnitData> player = jsonToUnit(playerJson);
        if (!player) return std::nullopt;
        if (player->pos.getX() < 0 || player->pos.getX() >= lvl.width ||
            player->pos.getY() < 0 || player->pos.getY() >= lvl.height) {
            return std::nullopt;
        }
        lvl.player = *player;

        nlohmann::json enemiesArray = j.at(JsonKeys::Enemies);
        if (!enemiesArray.is_array()) return std::nullopt;
        for (int i = 0; i < enemiesArray.size(); ++i) {
            std::optional<UnitData> enemy = jsonToUnit(enemiesArray[i]);
            if (!enemy) return std::nullopt;
            if (enemy->pos.getX() < 0 || enemy->pos.getX() >= lvl.width ||
                enemy->pos.getY() < 0 || enemy->pos.getY() >= lvl.height) {
                return std::nullopt;
            }
            lvl.enemies.push_back(*enemy);
        }

        nlohmann::json factoriesArray = j.at(JsonKeys::Factories);
        if (!factoriesArray.is_array()) return std::nullopt;
        for (int i = 0; i < factoriesArray.size(); ++i) {
            std::optional<FactoryData> fac = jsonToFactory(factoriesArray[i]);
            if (!fac) return std::nullopt;
            if (fac->topLeft.getX() < 0 || fac->topLeft.getX() >= lvl.width ||
                fac->topLeft.getY() < 0 || fac->topLeft.getY() >= lvl.height ||
                fac->hp < 0 || fac->hp > fac->maxHp || fac->period <= 0 || fac->ticks < 0) {
                return std::nullopt;
            }
            lvl.factories.push_back(*fac);
        }

        return lvl;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<UnitData> JsonReader::jsonToUnit(nlohmann::json& j) {
    try {
        UnitData u;

        std::string teamStr = j.at(JsonKeys::Team).get<std::string>();
        if (teamStr == JsonKeys::TeamEnemy) u.team = Team::Enemy;
        else if (teamStr == JsonKeys::TeamPlayer) u.team = Team::Player;
        else return std::nullopt;

        std::optional<Position> pos = jsonToPos(j.at("pos"));
        if (!pos) return std::nullopt;
        u.pos = *pos;

        u.Hp = j.at(JsonKeys::Hp).get<int>();
        u.maxHp = j.at(JsonKeys::MaxHp).get<int>();
        u.Eng = j.at(JsonKeys::Energy).get<int>();
        u.maxEng = j.at(JsonKeys::MaxEnergy).get<int>();
        u.Sped = j.at(JsonKeys::Speed).get<int>();
        u.maxSped = j.at(JsonKeys::MaxSpeed).get<int>();
        u.Atack = j.at(JsonKeys::Attack).get<int>();
        u.Visiom = j.at(JsonKeys::Vision).get<int>();
        u.Exp = j.at(JsonKeys::Exp).get<int>();
        u.Rank = j.at(JsonKeys::Rank).get<int>();

        if (u.maxHp <= 0 || u.Hp < 0 || u.Hp > u.maxHp) return std::nullopt;
        if (u.maxEng  < 0 || u.Eng < 0 || u.Eng > u.maxEng) return std::nullopt;
        if (u.maxSped < 0 || u.Sped < 0 || u.Sped > u.maxSped) return std::nullopt;
        if (u.Atack < 0 || u.Visiom <= 0 || u.Exp < 0 || u.Rank < 1) return std::nullopt;

        nlohmann::json& abilitiesArray = j.at(JsonKeys::Abilities);
        if (!abilitiesArray.is_array()) return std::nullopt;
        for (int i = 0; i < abilitiesArray.size(); ++i) {
            std::optional<AbilityData> ab = jsonToAbility(abilitiesArray[i]);
            if (!ab) return std::nullopt;
            u.ability.push_back(*ab);
        }

        nlohmann::json& statusesArray = j.at(JsonKeys::Statuses);
        if (!statusesArray.is_array()) return std::nullopt;
        for (int i = 0; i < statusesArray.size(); ++i) {
            std::optional<StatusData> st = jsonToStatus(statusesArray[i]);
            if (!st) return std::nullopt;
            u.status.push_back(*st);
        }

        nlohmann::json& inventoryArray = j.at(JsonKeys::Inventory);;
        if (!inventoryArray.is_array()) return std::nullopt;
        for (int i = 0; i < inventoryArray.size(); ++i) {
            std::optional<ItemSlotData> item = jsonToItem(inventoryArray[i]);
            if (!item) return std::nullopt;
            u.items.push_back(*item);
        }

        return u;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<CellData> JsonReader::jsonToCell(nlohmann::json& j) {
    try {
        CellData c;
        std::string typeStr = j.at(JsonKeys::Type).get<std::string>();
        if (typeStr == JsonKeys::CellPassable) c.type = CellType::Passable;
        else if (typeStr == JsonKeys::CellImpassable) c.type = CellType::Impassable;
        else return std::nullopt;

        c.moveCost = j.at(JsonKeys::MoveCost).get<int>();
        if (c.moveCost < 0) return std::nullopt;

        c.visible = j.at(JsonKeys::Visible).get<bool>();
        c.known = j.at(JsonKeys::Known).get<bool>();

        const nlohmann::json& statusesArray = j.at(JsonKeys::Statuses);
        if (!statusesArray.is_array()) return std::nullopt;

        for (int i = 0; i < statusesArray.size(); ++i) {
            std::string stStr = statusesArray[i].get<std::string>();
            if (stStr == JsonKeys::Slow) c.statuses.push_back(StatusType::Slow);
            else if (stStr == JsonKeys::Overload) c.statuses.push_back(StatusType::Overload);
            else if (stStr == JsonKeys::Burning) c.statuses.push_back(StatusType::Burning);
            else if (stStr == JsonKeys::Shield) c.statuses.push_back(StatusType::Shield);
            else if (stStr == JsonKeys::AttackUp) c.statuses.push_back(StatusType::AttackUp);
            else if (stStr == JsonKeys::ItemDrop) c.statuses.push_back(StatusType::ItemDrop);
            else return std::nullopt;
        }

        return c;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<FactoryData> JsonReader::jsonToFactory(nlohmann::json& j){
    try {
        FactoryData f;
        std::optional<Position> pos = jsonToPos(j.at(JsonKeys::Pos));
        if (!pos) return std::nullopt;
        f.topLeft = *pos;
        f.hp = j.at(JsonKeys::Hp).get<int>();
        f.maxHp = j.at(JsonKeys::MaxHp).get<int>();
        f.period = j.at(JsonKeys::Period).get<int>();
        f.ticks = j.at(JsonKeys::Ticks).get<int>();
        return f;
    } catch (const std::exception&) {
        return std::nullopt;
    }

}

std::optional<StatusData> JsonReader::jsonToStatus(nlohmann::json& j) {
    try {
        std::string typeStr = j.at(JsonKeys::Type).get<std::string>();
        int param1 = j.at(JsonKeys::Param1).get<int>();
        int param2 = j.at(JsonKeys::Param2).get<int>();

        if (param1 < 0 || param2 < 0) return std::nullopt;

        StatusType type;
        if (typeStr == JsonKeys::Slow) type = StatusType::Slow;
        else if (typeStr == JsonKeys::Overload) type = StatusType::Overload;
        else if (typeStr == JsonKeys::Burning) type = StatusType::Burning;
        else if (typeStr == JsonKeys::Shield) type = StatusType::Shield;
        else if (typeStr == JsonKeys::AttackUp) type = StatusType::AttackUp;
        else if (typeStr == JsonKeys::ItemDrop) type = StatusType::ItemDrop;
        else return std::nullopt;

        return StatusData{type, param1, param2};
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<AbilityData> JsonReader::jsonToAbility(nlohmann::json& j) {
    try {
        std::string typeStr = j.at(JsonKeys::Type).get<std::string>();
        int level = j.at(JsonKeys::LevelField).get<int>();
        if (level < 1) return std::nullopt;

        AbilityType type;
        if (typeStr == JsonKeys::AbHeal) type = AbilityType::Heal;
        else if (typeStr == JsonKeys::AbHitAround) type = AbilityType::HitAround;
        else if (typeStr == JsonKeys::AbRangedHit) type = AbilityType::RangedHit;
        else if (typeStr == JsonKeys::AbTeleport) type = AbilityType::Teleport;
        else return std::nullopt;

        return AbilityData{type, level};
    } catch (const std::exception&) {
        return std::nullopt;
    }
}


std::optional<ItemSlotData> JsonReader::jsonToItem(nlohmann::json& j){
    try {
        std::string typeStr = j.at(JsonKeys::Type).get<std::string>();
        int count = j.at(JsonKeys::Count).get<int>();
        if (count <= 0) return std::nullopt;

        ItemType type;
        if (typeStr == JsonKeys::ItHealth) type = ItemType::HealthPotion;
        else if (typeStr == JsonKeys::ItEnergy) type = ItemType::EnergyPotion;
        else if (typeStr == JsonKeys::ItAttack) type = ItemType::AttackPotion;
        else return std::nullopt;

        return ItemSlotData{type, count};
    } catch (const std::exception&) {
        return std::nullopt;
    }

}

std::optional<Position> JsonReader::jsonToPos(nlohmann::json& j){
    try{
        return Position(j.at(JsonKeys::X).get<int>(),j.at(JsonKeys::Y).get<int>());
    }catch(std::exception&){
        return std::nullopt;
    }

}