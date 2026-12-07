#ifndef COMMAND_H
#define COMMAND_H

enum class Command {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    Quit,
    EndTurn,
    Invalid,
    UseHeal,
    UseTeleport,
    UseHitAround,
    UseRangedHit,
    SwapRenderMode,
    UseItem,
    SaveGame,
    LoadGame
};

#endif