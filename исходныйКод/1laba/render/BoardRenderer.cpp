#include "BoardRenderer.h"
#include "EntityUtils.h"

std::vector<std::string> BoardRenderer::getTablLines(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player){
    
    int height = board.getHeight();
    int weigh = board.getWidth();

    std::string top = getTopField(weigh);
    std::vector<std::string> tabl_lines;
    tabl_lines.push_back(getOXline(weigh));
    for(int y = 0; y < height; ++y ){
        tabl_lines.push_back(top);
        tabl_lines.push_back("   " + getLineType(board, robots,factories, player, y));
        tabl_lines.push_back(getNumberRow(y) + getLineHp(board, robots,factories, y));
        tabl_lines.push_back("   " + getLineHpCount(board, robots,factories, y));
    }
    tabl_lines.push_back(top);
    return tabl_lines;
}

std::string BoardRenderer::getTopField(int width){
    std::string top = "   +";
    for(int i = 0; i < width;i++){
        top+="----+";
    }
    return top;
}

std::string BoardRenderer::getOXline(int width){
    std::string s = "   ";
    for (int x = 0; x < width; ++x) {
        std::string num = std::to_string(x + 1);

        std::string cell = "  " + num;
        while (cell.size() < 5) {
            cell += " ";
        }

        s += cell;
    }

    return s;
}

std::string BoardRenderer::getNumberRow(int row){
    std::string s = " " + std::to_string(row+1);
    while (s.size() < 3) s += " ";
    return s;
}

void BoardRenderer::SwapMode() {
    switch (mode_) {
        case RenderMode::Basic:
            mode_ = RenderMode::lightEnemies;
            break;
        case RenderMode::lightEnemies:
            mode_ = RenderMode::lightImpassable;
            break;
        case RenderMode::lightImpassable:
            mode_ = RenderMode::lightStatusCells;
            break;
        case RenderMode::lightStatusCells:
            mode_ = RenderMode::Basic;
            break;
    }
}

bool BoardRenderer::isCellHidden(const GameBoard& board, Position pos) const{
    return !board.getCell(pos).isVisible();
}

std::string BoardRenderer::getTypeCell(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player, const Position pos){
    const Cell& cell = board.getCell(pos);
    if(isCellHidden(board, pos) && !cell.isKnown()) {
        return style_.invisible;
    }

    Unit* rob = untils.findRobot(robots, pos);
    if(rob != nullptr){
        if(rob->isPlayer() && rob == &player) return style_.player;
        if(rob->isPlayer()) return style_.friend_; 
        if(rob->isEnemy()) return style_.enemy;  
    }

    if(untils.findFactory(factories,pos) != nullptr){
        return style_.factory;
    }

    if(!cell.isPassable()) return style_.impassable;

    if (cell.hasStatuses()) {
        return " " + untils.getStatusIcon(cell.getStatuses()[0]) + " ";
    }

    return style_.voidIcon;
}

std::string BoardRenderer::getLineType(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots,
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Unit& player, int y){
    
    std::string line = "";
    
    for(int x = 0; x < board.getWidth(); x++){
        Position pos(x,y);
        std::string typeCell = getTypeCell(board, robots,factories,player, pos);
        std::string color = getColorCode(board,pos,robots,factories);

        line+= "|";
        if(!color.empty()){
            line+= color + typeCell + style_.color_reset;
        }else{
            line+= typeCell;
        }
    }
    line+= "|"; 
    return line;
}

