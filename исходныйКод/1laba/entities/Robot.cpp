#include "Robot.h"

Robot::Robot(int current_health,
    int max_health, int current_energy, int max_energy,
    int current_speed, int max_speed, int attack, int experience,
    int rank, int vision): movement_points_(current_speed),
    stats_(current_health, max_health, current_energy,
        max_energy, current_speed, max_speed, attack, vision),
    experience_(experience, rank){

        for(int i = 1;i < rank;i++){
            stats_.rankUp();
        }
        if(current_health == max_health){
            stats_.getHealth().restore(stats_.getHealth().getMaxValue());
        }
        if(current_energy ==max_energy){
            stats_.getEnergy().restore(stats_.getEnergy().getMaxValue());
        }
        movement_points_.reset(stats_.getSpeed().getValue());
    }


void Robot::gainEXP(int EXP){
    experience_.addXp(EXP);
    while (experience_.ReadyRankUp())
    {
        experience_.rankUp();
        stats_.rankUp();
        saves_runk_up_++;
    }
    
}

bool Robot::isDead() const{
    return stats_.getHealth().getValue() == 0;
}

bool Robot::tryPayInteractionCost(){
    if(!movement_points_.hasEnough(RobotConfig::costInteract)) return false;
    movement_points_.spend(RobotConfig::costInteract);
    return true;
}

bool Robot::takeDamage(int amount) {
    bool was_alive = !isDead();
    stats_.getHealth().damage(amount);
    return was_alive && isDead();
}

int Robot::heal(int amount) {
    int max_value = stats_.getHealth().getMaxValue();
    int current   = stats_.getHealth().getValue();
    int overflow  = current + amount - max_value;
    if (overflow < 0) overflow = 0;

    stats_.getHealth().restore(amount);
    return overflow;
}

void Robot::energized(int amount){
    stats_.getEnergy().restore(amount);
}
int Robot::getAttack() const {
    return stats_.getAttack().getValue();
}

bool Robot::spendEnergy(int amount) {
    if (stats_.getEnergy().getValue() < amount) return false;
    stats_.getEnergy().damage(amount);
    return true;
}

int Robot::UsingSaveRankUps(){
    int n = saves_runk_up_;
    saves_runk_up_ = 0;
    return n;
}