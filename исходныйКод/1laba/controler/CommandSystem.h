#ifndef COMMANDSYSTEM_H
#define COMMANDSYSTEM_H

#include "Command.h"
#include "Position.h"
#include "AbilityType.h"

class CommandSystem{
public:
    bool commandToDirection(Command cmd, Position& outDirection);
    bool isMoveCommand(Command cmd);
    bool isAbilityCommand(Command cmd);

    AbilityType commandToAbilityType(Command cmd);

};



#endif