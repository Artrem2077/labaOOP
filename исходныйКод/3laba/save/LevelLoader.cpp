#include "LevelLoader.h"
#include <stdexcept>

LevelData LevelLoader::levelToData(Level& level){

    LevelData data;
    GameBoard& board = level.getGameBoard();
    data.width = board.getWidth();
    data.height = board.getHeight();
    
    data.cells.resize(data.height);
    for(int y = 0;y<data.height;y++){
        data.cells[y].resize(data.width);
        for(int x = 0;x<data.width;x++){
            Position pos(x, y);
            data.cells[y][x] = exportCell(board.getCell(pos));
        }
    }

    Unit* player = level.getPlayer();
    if (!player) {
        throw std::runtime_error("Нет игрока в уровне");
    }
    data.player = exportUnit(*player);

    for(int i = 0;i< level.getUnits().size();i++){
        if(level.getUnits()[i].get()== player) continue;
        data.enemies.push_back(exportUnit(*level.getUnits()[i].get()));
    }

    for(int i =0;i<level.getFactories().size();i++){
        data.factories.push_back(exportFactory(*level.getFactories()[i]));
    }

    return data;
}

CellData LevelLoader::exportCell(Cell& cell){
    CellData d;
    d.type = cell.getCellType();
    d.moveCost = cell.getMovmentCost();
    d.known = cell.isKnown();
    d.visible = cell.isVisible();
    d.statuses = cell.getStatuses();    

    return d;
}

UnitData LevelLoader::exportUnit(Unit& unit){
    UnitData d;
    d.team = unit.getTeam();
    d.pos = unit.getPosition();

    Robot& body = unit.getBody();
    Stats& stats = body.getStats();
    d.Hp = stats.getHealth().getValue();
    d.maxHp = stats.getHealth().getMaxValue();
    d.Eng = stats.getEnergy().getValue();
    d.maxEng = stats.getEnergy().getMaxValue();
    d.Sped = stats.getSpeed().getValue();
    d.maxSped = stats.getSpeed().getMaxValue();
    d.Atack = stats.getAttack().getValue();
    d.Visiom = stats.getVision().getValue();
    d.Exp = body.getExperience().getCurrentExperience();
    d.Rank = body.getExperience().getRank();

    RobotAbilities& abilities = unit.getAbilities();
    for(int i =0;i < abilities.size();i++){
        Ability* a = abilities.get(i);
        d.ability.push_back({a->getTypeAbility(),a->getLevel()});
    }

    UnitStatuses& statuses = unit.getStatuses();
    for(int i =0;i < statuses.getAll().size();i++){
        d.status.push_back(statuses.getAll()[i]->toData());
    }

    Inventory& inv = unit.getInventory();
    for(int i =0;i < inv.size();i++){
        d.items.push_back({inv.getItem(i)->getType(),inv.getCount(i)});
    }
    return d;
}

FactoryData LevelLoader::exportFactory(RobotFactory& factory){
    FactoryData d;
    d.topLeft = factory.getTopLeft();
    d.ticks = factory.getCountPeriod();
    d.period = factory.getSpawnPeriod();
    d.maxHp = factory.getHealth().getMaxValue();
    d.hp = factory.getHealth().getValue();

    return d;
}

Level LevelLoader::dataToLevel(LevelData& data){
    int w =  data.width;
    int h = data.height;

    GameBoard board(w,h);
    for(int y = 0; y < h;y++){
        for(int x = 0;x < w; x++){
            Position pos(x,y);
            Cell& cell = board.getCell(pos);
            CellData& dataCell = data.cells[y][x];

            cell.setCellType(dataCell.type);
            cell.setMovmentCost(dataCell.moveCost);
            cell.setVisible(dataCell.visible);
            cell.setKnown(dataCell.known);

            for(int i =0;i< dataCell.statuses.size();i++){
                cell.addStatus(dataCell.statuses[i]);
            }
        }
    }

    Level level(board);

    level.setPlayer(spawn.spawnFromData(data.player));

    for(int i =0;i < data.enemies.size();i++){
        level.addUnit(spawn.spawnFromData(data.enemies[i]));
    }

    for(int i =0;i < data.factories.size();i++){
        level.addFactory(spawn.spawnFactoryFromData(data.factories[i]));
    }

    return level;
}