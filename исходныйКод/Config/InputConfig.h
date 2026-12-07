#ifndef INPUTCONFIG_H
#define INPUTCONFIG_H

#include <string>
#include <sstream>

namespace InputConfig {
    // команды управления
    constexpr const char* CmdMoveUp = "w";
    constexpr const char* CmdMoveLeft = "a";
    constexpr const char* CmdMoveDown = "s";
    constexpr const char* CmdMoveRight = "d";

    constexpr const char* CmdQuit = "q";
    constexpr const char* CmdEndTurn = "e";
    constexpr const char* CmdSwapRender = "srm";

    constexpr const char* CmdHeal = "heal";
    constexpr const char* CmdHitAround = "aoe";
    constexpr const char* CmdUseItem = "use";
    constexpr const char* CmdTeleport = "tp";
    constexpr const char* CmdRangedHit = "range";
    constexpr const char* CmdSave = "save";
    constexpr const char* CmdLoad = "load";
}

#endif