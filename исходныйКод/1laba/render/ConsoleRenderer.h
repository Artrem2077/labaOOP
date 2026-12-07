#ifndef CONSOLERENDERER_H
#define CONSOLERENDERER_H


#include "ConsoleBaseRenderer.h"
#include "RenderStyle.h"

class ConsoleRenderer: public ConsoleBaseRenderer{
public:
    ConsoleRenderer() : ConsoleBaseRenderer(RenderStyle()) {}

};

#endif