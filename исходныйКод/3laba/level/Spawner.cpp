#include "Spawner.h"
#include "GameConfig.h"
#include "Robot.h"

std::unique_ptr<Unit> Spawner::spawnRobot(Team team, Position pos, int rank){

    std::unique_ptr<Robot> body = std::make_unique<Robot>(GameConfig::BaseHpNPC,
        GameConfig::BaseHpNPC,
        GameConfig::BaseEnergeNPC,
        GameConfig::BaseEnergeNPC,
        GameConfig::BaseSpedPointNPC,
        GameConfig::BaseSpedPointNPC,
        GameConfig::BaseAttackNPC, 0,
        rank, GameConfig::BaseVision);
    
    std::unique_ptr<Unit> robot = std::make_unique<Unit>(team, pos, std::move(body));
    robot->getAbilities().add(ability_factory_.createRandomEnemyAbility());
    return robot;
}

std::unique_ptr<RobotFactory> Spawner::spawnFactoryRobot(Position top_left){
    return (std::make_unique<RobotFactory>(top_left, GameConfig::FactoryHp, GameConfig::FactorySpawnPeriod));
}

std::unique_ptr<Unit> Spawner::spawnPlayer(Position pos, int rank){
    
    std::unique_ptr<Robot> body = std::make_unique<Robot>(GameConfig::BaseHpPlayer,
        GameConfig::BaseHpPlayer,
        GameConfig::BaseEnergePlayer,
        GameConfig::BaseEnergePlayer,
        GameConfig::BaseSpedPointPlayer,
        GameConfig::BaseSpedPointPlayer,
        GameConfig::BaseAttackPlayer, 0,
        rank, GameConfig::BaseVision);
    
    return std::make_unique<Unit>(Team::Player ,pos, std::move(body));

}


std::unique_ptr<Unit> Spawner::spawnFromData(UnitData& data){
    std::unique_ptr<Robot> body = std::make_unique<Robot>(data.Hp, data.maxHp,
    data.Eng,data.maxEng,data.Sped,data.maxSped,data.Atack, 0, 1,data.Visiom);
    
    body->getExperience().setState(data.Exp,data.Rank);
    
    std::unique_ptr<Unit> robot = std::make_unique<Unit>(data.team, data.pos, std::move(body));

    for(int i = 0; i < data.ability.size();i++){
        std::unique_ptr<Ability> abilit = ability_factory_.create(data.ability[i].type);
        for(int lvl = 1; lvl < data.ability[i].level; lvl++){
            abilit->upgrade();
        }
        robot->getAbilities().add(std::move(abilit));
    }

    for(int i = 0; i < data.status.size();i++){
        std::unique_ptr<Status> status = status_factory_.createFromData(data.status[i]);
        robot->getStatuses().add(std::move(status));
    }

    for(int i = 0; i < data.items.size();i++){
        for(int j = 0; j < data.items[i].count;j++){
            robot->getInventory().add(item_factory_.create(data.items[i].type));
        }
    }

    return robot;
}

std::unique_ptr<RobotFactory> Spawner::spawnFactoryFromData(FactoryData& data){
    std::unique_ptr<RobotFactory> factor = std::make_unique<RobotFactory>(data.topLeft, data.hp, data.period);
    factor->setCountPeriod(data.ticks);
    return factor;
}