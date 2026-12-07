cmake_minimum_required(VERSION 3.16)
project(GameLab)

set(SOURCES
    star.cpp

    1laba/board/Cell.cpp
    1laba/board/GameBoard.cpp

    1laba/controler/CombatSystem.cpp
    1laba/controler/EntitiesController.cpp
    1laba/controler/GameController.cpp
    1laba/controler/MovmentSystem.cpp
    1laba/controler/AIController.cpp
    1laba/controler/VisionSystem.cpp
    1laba/controler/CommandSystem.cpp

    1laba/entities/Robot.cpp
    1laba/entities/Unit.cpp
    1laba/entities/RobotFactory.cpp

    1laba/input/ConsoleInput.cpp
    1laba/input/FileInputConfig.cpp

    1laba/render/ConsoleBaseRenderer.cpp
    1laba/render/FileRenderer.cpp
    1laba/render/AbilityRender.cpp
    1laba/render/BoardRenderer.cpp 
    1laba/render/StatsRenderer.cpp

    1laba/stats/Attribute.cpp
    1laba/stats/Experience.cpp
    1laba/stats/MovementPoints.cpp
    1laba/stats/Position.cpp 
    1laba/stats/Stats.cpp

    2laba/skills/RobotAbilities.cpp
    2laba/skills/AbilityFactory.cpp
    2laba/skills/onli_skils/Heal.cpp
    2laba/skills/onli_skils/HitAround.cpp
    2laba/skills/onli_skils/RangedHit.cpp
    2laba/skills/onli_skils/Teleport.cpp
    2laba/skills/BoardAbilityView.cpp
    2laba/skills/AbilityUI.cpp


    2laba/Status/StatusFactory.cpp
    2laba/Status/UnitStatuses.cpp
    2laba/Status/only_status/Burning.cpp
    2laba/Status/only_status/Shield.cpp
    2laba/Status/only_status/Slow.cpp
    2laba/Status/only_status/BerserkStatus.cpp

    2laba/inventory/inventory.cpp
    2laba/inventory/itemFactory.cpp
    2laba/inventory/Potion/HealthPotion.cpp
    2laba/inventory/Potion/EnergyPotion.cpp
    2laba/inventory/Potion/AttackPotion.cpp

    3laba/Difficulty/DifficultySettings.cpp

    3laba/Game/GameLauncher.cpp
    3laba/Game/GameMenu.cpp

    3laba/level/FixedLevel.cpp
    3laba/level/level.cpp
    3laba/level/LevelBuilder.cpp
    3laba/level/Spawner.cpp

    3laba/save/LevelLoader.cpp
    3laba/save/SaveSystem.cpp
    3laba/save/JsonWriter.cpp
    3laba/save/JsonReader.cpp

    utils/EntityUtils.cpp
)

