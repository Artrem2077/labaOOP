#include "GameLauncher.h"
#include "FileRenderer.h"
#include "FileInputConfig.h"
#include "ConsoleInput.h"
#include "GameMenu.h"
#include "GeneratedLevel.h"
#include "Game.h"
#include "FixedLevel.h"

int GameLauncher::run(){
    FileInputConfig conf("config/input.json"); 

    std::unique_ptr<FileRenderer> renderer = std::make_unique<FileRenderer>("config/render.json");
    std::unique_ptr<ConsoleInput> input = std::make_unique<ConsoleInput>(conf);

    GameMenu menu(*input, *renderer);
    std::string levels = menu.askLevelMode();

    std::string savePath = "save/slot.json";

    if (levels == "infinite") {
        GeneratedLevel<-1> provider;
        Game<GeneratedLevel<-1>, FileRenderer> game(provider, std::move(renderer), std::move(input), savePath);
        game.run();
    }
    else if (levels.rfind("fixed:") == 0) {
        try {
            FixedLevel provider(levels.substr(6));
            Game<FixedLevel, FileRenderer> game(provider, std::move(renderer), std::move(input), savePath);
            game.run();
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
            return 1;
        }
    }
    else {
        GeneratedLevel<3> provider;
        Game<GeneratedLevel<3>, FileRenderer> game(provider, std::move(renderer), std::move(input), savePath);
        game.run();
    }

    return 0;
}   