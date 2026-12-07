#include "CommandSystem.h"

bool CommandSystem::commandToDirection(Command comand, Position& direction){
    switch(comand){
        case Command::MoveUp:
            direction = {0, -1};
            return true;
        case Command::MoveDown:
            direction = {0, 1};
            return true;
        case Command::MoveLeft:
            direction = {-1, 0};
            return true;
        case Command::MoveRight:
            direction = {1, 0};
            return true;
        default:
        return false;
    }
}

bool CommandSystem::isMoveCommand(Command cmd){
    return cmd == Command::MoveUp   || cmd == Command::MoveDown ||
    cmd == Command::MoveLeft || cmd == Command::MoveRight;
}

bool CommandSystem::isAbilityCommand(Command cmd){
    return cmd == Command::UseHeal   || cmd == Command::UseHitAround ||
    cmd == Command::UseTeleport || cmd == Command::UseRangedHit;
}

AbilityType CommandSystem::commandToAbilityType(Command cmd){
    switch (cmd) {
        case Command::UseHeal:
            return AbilityType::Heal;
        case Command::UseHitAround:
            return AbilityType::HitAround;
        case Command::UseTeleport:
            return AbilityType::Teleport;
        case Command::UseRangedHit:
            return AbilityType::RangedHit;
    }

    return AbilityType::Heal;
}