std::string BoardRenderer::getLineHp(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, int y){
    std::string line = "";
    for(int x = 0; x < board.getWidth(); x++){
        Position pos(x,y);
        bool has_robot_or_factoriese = hasEntity(board, robots, factories, pos);

        std::string saveLine;
        if(has_robot_or_factoriese){
            saveLine+="H ";
            if(Unit* rob = untils.findRobot(robots, pos)){
                auto& stats = rob->getStatuses().getAll();
                if(!stats.empty()){
                    saveLine+= untils.getStatusIcon(stats[0]->getType());
                }else{
                    saveLine+="  ";
                }
            }else{
                saveLine+="  ";
            }
        }else if(board.getCell(pos).isKnown()){
            saveLine+=style_.impassable;
        }else if(isCellHidden(board, pos)){
            saveLine+= style_.invisible;
        }
        else{
            std::string cost= std::to_string(board.getCell(pos).getMovmentCost());
            saveLine+= " ";
            saveLine+=cost;
            saveLine+= "  ";
        }
        line+= "|";
        std::string color = getColorCode(board,pos,robots,factories);
        if(!color.empty()){
            line+= color  + saveLine + style_.color_reset; 
        }else{
            line += saveLine;
        }
    }
    line+= '|';
    return line;
}

bool BoardRenderer::hasEntity(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, Position pos){
    bool has_robot_or_factoriese = false;
        if(!isCellHidden(board, pos)){
            if(untils.findRobot(robots, pos)!= nullptr){
                has_robot_or_factoriese = true;
            }
            if(untils.findFactory(factories, pos) != nullptr){
                has_robot_or_factoriese = true;
            }
        }
    return has_robot_or_factoriese;
}

std::string BoardRenderer::getLineHpCount(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories, int y){

    std::string line = "";
    
    for(int x = 0; x < board.getWidth(); x++){
        Position pos(x,y);
        std::string saveLine = printHpCount(board,robots,factories,pos);
        std::string color = getColorCode(board,pos,robots,factories);
        line+= "|";
        if(!color.empty()){
            line+= color  + saveLine + style_.color_reset;
        }else{
            line+=saveLine ;
        }
    }
    line+='|';
    return line;

}

std::string BoardRenderer::alignmentHpCount(std::string countHp){
    while (countHp.size()<4)
    {
        countHp +=" ";
    }
    
    return countHp;
}

std::string BoardRenderer::printHpCount(const GameBoard& board,
    const std::vector<std::unique_ptr<Unit>>& robots, 
    const std::vector<std::unique_ptr<RobotFactory>>& factories,
    const Position pos){

    if(board.getCell(pos).isKnown()) return style_.impassable;
    if(isCellHidden(board, pos)) return style_.invisible;

    Unit* rob = untils.findRobot(robots, pos);
    if(rob != nullptr){
        int hp = rob->getBody().getStats().getHealth().getValue();
        std::string countHp = alignmentHpCount(std::to_string(hp));
        return countHp;        
    }

    RobotFactory* factorie = untils.findFactory(factories,pos);
    if(factorie != nullptr){
        int hp = factorie->getHealth().getValue();
        std::string countHp = alignmentHpCount(std::to_string(hp));
        return countHp;
    }

    const Cell& cel = board.getCell(pos);
    if (cel.getStatuses().size() > 1) {
        return " " + untils.getStatusIcon(cel.getStatuses()[1]) + " ";
    }

    return style_.voidIcon;
}

std::string BoardRenderer::getColorCode(const GameBoard& board, Position pos,
const std::vector<std::unique_ptr<Unit>>& robots,
const std::vector<std::unique_ptr<RobotFactory>>& factories){

    if(mode_ == RenderMode::lightEnemies){
        Unit* rob = untils.findRobot(robots,pos);
        if(rob && rob->isEnemy()){
            return style_.color_enemy;
        }
    }else if(mode_ == RenderMode::lightImpassable){
        const Cell& cell = board.getCell(pos);
        if(cell.isKnown() && !cell.isPassable()){
            return style_.color_impassable;
        }
    }else if(mode_ == RenderMode::lightStatusCells){
        Unit* rob = untils.findRobot(robots, pos);
        RobotFactory* factor = untils.findFactory(factories,pos);
        if (rob == nullptr && factor ==nullptr &&board.getCell(pos).hasStatuses()){
            return style_.color_status;
        }
    }

    return "";
}