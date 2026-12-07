#include "GameMenu.h"

MenuChoice GameMenu::show(){
    renderer_.showMessage("\n=== MENU ===\n1. New Game\n2. Load Game\n3. Quit\n");

    int n = askInt(1,3);
    switch (n){
        case 1: return MenuChoice::NewGame;
        case 2: return MenuChoice::LoadGame;
        case 3: return MenuChoice::Quit;
        default: return MenuChoice::Quit;
    }

}

DifficultyType GameMenu::askDifficulty(){
    renderer_.showMessage("\n=== DIFFICULTY===\n1. Easy\n2. Normal\n3. Hard\n");
    int n = askInt(1, 3);
    switch (n) {
        case 1: return DifficultyType::Easy;
        case 2: return DifficultyType::Normal;
        case 3: return DifficultyType::Hard;
        default: return DifficultyType::Normal;
    }
}

std::string GameMenu::askSavePath(){
    renderer_.showMessage("Путь к сохранению: ");
    return input_.getString();
}

std::string GameMenu::askLevelMode() {
    renderer_.showMessage("\n=== Режим===\n1. Случайные уровни (3)\n2. Бесконечный\n3. Из файла\n");
    int n = askInt(1, 3);
    switch (n) {
        case 1: return "random:3";
        case 2: return "infinite";
        case 3: return "fixed:" + askSavePath();
        default: return "random:3";
    }
}

int GameMenu::askInt(int min, int max){
    int n = input_.getInt();
    while (n<min||n>max)
    {
        renderer_.showMessage(std::to_string(n)+"Не подходит");
        n = input_.getInt();
    }
    return n;
}