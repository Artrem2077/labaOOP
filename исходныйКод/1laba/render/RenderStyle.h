#ifndef RENDERSTYLE_H
#define RENDERSTYLE_H

#include <string>
#include "RenderConfig.h"

struct RenderStyle {
    std::string player = RenderConfig::PlayerIcon;
    std::string enemy = RenderConfig::EnemyIcon;
    std::string friend_ = RenderConfig::FrendIcon;
    std::string factory = RenderConfig::FactoryIcon;
    std::string impassable = RenderConfig::inPassableIcon;
    std::string voidIcon = RenderConfig::voidIcon;
    std::string invisible = RenderConfig::invisibleIcon;
    
    std::string color_enemy = RenderConfig::ColorEnemyHighlight;
    std::string color_impassable = RenderConfig::ColorImpassableHighlight;
    std::string color_status = RenderConfig::ColorStatusHighlight;
    std::string color_reset = RenderConfig::ColorReset;
};

#endif