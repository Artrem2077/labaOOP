#include "EntityUtils.h"
#include "RenderConfig.h"

Unit* EntityUtils::findRobot(const std::vector<std::unique_ptr<Unit>>& robots,
Position pos){
    for(int i = 0; i < robots.size(); i++){
        if(robots[i]->getPosition() == pos && !robots[i]->isDead()){
            return robots[i].get();
        }
    }
    return nullptr;
}

RobotFactory* EntityUtils::findFactory(const std::vector<std::unique_ptr<RobotFactory>>& factories,
Position pos){
    for(int i = 0; i < factories.size(); i++){
        if(factories[i]->bussi(pos) && !factories[i]->isDead()){
            return factories[i].get();
        }
    }
    return nullptr;
}

std::string EntityUtils::getStatusIcon(StatusType type) const {
    switch (type) {
        case StatusType::Slow:
            return RenderConfig::SlowIcon;
        case StatusType::Overload:
            return RenderConfig::OverloadIcon;
        case StatusType::Burning:
            return RenderConfig::BurningIcon;
        case StatusType::Shield:
            return RenderConfig::ShieldIcon;
        case StatusType::AttackUp:
            return RenderConfig::AttackUpIcon;
        case StatusType::ItemDrop:
            return RenderConfig::ItemDropIcon;
    }
    return "";
}