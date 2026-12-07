#include "FixedLevel.h"
#include <fstream>
#include "Spawner.h"
#include <stdexcept>
#include "GameConfig.h"
#include "JsonKeys.h"

FixedLevel::FixedLevel(const std::string& path){
    std::ifstream file(path);
    if(!file){
        throw std::runtime_error("not open" + path);
    }

    nlohmann::json root;
    file >> root;

    for(int i = 0; i < root[JsonKeys::Levels].size();i++){
        level_jsons_.push_back(root[JsonKeys::Levels][i].dump());
    }
}

Level FixedLevel::getLevel(int idx, int rankBonus){
    if(idx <0) idx = 0;
    if(idx >=level_jsons_.size()) idx = level_jsons_.size()-1;
    return parseLevel(level_jsons_[idx],rankBonus);
}

Level FixedLevel::parseLevel(std::string& str,int rankBonus){
    nlohmann::json level =  nlohmann::json::parse(str);

    int wight = level.at(JsonKeys::Width).get<int>();
    int height = level.at(JsonKeys::Height).get<int>();
    GameBoard board(wight,height);

    parseImpassable(board, level);
    parseStatuses(board, level);
    parseCosts(board, level);

    Level lev(board);
    parsePlayer(lev, level);
    parseUnits(lev, level,rankBonus);
    parseFactories(lev, level);

    return lev;
}

void FixedLevel::parseImpassable(GameBoard& board, const nlohmann::json& level){
    
    if(!level.contains(JsonKeys::Impassable)) return;

    for(int i = 0; i < level[JsonKeys::Impassable].size();i++){
        Position pos(level[JsonKeys::Impassable][i].at(JsonKeys::X).get<int>(),
            level[JsonKeys::Impassable][i].at(JsonKeys::Y).get<int>());
        if(board.isInside(pos)){
            board.getCell(pos).setCellType(CellType::Impassable);
        }
    }
}

void FixedLevel::parseStatuses(GameBoard& board, const nlohmann::json& level){
    if(!level.contains(JsonKeys::StatusCells)) return;

    for(int i = 0;i< level[JsonKeys::StatusCells].size() ; i++) {

        Position pos(level[JsonKeys::StatusCells][i].at(JsonKeys::X).get<int>(),
        level[JsonKeys::StatusCells][i].at(JsonKeys::Y).get<int>());
        
        if (!board.isInside(pos)) continue;

        for (int j=0;j< level[JsonKeys::StatusCells][i].at(JsonKeys::Statuses).size();j++) {
            std::string typeStr = level[JsonKeys::StatusCells][i].at(JsonKeys::Statuses)[j].get<std::string>();
            StatusType type;

            if (typeStr == JsonKeys::Slow) type = StatusType::Slow;
            else if (typeStr == JsonKeys::Overload) type = StatusType::Overload;
            else if (typeStr == JsonKeys::Burning) type = StatusType::Burning;
            else if (typeStr == JsonKeys::Shield) type = StatusType::Shield;
            else if (typeStr == JsonKeys::AttackUp) type = StatusType::AttackUp;
            else if (typeStr == JsonKeys::ItemDrop) type = StatusType::ItemDrop;
            else continue;

            board.getCell(pos).addStatus(type);
        }
    }
}

void FixedLevel::parseCosts(GameBoard& board, const nlohmann::json& level){
    if(!level.contains(JsonKeys::CellCosts)) return;
    for(int i =0;i< level[JsonKeys::CellCosts].size() ;i++) {
        Position pos(level[JsonKeys::CellCosts][i].at(JsonKeys::X).get<int>(),
        level[JsonKeys::CellCosts][i].at(JsonKeys::Y).get<int>());
        
        if (!board.isInside(pos)) continue;
        int cost = level[JsonKeys::CellCosts][i].at(JsonKeys::Cost).get<int>();
        
        if (cost < 0) {
            cost = 1;
        }
        board.getCell(pos).setMovmentCost(cost);
    }
}

void FixedLevel::parsePlayer(Level& lev, const nlohmann::json& level){
    Spawner spawn;
    Position pos(level.at(JsonKeys::PlayerStart).at(JsonKeys::X).get<int>(),
    level.at(JsonKeys::PlayerStart).at(JsonKeys::Y).get<int>());
    lev.setPlayer(spawn.spawnPlayer(pos,GameConfig::BaseRankPlayer));
}

void FixedLevel::parseUnits(Level& lev, const nlohmann::json& level,int rankBonus){
    Spawner spawn;
    if(!level.contains(JsonKeys::Units)) return;
    for(int i = 0; i < level[JsonKeys::Units].size();i++){
        Position pos(level[JsonKeys::Units][i].at(JsonKeys::X).get<int>(),
        level[JsonKeys::Units][i].at(JsonKeys::Y).get<int>());

        int rank = level[JsonKeys::Units][i].at(JsonKeys::Rank).get<int>() + rankBonus;
        if(rank < 1) rank =1;
        std::string teamStr = level[JsonKeys::Units][i].at(JsonKeys::Team).get<std::string>();
        Team team = (teamStr == JsonKeys::Enemy) ? Team::Enemy : Team::Player;
        lev.addUnit(spawn.spawnRobot(team,pos,rank));
    }
}

void FixedLevel::parseFactories(Level& lev, const nlohmann::json& level){
    Spawner spawn;
    if(!level.contains(JsonKeys::Factories)) return;
    for(int i = 0; i < level[JsonKeys::Factories].size();i++){
        Position pos(level[JsonKeys::Factories][i].at(JsonKeys::X).get<int>(),
        level[JsonKeys::Factories][i].at(JsonKeys::Y).get<int>());

        lev.addFactory(spawn.spawnFactoryRobot(pos));
    }
}