set(HEADERS
    1laba/board/Cell.h
    1laba/board/CellType.h
    1laba/board/GameBoard.h

    1laba/controler/CombatSystem.h
    1laba/controler/EntitiesController.h
    1laba/controler/GameController.h
    1laba/controler/MovmentSystem.h
    1laba/controler/AIController.h
    1laba/controler/VisionSystem.h
    1laba/controler/CommandSystem.h

    1laba/entities/Robot.h
    1laba/entities/Unit.h
    1laba/entities/RobotFactory.h
    1laba/entities/Team.h

    1laba/input/Command.h
    1laba/input/ConsoleInput.h
    1laba/input/InputHandler.h
    1laba/input/FileInputConfig.h

    1laba/render/ConsoleRenderer.h
    1laba/render/RendererType.h
    1laba/render/AbilityRender.h
    1laba/render/RenderMode.h
    1laba/render/BoardRenderer.h
    1laba/render/StatsRenderer.h

    1laba/stats/Attack.h
    1laba/stats/Attribute.h
    1laba/stats/Energy.h
    1laba/stats/Experience.h
    1laba/stats/Health.h
    1laba/stats/MovementPoints.h
    1laba/stats/Speed.h
    1laba/stats/Stats.h
    1laba/stats/Vision.h

    2laba/skills/RobotAbilities.h
    2laba/skills/onli_skils/Ability.h
    2laba/skills/AbilityFactory.h
    2laba/skills/onli_skils/AbilityType.h
    2laba/skills/AbilityWorldView.h
    2laba/skills/BoardAbilityView.h
    2laba/skills/onli_skils/Heal.h
    2laba/skills/onli_skils/HitAround.h
    2laba/skills/onli_skils/RangedHit.h
    2laba/skills/RobotAbilities.h
    2laba/skills/onli_skils/Teleport.h
    2laba/skills/AbilityUI.h

    2laba/Status/StatusFactory.h
    2laba/Status/UnitStatuses.h
    2laba/Status/only_status/Status.h
    2laba/Status/only_status/BaseStatus.h
    2laba/Status/only_status/StatusType.h
    2laba/Status/only_status/Burning.h
    2laba/Status/only_status/Shield.h
    2laba/Status/only_status/Slow.h
    2laba/Status/only_status/Overload.h
    2laba/Status/only_status/BerserkStatus.h

    2laba/inventory/Inventory.h
    2laba/inventory/Potion/Item.h
    2laba/inventory/Potion/ItemType.h
    2laba/inventory/ItemSlot.h
    2laba/inventory/ItemFactory.h
    2laba/inventory/Potion/HealthPotion.h
    2laba/inventory/Potion/EnergyPotion.h
    2laba/inventory/Potion/AttackPotion.h

    3laba/Difficulty/DifficultyModifier.h
    3laba/Difficulty/DifficultySettings.h
    3laba/Difficulty/DifficultyType.h

    3laba/Game/Game.h
    3laba/Game/Game.hpp
    3laba/Game/GameLauncher.h
    3laba/Game/GameMenu.h
    3laba/Game/MenuChoice.h

    3laba/level/FixedLevel.h
    3laba/level/GeneratedLevel.h
    3laba/level/level.h
    3laba/level/LevelBuilder.h
    3laba/level/LevelProvider.h
    3laba/level/Spawner.h

    3laba/save/LevelLoader.h
    3laba/save/SaveData.h
    3laba/save/SaveSystem.h
    3laba/save/Data/AbilityData.h
    3laba/save/Data/CellData.h
    3laba/save/Data/FactoryData.h
    3laba/save/Data/ItemSlotData.h
    3laba/save/Data/LevelData.h
    3laba/save/Data/StatusData.h
    3laba/save/Data/UnitData.h

    Config/AbilityConfig.h
    Config/ItemConfig.h
    Config/StatusConfig.h
    Config/StatsConfig.h
    Config/RenderConfig.h
    Config/RobotConfig.h
    Config/FactoryConfig.h
    Config/Cell_and_board_config.h
    Config/GameConfig.h

    utils/EntityUtils.h

    include/json.hpp
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game ${SOURCES} ${HEADERS})

target_include_directories(game PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/1laba/board
    ${CMAKE_SOURCE_DIR}/1laba/entities
    ${CMAKE_SOURCE_DIR}/1laba/stats
    ${CMAKE_SOURCE_DIR}/1laba/controler
    ${CMAKE_SOURCE_DIR}/1laba/render
    ${CMAKE_SOURCE_DIR}/1laba/input
    ${CMAKE_SOURCE_DIR}/2laba/skills
    ${CMAKE_SOURCE_DIR}/2laba/skills/onli_skils
    ${CMAKE_SOURCE_DIR}/2laba/Status
    ${CMAKE_SOURCE_DIR}/2laba/Status/only_status
    ${CMAKE_SOURCE_DIR}/2laba/inventory
    ${CMAKE_SOURCE_DIR}/2laba/inventory/Potion
    ${CMAKE_SOURCE_DIR}/3laba/Difficulty
    ${CMAKE_SOURCE_DIR}/3laba/Game
    ${CMAKE_SOURCE_DIR}/3laba/level
    ${CMAKE_SOURCE_DIR}/3laba/save
    ${CMAKE_SOURCE_DIR}/3laba/save/Data
    ${CMAKE_SOURCE_DIR}/Config
    ${CMAKE_SOURCE_DIR}/utils
    ${CMAKE_SOURCE_DIR}/include
)
