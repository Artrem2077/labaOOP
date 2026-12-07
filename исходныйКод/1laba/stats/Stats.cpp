#include "Stats.h"
#include "StatsConfig.h"

Stats::Stats(int current_health, int max_health,
    int current_energy, int max_energy,
    int current_speed,  int max_speed,
    int attack, int vision):
        health_(current_health, max_health),
        energy_(current_energy, max_energy),
        speed_(current_speed, max_speed),
        attack_(attack,attack), vision_(vision,vision){}

void Stats::rankUp(){
    health_.increaseMax(StatsConfig::HealthPerRank);
    energy_.increaseMax(StatsConfig::EnergyPerRank);
    speed_.increaseMaxAndValue(StatsConfig::SpeedPerRank);
    attack_.increaseMaxAndValue(StatsConfig::AttackPerRank);
}