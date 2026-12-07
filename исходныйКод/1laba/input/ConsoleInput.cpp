#include "ConsoleInput.h"
#include <iostream>
#include <sstream>
#include "InputConfig.h"

ConsoleInput::ConsoleInput(FileInputConfig& conf) {
    for (const auto& [cmd, key] : conf.getBindings()) {
        byKey_[key] = cmd;
        orderedKeys_.push_back(key);
    }
}

Command ConsoleInput::getCommand(){
    std::cout << GetPrompt();

    std::string word;
    std::cin >> word;
    
    last_target_ = Position(0, 0);

    auto it = byKey_.find(word);
    if (it == byKey_.end()) {
        return Command::Invalid;
    }

    Command cmd = it->second;

    if (word == InputConfig::CmdTeleport || word == InputConfig::CmdRangedHit) {
        std::string coords;
        if (!(std::cin >> coords)) return Command::Invalid;

        Position target;
        if (!parsePosition(coords, target)) return Command::Invalid;

        last_target_ = target;
        return word == InputConfig::CmdTeleport ? Command::UseTeleport : Command::UseRangedHit;
    }
    return cmd;
}

bool ConsoleInput::parsePosition(const std::string& text, Position& out) {
    std::stringstream ss(text);
    int x, y;
    char colon;

    if (!(ss >> x >> colon >> y)) return false;
    if (colon != ':') return false;

    out = Position(x-1, y-1);
    return true;
}

int ConsoleInput::getInt() {
    int n;
    if (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(100, '\n');
        return -1;
    }
    return n;
}

std::string ConsoleInput::GetPrompt(){
    std::stringstream ss;
    ss << "Command (";
    bool first = true;
    for (int i = 0;i<orderedKeys_.size();i++) {
        if (!first) ss << "/";
        ss << orderedKeys_[i];
        first = false;
    }
    ss << "): ";
    return ss.str();
}

std::string ConsoleInput::getString() {
    std::string text;
    std::cin >> text;
    return text;
}
