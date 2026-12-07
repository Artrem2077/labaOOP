#include "VisionSystem.h"

void VisionSystem::updateVisibil(GameBoard& board, const Unit& player){
    board.resetVisibil();
    int range = player.getBody().getStats().getVision().getValue();
    Position pos = player.getPosition();

    for(int y = pos.getY() - range; y <= pos.getY() + range; ++y){
        for(int x = pos.getX() - range; x <= pos.getX() + range; ++x){
            Position target(x,y);
            if(board.isInside(target)){
                board.getCell(target).setVisible(true);
            }
        }
    }
}

bool VisionSystem::isVisibleToPlayer(const GameBoard& board, const Unit& player, Position pos){
    Position player_posit = player.getPosition();
    int range = player.getBody().getStats().getVision().getValue();
    int dx = std::abs(pos.getX() - player_posit.getX());
    int dy = std::abs(pos.getY() - player_posit.getY());
    return (dx <=range) && (dy <= range);
}