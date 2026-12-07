#ifndef LEVELBUILDER_H
#define LEVELBUILDER_H

#include "level.h"
#include "GameBoard.h"
#include "Spawner.h"

class LevelBuilder{
    Spawner spawner_;
public:
    Level build(int weigh, int height, int enemyCount,int frendCount, int enemyRankMin,
        int enemyRankMax, int factoryCount,int statusDensityMod = 0);

    Level buildByIndex(int index,int rankBonus = 0);
    
private:
    void placePlayer(Level& level);
    void placeRobot(Level& level, int count, int rankMin,int rankMax,Team team);
    void placeFactories(Level& level, int count);

    Position randomPosition(Level& level);
    Position randomFactoryPosition(Level& level);

    bool checkPerimeter(Position top_left, int heigh, int weigh, Level& level);
};

#endif