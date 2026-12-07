#include "LevelBuilder.h"
#include "GameConfig.h"
#include "EntityUtils.h"
#include "LevelConfig.h"
#include "GameConfig.h"
#include <algorithm>
#include "Cell_and_board_config.h"

Level LevelBuilder::build(int weigh, int height, int enemyCount,int frendCount,
    int enemyRankMin,int enemyRankMax, int factoryCount,int statusDensityMod){

    GameBoard board(weigh,height);
    board.generate(statusDensityMod);
    Level level(board);

    placePlayer(level);
    placeRobot(level,enemyCount,enemyRankMin,enemyRankMax,Team::Enemy);
    placeRobot(level,frendCount,enemyRankMin,enemyRankMax,Team::Player);
    placeFactories(level,factoryCount);

    return level;
}

Level LevelBuilder::buildByIndex(int index,int rankBonus){
    int width  = std::min(LevelConfig::BaseWidth  + index * LevelConfig::ModificatWidth,
        Cell_and_board_config::MaxSize);
    int height = std::min(LevelConfig::BaseHeight + index * LevelConfig::ModificatHeight,
        Cell_and_board_config::MaxSize);

    int enemyCount = GameConfig::EnemyCount+index*LevelConfig::ModificatEnemyCount;
    int friendCount = GameConfig::FrendCount - index*LevelConfig::ModificatFrendCount;
    if (friendCount <0) friendCount =0;
    int maxRank = GameConfig::BaseRankPlayer +index*LevelConfig::ModificatRank + rankBonus;
    if (maxRank < 1) maxRank = 1;
    int minRank = maxRank- LevelConfig::EnemyRankSpread;
    if (minRank < 1) minRank = 1;

    int factoryCount = GameConfig::FactoryCount + index*LevelConfig::ModificatFactoryCount;

    int statusMod = std::min(Cell_and_board_config::BaseStatusDensity + index * Cell_and_board_config::StatusDensityStep,
        Cell_and_board_config::MaxStatusDensity);

    return build(width, height, enemyCount, friendCount,minRank ,maxRank, factoryCount,statusMod);
}


Position LevelBuilder::randomPosition(Level& level){
    GameBoard& board = level.getGameBoard();
    while (true)
    {
        int x = rand() % board.getWidth();
        int y = rand() % board.getHeight();
        Position pos(x,y);
        if(level.checkCellBaseParametr(pos)){
            return pos;
        }
    }    
}

Position LevelBuilder::randomFactoryPosition(Level& level){
    for(int attempt = 0; attempt < GameConfig::AttemptSpawnFactori; attempt++){
        Position check_top_left = randomPosition(level);
        RobotFactory  getSize(check_top_left);
        int height = getSize.getHeigh();
        int weight = getSize.getWeight();
        bool check = checkPerimeter(check_top_left, height, weight,level);
        if(!check) continue;

        return check_top_left;
    }
    return Position(-1,-1);
}

bool LevelBuilder::checkPerimeter(Position top_left, int heigh, int weigh, Level& level){
    bool check = true;
    for(int dy = 0; dy < heigh && check; dy++){
        for(int dx = 0; dx < weigh; dx++){
            Position target(top_left.getX() + dx, top_left.getY() + dy);
            if(!level.checkCellBaseParametr(target)){
                check = false;
                break;
            }
        }
    }
    return check;
}


void LevelBuilder::placePlayer(Level& level){
    level.setPlayer(spawner_.spawnPlayer(randomPosition(level),GameConfig::BaseRankPlayer));
}

void LevelBuilder::placeRobot(Level& level, int count, int rankMin,int rankMax,Team team){
    for (int i = 0; i < count; ++i) {
        int rank = rand() % (rankMax - rankMin + 1) + rankMin;
        level.addUnit(spawner_.spawnRobot(team,randomPosition(level), rank));
    }
}

void LevelBuilder::placeFactories(Level& level, int count){
    for (int i = 0; i < count; ++i) {
        Position pos = randomFactoryPosition(level);
        if (pos.getX() == -1) continue;

        level.addFactory(spawner_.spawnFactoryRobot(pos));
    }
}