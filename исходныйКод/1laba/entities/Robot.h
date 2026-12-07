#ifndef ROBOT_H
#define ROBOT_H

#include "Stats.h"
#include "Experience.h"
#include "MovementPoints.h"
#include "RobotConfig.h"

class Robot{
    
    Stats stats_;
    Experience experience_;
    MovementPoints movement_points_;
    int saves_runk_up_ = experience_.getRank() - 1;

public:
    Robot(int current_health, int max_health,
    int current_energy, int max_energy, int current_speed,
    int max_speed, int attack, int experience, int rank, int vision);

    void gainEXP(int EXP);
    
    int getDrop() {return RobotConfig::gainedXP * experience_.getRank();}

    int getCostInteract() const{ return RobotConfig::costInteract;}
    bool tryPayInteractionCost();

    Stats& getStats() {return stats_;}
    const Stats& getStats() const {return stats_;}
    
    Experience& getExperience() {return experience_;}
    const Experience& getExperience() const {return experience_;}
    int getInteractionHeal() const { return RobotConfig::healValue * experience_.getRank(); }
    
    MovementPoints& getMovementPoints() {return movement_points_;}
    const MovementPoints& getMovementPoints() const {return movement_points_;}

    bool isDead() const;
    bool takeDamage(int amount);
    int heal(int amount);
    void energized(int amount);
    int getAttack() const; 
    
    bool spendEnergy(int amount);

    int UsingSaveRankUps();
    bool hasSaveRankUp() const { return saves_runk_up_ > 0; }
};

#endif