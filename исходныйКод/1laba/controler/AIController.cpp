#include "AIController.h"
#include "GameConfig.h"
#include <chrono>
#include <thread>


AIController::AIController(GameBoard& board, EntitiesController& entities, MovmentSystem& movment,
    VisionSystem& vision,RendererType& render,DifficultySettings& difficulty): 
    game_board_(board),entities_(entities),movment_(movment),
    vision_(vision),renderer_(render),difficulty_(difficulty){}


void AIController::OtherRobotTurn(){
    for(int i = 0; i<entities_.getRobots().size();i++){
        Unit* unit = entities_.getRobots()[i].get();
        if(unit == entities_.getPlayer()) continue;
        unit->getStatuses().turnStart(*unit);
        if(unit->isDead()) continue;

        while (movment_.CanMovRobot(*unit))
        {
            if(!MoveRandomRobot(*unit)) break;
            Position pos = entities_.getRobots()[i]->getPosition();
            
            if(vision_.isVisibleToPlayer(game_board_,*entities_.getPlayer(),pos)){
                renderer_.render(game_board_, entities_.getRobots(),
                entities_.getFactories(), *entities_.getPlayer(),difficulty_);
                std::this_thread::sleep_for(std::chrono::milliseconds(GameConfig::TimeStopMilliSec));
            }
        }       
        tryEnemyAbility(*unit);       
    }
}

bool AIController::MoveRandomRobot(Unit& robot){
    Position directions[] = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}
    };

    for(int attempt = 0; attempt < GameConfig::AttemptMovRobot; attempt++){
        Position dir = directions[rand()% 4];
        Position befo_pos = robot.getPosition();

        movment_.tryMov(robot,dir);
        
        if(robot.getPosition() == befo_pos) continue;
        return true;
    }
    return false;
}

void AIController::tryEnemyAbility(Unit& enemy) {
    RobotAbilities& ab = enemy.getAbilities();
    if (ab.empty()) return;

    if (!enemy.getStatuses().canUseAbility()) {
        enemy.getStatuses().abilityUseAttempt();
        return;
    }
    BoardAbilityView view(game_board_, entities_);

    for (int i = 0; i < ab.size(); ++i) {
        Ability* a = ab.get(i);
        if (a == nullptr) continue;

        bool used = false;
        switch (a->getTypeAbility()){
            case AbilityType::Heal: {
                used = UseHeal(enemy,i,view);
                break;
            }
            case AbilityType::Teleport:{
                used = UseTeleport(enemy,i,view);
                break;
            }
            default:
                break;
        }
        if (used) return;
    }
}

Position AIController::findTeleportTarget(Unit& enemy) {
    for (int attempt = 0; attempt < GameConfig::AttemptMovRobot; ++attempt) {
        int dx = (rand() % 11) - 5;
        int dy = (rand() % 11) - 5;
        Position p(enemy.getPosition().getX() + dx, enemy.getPosition().getY() + dy);
        if (!game_board_.isInside(p) || !game_board_.isPassable(p)) continue;
        if (entities_.findRobot(p) != nullptr) continue;
        if (entities_.findRobotFactory(p) != nullptr) continue;

        return p;
    }
    return Position(-1, -1);
}

bool AIController::UseHeal(Unit& enemy, int abilityInd, BoardAbilityView& view){
    Robot& body = enemy.getBody();
    int hp = body.getStats().getHealth().getValue();
    int maxhp = body.getStats().getHealth().getMaxValue();

    if (hp >= maxhp) return false;
    return enemy.getAbilities().use(abilityInd, enemy, enemy.getPosition(), view);
}

bool AIController::UseTeleport(Unit& enemy, int abilityInd, BoardAbilityView& view){
    Position target = findTeleportTarget(enemy);
    if (target.getX() == -1) return false;

    return enemy.getAbilities().use(abilityInd, enemy, target, view);
}