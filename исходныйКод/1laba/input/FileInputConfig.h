#ifndef FILEINPUTCONFIG_H
#define FILEINPUTCONFIG_H

#include <string>
#include <map>
#include "Command.h"

class FileInputConfig {
    std::map<Command, std::string> bindings_;
    std::map<std::string, Command> nameToCmd_;
public:
    FileInputConfig();    
    FileInputConfig(const std::string& path);

    std::map<Command, std::string>& getBindings() { return bindings_; }
private:
    void initNameToCmd();
    void setDefaults();
    bool loadFromFile(const std::string& path);
};

#endif