#ifndef GAMECONFIG_H
#define GAMECONFIG_H

namespace GameConfig {

    constexpr int AttemptSpawnFactori = 50;

    // настройки генерации мира
    constexpr int EnemyCount = 5;
    constexpr int FrendCount  = 2;
    constexpr int FactoryCount = 2;
    constexpr int MaxEnemyLevel = 3;

    // Игрок
    constexpr int BaseHpPlayer = 100;
    constexpr int BaseEnergePlayer = 50;
    constexpr int BaseSpedPointPlayer = 20;
    constexpr int BaseAttackPlayer = 25;
    constexpr int BaseRankPlayer = 1;
    constexpr int BaseVision = 30;

    // NPC
    constexpr int BaseHpNPC = 80;
    constexpr int BaseEnergeNPC = 40;
    constexpr int BaseSpedPointNPC = 10;
    constexpr int BaseAttackNPC = 20;

    // настройки фабрики
    constexpr int FactoryHp = 200;
    constexpr int FactorySpawnPeriod = 5;

    // настройки ходов
    constexpr int EnergyRestore = 10;
    constexpr int AttemptMovRobot = 4;
    constexpr int TimeStopMilliSec = 500;

}

#endif