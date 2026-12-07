#include "FileRenderer.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include "JsonKeys.h"

FileRenderer::FileRenderer(const std::string& configPath) 
    : ConsoleBaseRenderer(loadStyle(configPath)) {}

RenderStyle FileRenderer::loadStyle(const std::string& configPath){
    RenderStyle style;
    std::ifstream f(configPath);

    if (!f)return style;
    try {
        nlohmann::json j;
        f >> j;
            
        if (j.contains(JsonKeys::Player)) style.player = j[JsonKeys::Player];
        if (j.contains(JsonKeys::Enemy)) style.enemy = j[JsonKeys::Enemy];
        if (j.contains(JsonKeys::Friend)) style.friend_ = j[JsonKeys::Friend];
        if (j.contains(JsonKeys::FactoriesIcon)) style.factory = j[JsonKeys::FactoriesIcon];
        if (j.contains(JsonKeys::Impassable)) style.impassable = j[JsonKeys::Impassable];
        if (j.contains(JsonKeys::voidIcon)) style.voidIcon  = j[JsonKeys::voidIcon];
        if (j.contains(JsonKeys::invisibleIcon)) style.invisible = j[JsonKeys::invisibleIcon];
        
        if (j.contains(JsonKeys::colorEnemyIcon)) style.color_enemy = j[JsonKeys::colorEnemyIcon];
        if (j.contains(JsonKeys::colorImpassableIcon)) style.color_impassable = j[JsonKeys::colorImpassableIcon];
        if (j.contains(JsonKeys::colorStatusIcon)) style.color_status = j[JsonKeys::colorStatusIcon];
    }catch (const std::exception&){
        return style;
    }
    return style;
}