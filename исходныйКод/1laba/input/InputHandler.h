#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include "Command.h"
#include "Position.h"
#include <string>

class InputHandler
{
public:
    virtual ~InputHandler() = default;
    virtual Command getCommand() = 0;
    virtual Position getTarget() = 0;
    virtual int getInt() = 0;
    virtual std::string getString() = 0;
};

#endif