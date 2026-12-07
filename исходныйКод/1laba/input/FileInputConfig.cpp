#include "FileInputConfig.h"
#include "InputConfig.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include "json.hpp"
#include "JsonKeys.h"

FileInputConfig::FileInputConfig() {
    initNameToCmd();
    setDefaults();
}
FileInputConfig::FileInputConfig(const std::string& path):
    FileInputConfig(){
    loadFromFile(path);
}

void FileInputConfig::initNameToCmd() {
    nameToCmd_ = {
        {JsonKeys::CmdMoveUp, Command::MoveUp},
        {JsonKeys::CmdMoveDown, Command::MoveDown},
        {JsonKeys::CmdMoveLeft, Command::MoveLeft},
        {JsonKeys::CmdMoveRight, Command::MoveRight},
        {JsonKeys::CmdQuit, Command::Quit},
        {JsonKeys::CmdEndTurn, Command::EndTurn},
        {JsonKeys::CmdHeal, Command::UseHeal},
        {JsonKeys::CmdHitAround, Command::UseHitAround},
        {JsonKeys::CmdTeleport, Command::UseTeleport},
        {JsonKeys::CmdRangedHit, Command::UseRangedHit},
        {JsonKeys::CmdSwapRender, Command::SwapRenderMode},
        {JsonKeys::CmdUseItem, Command::UseItem},
        {JsonKeys::CmdSave, Command::SaveGame},
        {JsonKeys::CmdLoad, Command::LoadGame},
    };
}

void FileInputConfig::setDefaults() {
    bindings_ = {
        {Command::MoveUp, InputConfig::CmdMoveUp},
        {Command::MoveDown, InputConfig::CmdMoveDown},
        {Command::MoveLeft, InputConfig::CmdMoveLeft},
        {Command::MoveRight, InputConfig::CmdMoveRight},
        {Command::Quit, InputConfig::CmdQuit},
        {Command::EndTurn, InputConfig::CmdEndTurn},
        {Command::UseHeal, InputConfig::CmdHeal},
        {Command::UseHitAround, InputConfig::CmdHitAround},
        {Command::UseTeleport, InputConfig::CmdTeleport},
        {Command::UseRangedHit, InputConfig::CmdRangedHit},
        {Command::SwapRenderMode, InputConfig::CmdSwapRender},
        {Command::UseItem, InputConfig::CmdUseItem},
        {Command::SaveGame, InputConfig::CmdSave},
        {Command::LoadGame, InputConfig::CmdLoad},
    };
}

bool FileInputConfig::loadFromFile(const std::string& path){
    std::ifstream f(path);
    if (!f) {
        return false;
    }

    try{
        nlohmann::json j;
        f>>j;
        std::map<Command, std::string> parsed;
        std::set<std::string> usedKeys;

        for (auto& el : j.items()) {
            std::string name = el.key();
            std::string key = el.value();

            auto it = nameToCmd_.find(name);
            if (it == nameToCmd_.end()) {
                return false;
            }

            if (usedKeys.count(key)) {
                return false;
            }

            parsed[it->second] = key;
            usedKeys.insert(key);
        }

        if (parsed.size() != nameToCmd_.size()) {
            return false;
        }

        bindings_ = parsed;
        return true;
    }catch (const std::exception& e) {
        return false;
    }    
}