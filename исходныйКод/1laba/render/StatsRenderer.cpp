#include "StatsRenderer.h"
#include "RenderConfig.h"

std::vector<std::string> StatsRenderer::getStatsLines(const Unit& player,const DifficultySettings& difficulty){
    std::vector<std::string> lines;

    createStatsLine(player,lines);

    lines.push_back("");
    createAbilitiesLine(player,lines);

    lines.push_back("");
    createStatusesLine(player,lines);

    lines.push_back("");
    createInventoryLine(player,lines);

    lines.push_back("");
    createModifiersLine(difficulty, lines);

    return lines;
}

std::string StatsRenderer::getStatusesString(const Unit* player) const{
    if (!player) return "";
    std::string res = "";
    auto& str = player->getStatuses().getAll();
    for(int i = 0; i < str.size();i++){
        std::string icon = untils.getStatusIcon(str[i]->getType());
        res+= str[i]->getInfoString(icon)+" ";
    }
    return res;
}

void StatsRenderer::createStatsLine(const Unit& player, std::vector<std::string>& lines) const{
    lines.push_back(RenderConfig::HeaderStats);

    lines.push_back("Hp  " + std::to_string(player.getBody().getStats().getHealth().getValue()) + "/" +
    std::to_string(player.getBody().getStats().getHealth().getMaxValue()));

    lines.push_back("Energ  " + std::to_string(player.getBody().getStats().getEnergy().getValue()) + "/" +
    std::to_string(player.getBody().getStats().getEnergy().getMaxValue()));

    lines.push_back("Atk  " + std::to_string(player.getAttack()));

    lines.push_back("Rank  " +  std::to_string(player.getBody().getExperience().getRank()));

    lines.push_back("Mov Point " + std::to_string(player.getBody().getMovementPoints().getValue()));
}

void StatsRenderer::createAbilitiesLine(const Unit& player, std::vector<std::string>& lines) const{
    lines.push_back(RenderConfig::HeaderAbilities);

    const RobotAbilities& ab = player.getAbilities();

    if (!ab.empty()){
        for(int i = 0; i < ab.size();i++){
            lines.push_back(std::to_string(i + 1) + ". " + render_abilit_.summary(ab.get(i)));
        }
    }
}

void StatsRenderer::createStatusesLine(const Unit& player, std::vector<std::string>& lines) const{
    std::string player_stat = getStatusesString(&player);
    if (!player_stat.empty()) {
        lines.push_back("");
        lines.push_back(RenderConfig::HeaderStatuses);
        lines.push_back("  " + player_stat);
    }
}

void StatsRenderer::createInventoryLine(const Unit& player, std::vector<std::string>& lines) const{
    lines.push_back(RenderConfig::HeaderInventory);

    const Inventory& invet = player.getInventory();

    if(!invet.empty()){
        for(int i =0;i<invet.size();i++){
            std::string line = "[" + std::to_string(i+1) + "]";
            line +=invet.getItem(i)->getName();
            line += " " + std::to_string(invet.getCount(i));
            lines.push_back(line);
        }
    }
}

void StatsRenderer::createModifiersLine(const DifficultySettings& difficulty, std::vector<std::string>& lines) const {
    std::vector<DifficultyModifier> mods = difficulty.getDifficultyModifier();
    if (mods.empty()) return;

    lines.push_back("=====Modifiers=====");
    for (auto mod : mods) {
        lines.push_back("- " + getModifierName(mod));
    }
}

std::string StatsRenderer::getModifierName(const DifficultyModifier mod) const {
    switch (mod) {
        case DifficultyModifier::OneAbilityPerTurn: return "1 ability/turn";
        case DifficultyModifier::RandomStatusEachTurn: return "Random status";
        case DifficultyModifier::KeepStatusesBetweenLevels: return "Keep statuses";
        case DifficultyModifier::NoAbilityUpgrade: return "No upgrades";
        default: return "Unknown";
    }
}