#ifndef CONSOLEINPUT_H
#define CONSOLEINPUT_H

#include "InputHandler.h"
#include <string>
#include <vector>
#include <map>
#include "FileInputConfig.h"

class ConsoleInput: public InputHandler{
    Position last_target_;
    std::map<std::string, Command> byKey_;
    std::vector<std::string> orderedKeys_;
public:
    ConsoleInput(FileInputConfig& conf);

    Command getCommand() override;
    Position getTarget() override {return last_target_;}
    bool parsePosition(const std::string& text, Position& out);
    int getInt();
    std::string getString();
private:
    std::string GetPrompt();
};

#endif