#ifndef ABILITYCONFIG_H
#define ABILITYCONFIG_H

namespace AbilityConfig {
    // Heal
    constexpr int HealBaseValue = 30;
    constexpr int HealLevelUp = 10;
    constexpr int HealEnergyCost = 20;

    // HitAround
    constexpr int HitAroundRadius = 1;
    constexpr int HitAroundEnergyCost = 15;

    // RangedHit
    constexpr int RangedHitRadius = 3;
    constexpr int RangedHitBaseDamageBonus = 0;
    constexpr int RangedHitDamageLevelUp = 5;
    constexpr int RangedHitEnergyCost = 15;

    // Teleport
    constexpr int TeleportRadius = 5;
    constexpr int TeleportEnergyCost = 40;
    constexpr int TeleportDiscountLevelUpCost = 5;
    constexpr int TeleportMinCost = 1;
}

#endif