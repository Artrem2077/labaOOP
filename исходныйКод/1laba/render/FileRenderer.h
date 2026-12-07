#ifndef FILERENDERER_H
#define FILERENDERER_H

#include "ConsoleBaseRenderer.h"
#include "RenderStyle.h"
#include <string>

class FileRenderer : public ConsoleBaseRenderer {
public:
    FileRenderer(const std::string& configPath);

private:
    RenderStyle loadStyle(const std::string& configPath);
};


#endif