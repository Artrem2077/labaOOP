#ifndef RENDERCONFIG_H
#define RENDERCONFIG_H

namespace RenderConfig {
    // иконки сущностей и клектое
    constexpr const char* invisibleIcon = "????";
    constexpr const char* inPassableIcon = "####";
    constexpr const char* voidIcon = "    ";
    
    constexpr const char* PlayerIcon = " 🤖 ";
    constexpr const char* EnemyIcon = " 🤐 ";
    constexpr const char* FrendIcon = " 🤠 ";
    constexpr const char* FactoryIcon = " 🏭 ";

    // иконки статусов
    constexpr const char* BurningIcon = "🔥";
    constexpr const char* SlowIcon = "🦶";
    constexpr const char* OverloadIcon = "⚡";
    constexpr const char* ShieldIcon = "🛡 ";
    constexpr const char* AttackUpIcon = "💪";
    constexpr const char* ItemDropIcon = "🎁";

    // цвета
    constexpr const char* ColorReset = "\033[0m";
    constexpr const char* ColorEnemyHighlight = "\033[41m\033[30m";
    constexpr const char* ColorImpassableHighlight = "\033[43m\033[30m";
    constexpr const char* ColorStatusHighlight = "\033[46m\033[30m";

    // текст и заголовки интерфейса
    constexpr const char* HeaderStats = "=====Stats=====";
    constexpr const char* HeaderAbilities = "=====Abilities=====";
    constexpr const char* HeaderStatuses = "=====Statuses=====";
    constexpr const char* HeaderInventory = "=====Inventory=====";

    // названия спосбностей
    constexpr const char* AbilityNameHeal = "Лечение";
    constexpr const char* AbilityNameHitAround = "Удар вокруг";
    constexpr const char* AbilityNameRangedHit = "Дальний удар";
    constexpr const char* AbilityNameTeleport = "Телепортация";
}

#endif