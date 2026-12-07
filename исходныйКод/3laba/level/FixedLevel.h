#ifndef FIXEDLEVEL_H
#define FIXEDLEVEL_H

#include "LevelProvider.h"
#include "Level.h"
#include "json.hpp" 
#include <vector>
#include <string>

class FixedLevel : public LevelProvider{
    std::vector<std::string> level_jsons_;
public:
    FixedLevel(const std::string& path);

    int getLevelCount() {return level_jsons_.size();}
    Level getLevel(int idx, int rankBonus = 0);
private:
    Level parseLevel(std::string& str,int rankBonus);
    void parseImpassable(GameBoard& board, const nlohmann::json& level);
    void parseStatuses(GameBoard& board, const nlohmann::json& level);
    void parseCosts(GameBoard& board, const nlohmann::json& level);
    void parsePlayer(Level& lev, const nlohmann::json& level);
    void parseUnits(Level& lev, const nlohmann::json& level,int rankBonus);
    void parseFactories(Level& lev, const nlohmann::json& level);
};

#endif