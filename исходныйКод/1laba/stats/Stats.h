#ifndef STATS_H
#define STATS_H

#include "Health.h"
#include "Energy.h"
#include "Speed.h"
#include "Attack.h"
#include "Vision.h"

class Stats{
private:
    Health health_;
    Energy energy_;
    Speed speed_;
    Attack attack_;
    Vision vision_;
public:
    Stats(int current_health, int max_health,
    int current_energy, int max_energy,
    int current_speed,  int max_speed,
    int attack, int vision);

    void rankUp();

    Health& getHealth() {return health_;}
    Energy& getEnergy() {return energy_;}
    Speed& getSpeed() {return speed_;}
    Attack& getAttack() {return attack_;}
    Vision& getVision() {return vision_;}
    
    const Health& getHealth() const {return health_;}
    const Energy& getEnergy() const {return energy_;}
    const Speed& getSpeed() const {return speed_;}
    const Attack& getAttack() const {return attack_;}
    const Vision& getVision() const {return vision_;}
};

#endif