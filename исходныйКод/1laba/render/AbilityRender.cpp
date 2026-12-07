#include "AbilityRender.h"
#include "Ability.h"
#include "RenderConfig.h"

std::string AbilityRender::name(AbilityType type) const {
    switch (type) {
        case AbilityType::Heal:
            return RenderConfig::AbilityNameHeal;
        case AbilityType::HitAround:
            return RenderConfig::AbilityNameHitAround;
        case AbilityType::RangedHit:
            return RenderConfig::AbilityNameRangedHit;
        case AbilityType::Teleport:
            return RenderConfig::AbilityNameTeleport;
    }
    return "?";
}

std::string AbilityRender::summary(const Ability* a) const{
    if (a == nullptr) return "?";
    return name(a->getTypeAbility()) + " (ур. " + std::to_string(a->getLevel()) + ")"
    + " [" + std::to_string(a->getEnergyCost()) + "]";
}
