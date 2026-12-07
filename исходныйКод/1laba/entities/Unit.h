#ifndef UNIT_H
#define UNIT_H

#include "Robot.h"
#include "RobotAbilities.h"
#include "UnitStatuses.h"
#include "Position.h"
#include "Team.h"
#include "Inventory.h"

#include <memory>

class Unit{

    Position position_;
    Team team_;
    std::unique_ptr<Robot> body_;
    RobotAbilities abilities_;
    UnitStatuses statuses_;
    Inventory inventory_;
public:
    Unit(Team team, Position position, std::unique_ptr<Robot> body);

    Position getPosition() const { return position_; }
    void setPosition(Position pos) { position_ = pos; }

    Team getTeam() const { return team_;}
    bool isEnemy() const { return team_ == Team::Enemy;}
    bool isPlayer() const { return team_ == Team::Player;}
    bool ChekTeam(const Unit& other) const { return team_ == other.team_;}

    bool isDead() const { return body_->isDead(); }

    Robot& getBody() { return *body_; }
    const Robot& getBody() const { return *body_; }

    RobotAbilities& getAbilities() { return abilities_; }
    const RobotAbilities& getAbilities() const { return abilities_; }

    UnitStatuses& getStatuses() { return statuses_;}
    const UnitStatuses& getStatuses() const { return statuses_;}

    Inventory& getInventory() {return inventory_;}
    const Inventory& getInventory() const {return inventory_;}

    bool takeDamage(int amount);
    int getAttack() const;
    
    void interaction(Unit& other);
};


#endif