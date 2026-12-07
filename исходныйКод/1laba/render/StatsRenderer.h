#ifndef STATSRENDERER_H
#define STATSRENDERER_H

#include "Unit.h"
#include "AbilityRender.h"
#include "EntityUtils.h"
#include <vector>
#include <string>
#include "DifficultySettings.h"

class StatsRenderer {
    AbilityRender render_abilit_;
    EntityUtils untils;
public:
    std::vector<std::string> getStatsLines(const Unit& player,const DifficultySettings& difficulty);

private:
    std::string getStatusesString(const Unit* player) const;
    void createStatsLine(const Unit& player, std::vector<std::string>& lines) const;
    void createAbilitiesLine(const Unit& player, std::vector<std::string>& lines) const;
    void createStatusesLine(const Unit& player, std::vector<std::string>& lines) const;
    void createInventoryLine(const Unit& player, std::vector<std::string>& lines) const;
    void createModifiersLine(const DifficultySettings& difficulty, std::vector<std::string>& lines) const;
    std::string getModifierName(const DifficultyModifier mod) const;
};

#endif