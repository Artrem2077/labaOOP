#include "ConsoleBaseRenderer.h"
#include <iostream>

void ConsoleBaseRenderer::render(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player,const DifficultySettings& difficulty){

    system("cls");    
    
    std::vector<std::string> tabl_lines = board_renderer_.getTablLines(board, robots, factories, player);
    std::vector<std::string> stats_line = stats_renderer_.getStatsLines(player,difficulty);

    grawGame(stats_line, tabl_lines);    
    
}

void ConsoleBaseRenderer::grawGame(std::vector<std::string> stats,
    std::vector<std::string> table){
    int lines_count = std::max(table.size(), stats.size());

    for(int i = 0; i < lines_count; i++){
        if(i < table.size()){
            std::cout << table[i];
        }else{
            std::cout << std::string(table[0].size(), ' ');
        }
        std::cout << "    ";
        if(i < stats.size()){
            std:: cout << stats[i];
        }
        std::cout << '\n'; 
    }
}

void ConsoleBaseRenderer::SwapMode() {
    board_renderer_.SwapMode();
}

void ConsoleBaseRenderer::showMessage(const std::string& message) {
    std::cout << message;
}
