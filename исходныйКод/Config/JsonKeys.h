#ifndef JSONKEYS_H
#define JSONKEYS_H

namespace JsonKeys{
    constexpr const char* Type = "type";
    constexpr const char* Pos = "pos";
    constexpr const char* X = "x";
    constexpr const char* Y = "y";
    constexpr const char* Count = "count";
    constexpr const char* Param1 = "param1";
    constexpr const char* Param2 = "param2";
    constexpr const char* LevelField = "level";

    constexpr const char* Levels = "levels";
    constexpr const char* LevelIndex = "levelIndex";
    constexpr const char* Level = "level";
    constexpr const char* Difficulty = "difficulty";
    constexpr const char* Modifiers = "modifiers";

    constexpr const char* Width = "width";
    constexpr const char* Height = "height";
    constexpr const char* Cells = "cells";
    constexpr const char* Player = "player";
    constexpr const char* Enemies = "enemies";
    constexpr const char* Factories = "factories";
    constexpr const char* FactoriesIcon = "factory";

    constexpr const char* Impassable = "impassable";
    constexpr const char* StatusCells = "statusCells";
    constexpr const char* CellCosts = "cellCosts";
    constexpr const char* Cost = "cost";
    constexpr const char* PlayerStart = "playerStart";
    constexpr const char* Units = "units";

    constexpr const char* MoveCost = "moveCost";
    constexpr const char* Visible = "visible";
    constexpr const char* Known = "known";
    constexpr const char* CellPassable = "Passable";
    constexpr const char* CellImpassable = "Impassable";

    constexpr const char* Team = "team";
    constexpr const char* TeamEnemy = "Enemy";
    constexpr const char* TeamPlayer = "Player";
    constexpr const char* Enemy = "enemy";
    constexpr const char* Friend = "friend";
    
    constexpr const char* Hp = "hp";
    constexpr const char* MaxHp = "maxHp";
    constexpr const char* Energy = "energy";
    constexpr const char* MaxEnergy = "maxEnergy";
    constexpr const char* Speed = "speed";
    constexpr const char* MaxSpeed = "maxSpeed";
    constexpr const char* Attack = "attack";
    constexpr const char* Vision = "vision";
    constexpr const char* Exp = "exp";
    constexpr const char* Rank = "rank";
    constexpr const char* Abilities = "abilities";
    constexpr const char* Statuses = "statuses";
    constexpr const char* Inventory = "inventory";

    constexpr const char* Period = "period";
    constexpr const char* Ticks = "ticks";

    constexpr const char* Slow = "Slow";
    constexpr const char* Overload = "Overload";
    constexpr const char* Burning = "Burning";
    constexpr const char* Shield = "Shield";
    constexpr const char* AttackUp = "AttackUp";
    constexpr const char* ItemDrop = "ItemDrop";

    constexpr const char* AbHeal = "Heal";
    constexpr const char* AbHitAround = "HitAround";
    constexpr const char* AbRangedHit = "RangedHit";
    constexpr const char* AbTeleport = "Teleport";

    constexpr const char* ItHealth = "HealthPotion";
    constexpr const char* ItEnergy = "EnergyPotion";
    constexpr const char* ItAttack = "AttackPotion";

    constexpr const char* DiffEasy = "Easy";
    constexpr const char* DiffNormal = "Normal";
    constexpr const char* DiffHard = "Hard";

    constexpr const char* ModOneAbility = "OneAbilityPerTurn";
    constexpr const char* ModRandomStat = "RandomStatusEachTurn";
    constexpr const char* ModKeepStats = "KeepStatusesBetweenLevels";
    constexpr const char* ModNoUpgrade = "NoAbilityUpgrade";

    constexpr const char* voidIcon = "voidIcon";
    constexpr const char* invisibleIcon = "invisible";
    constexpr const char* colorEnemyIcon = "color_enemy";
    constexpr const char* colorImpassableIcon = "color_impassable";
    constexpr const char* colorStatusIcon = "color_status";

    constexpr const char* CmdMoveUp = "move_up";
    constexpr const char* CmdMoveDown = "move_down";
    constexpr const char* CmdMoveLeft = "move_left";
    constexpr const char* CmdMoveRight = "move_right";
    constexpr const char* CmdQuit = "quit";
    constexpr const char* CmdEndTurn = "end_turn";
    constexpr const char* CmdHeal = "heal";
    constexpr const char* CmdHitAround = "hit_around";
    constexpr const char* CmdTeleport = "teleport";
    constexpr const char* CmdRangedHit = "ranged_hit";
    constexpr const char* CmdSwapRender = "swap_render";
    constexpr const char* CmdUseItem = "use_item";
    constexpr const char* CmdSave = "save";
    constexpr const char* CmdLoad = "load";
}
#endif