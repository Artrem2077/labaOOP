#ifndef RENDERERUTILS_H
#define RENDERERUTILS_H

#include "Unit.h"
#include "RobotFactory.h"
#include "Position.h"
#include "StatusType.h"
#include <vector>
#include <memory>
#include <string>

class EntityUtils{
public:
    Unit* findRobot(const std::vector<std::unique_ptr<Unit>>& robots, Position pos);
    RobotFactory* findFactory(const std::vector<std::unique_ptr<RobotFactory>>& factories, Position pos);

    std::string getStatusIcon(StatusType type) const;
};

#endif