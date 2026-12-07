#include "GameController.h"
#include "BoardAbilityView.h"
#include <iostream>
#include "GameConfig.h"


GameController::GameController(Level& level,RendererType& renderer,
        InputHandler& input,DifficultySettings& difficulty):
    level_(level),entities_(level),renderer_(renderer),input_(input),
    difficulty_(difficulty),movment_(level.getGameBoard(), entities_, combat_),
    ai_controller_(level.getGameBoard(), entities_, movment_, vision_, renderer,difficulty_),
    ability_control_(input){}


void GameController::getAbilityPlayer(){
    Unit* player =entities_.getPlayer();
    if (!player ||!player->getAbilities().empty()) return;

    AbilityFactory fact;
    AbilityType start = ability_control_.selectStartingAbility(fact.getPlayerChoosableTypes());
    player->getAbilities().add(fact.create(start));
}



void GameController::endTurn(){
    for(int i = 0; i < entities_.getRobots().size(); i++){
        Unit* unt = entities_.getRobots()[i].get();
        int speed = unt->getBody().getStats().getSpeed().getValue();
        unt->getBody().getMovementPoints().reset(speed);
        unt->getBody().energized(GameConfig::EnergyRestore);
        unt->getStatuses().turnEnd(*unt);
    }
    entities_.workingFactories();
}


LevelResult GameController::processTurn(){
    if(difficulty_.hasModifier(DifficultyModifier::RandomStatusEachTurn)){
        StatusType types[] = {
            StatusType::Shield , StatusType::Overload, StatusType::Burning
        };
        entities_.getPlayer()->getStatuses().applyStatus(types[rand()%3]);
    }
    abilityUsedThisTurn_ = false;

    handlePlayerRankUps();
    PlayerTurn();

    if (quit_) return LevelResult::InProgress;
    if (load_flag_) return LevelResult::InProgress; 
    if(PlayerDead()) return LevelResult::PlayerLost;
    if(LevelComplete()) return LevelResult::PlayerWon;
    ai_controller_.OtherRobotTurn();
    if(PlayerDead()) return LevelResult::PlayerLost;
    
    endTurn();
    entities_.removeDeadRobots();
    entities_.removeDeadFactories();
    
    if(LevelComplete()) return LevelResult::PlayerWon;
    return LevelResult::InProgress;
}

void GameController::PlayerTurn(){
    Unit* player = entities_.getPlayer();
    vision_.updateVisibil(level_.getGameBoard(),*player);
    player->getStatuses().turnStart(*player);
    if (PlayerDead()) return;

    while (canPlayerDoSomething()){
        renderer_.render(level_.getGameBoard(), entities_.getRobots(),
        entities_.getFactories(), *player, difficulty_);

        Command comand = input_.getCommand();

        if(comand == Command::Quit){
            quit_ = true;
            return;
        }
        if(comand == Command::EndTurn){
            return;
        }
        if(comand == Command::Invalid){
            continue;
        }
        if(comand == Command::SwapRenderMode){
            renderer_.SwapMode();
            continue;
        }
        if (comand == Command::SaveGame) {
            if (save_) save_();
            continue;
        }
        if (comand == Command::LoadGame) {
            load_flag_ = true;
            return;
        }
        if(comand == Command::UseItem){
            Inventory& inv = player->getInventory();
            if(!inv.empty()){
                int choice = input_.getInt();
                if (choice > 0 && choice <= inv.size()) {
                    inv.useItem(choice - 1, *player);
                }
            }
            continue;
        }
        if (comand_sys_.isMoveCommand(comand)){
            Position direction;
            if(comand_sys_.commandToDirection(comand, direction)){
                movment_.tryMov(*player,direction);
                vision_.updateVisibil(level_.getGameBoard(),*player);
            }
        }else if (comand_sys_.isAbilityCommand(comand)){
            tryUseAbility(comand_sys_.commandToAbilityType(comand), input_.getTarget());
            vision_.updateVisibil(level_.getGameBoard(),*player);
        }
    }    
}


bool GameController::tryUseAbility(AbilityType type, Position target) {
    if(difficulty_.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
    abilityUsedThisTurn_) return false;

    Unit* player = entities_.getPlayer();
    RobotAbilities& abilities = player->getAbilities();

    int idx = -1;
    for (int i = 0; i < abilities.size(); ++i) {
        if (abilities.get(i)->getTypeAbility() == type) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return false;
    
    if(!player->getStatuses().canUseAbility()){
        player->getStatuses().abilityUseAttempt();
        int energy_cost = abilities.get(idx)->getEnergyCost();
        player->getBody().spendEnergy(energy_cost);
        return false;
    }

    BoardAbilityView view(level_.getGameBoard(), entities_);
    bool use = abilities.use(idx, *player, target, view);
    if(use) abilityUsedThisTurn_ = true;
    return use;
}

void GameController::handlePlayerRankUps(){
    Unit* player = entities_.getPlayer();
    if (player == nullptr) return;

    if(!player->getBody().hasSaveRankUp()) return;

    bool allow_upgrade = !difficulty_.hasModifier(DifficultyModifier::NoAbilityUpgrade);
    int n = player->getBody().UsingSaveRankUps();
    for(int i = 0;i<n;i++){
        ability_control_.LevelUp(player->getAbilities(),allow_upgrade);
    }
}

bool GameController::canPlayerDoSomething() {
    Unit* player = entities_.getPlayer();
    if (movment_.CanMovRobot(*player)) return true;

    int energy = player->getBody().getStats().getEnergy().getValue();
    RobotAbilities& ab = player->getAbilities();
    for (int i = 0; i < ab.size(); i++) {
        if (ab.get(i) != nullptr && ab.get(i)->getEnergyCost() <= energy) {
            return true;
        }
    }
    return false;
}


bool GameController::PlayerDead(){
    Unit* player = entities_.getPlayer();
    return player && player->isDead();
}

bool GameController::LevelComplete(){    
    for(int i = 0; i < entities_.getRobots().size();i++){
        if(!entities_.getRobots()[i]->isDead() && entities_.getRobots()[i]->isEnemy()) return false;
    }
    for(int i = 0; i <entities_.getFactories().size();i++){
        if(!entities_.getFactories()[i]->isDead()) return false;
    }
    return true;
}
