cmake_minimum_required(VERSION 4.2)

set(BASE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
set(ENGINE_DIRECTORY ${BASE_DIRECTORY}/../core-engine)

project(
    ProjectOne
    VERSION 1.3.11
    DESCRIPTION "Colorful shoot 'em up with varied and diverse gameplay"
    HOMEPAGE_URL "https://www.maus-games.at/eigengrau"
    LANGUAGES C CXX
)

include(${ENGINE_DIRECTORY}/projects/cmake/shared.cmake)
core_add_executable(ProjectOne)

target_sources(
    ProjectOne PRIVATE
    ${BASE_DIRECTORY}/source/additional/Achievements.cpp
    ${BASE_DIRECTORY}/source/additional/MenuNavigator.cpp
    ${BASE_DIRECTORY}/source/additional/Passwords.cpp
    ${BASE_DIRECTORY}/source/environment/background/Background.cpp
    ${BASE_DIRECTORY}/source/environment/Environment.cpp
    ${BASE_DIRECTORY}/source/environment/Outdoor.cpp
    ${BASE_DIRECTORY}/source/environment/Water.cpp
    ${BASE_DIRECTORY}/source/file/Config.cpp
    ${BASE_DIRECTORY}/source/file/Replay.cpp
    ${BASE_DIRECTORY}/source/file/Save.cpp
    ${BASE_DIRECTORY}/source/game/boss/Boss.cpp
    ${BASE_DIRECTORY}/source/game/mission/01_ViridoMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/02_NevoMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/03_HarenaMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/04_RutilusMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/05_GeluMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/06_CalorMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/07_MuscusMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/08_AterMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/99_IntroMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/A1_Bonus1Mission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/A2_Bonus2Mission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/B1_ErrorMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/B2_DemoMission_setup.cpp
    ${BASE_DIRECTORY}/source/game/mission/Mission.cpp
    ${BASE_DIRECTORY}/source/game/Bullet.cpp
    ${BASE_DIRECTORY}/source/game/Crash.cpp
    ${BASE_DIRECTORY}/source/game/Enemy.cpp
    ${BASE_DIRECTORY}/source/game/Game.cpp
    ${BASE_DIRECTORY}/source/game/Helper.cpp
    ${BASE_DIRECTORY}/source/game/Item.cpp
    ${BASE_DIRECTORY}/source/game/Player.cpp
    ${BASE_DIRECTORY}/source/game/Shield.cpp
    ${BASE_DIRECTORY}/source/game/Ship.cpp
    ${BASE_DIRECTORY}/source/game/Tracker.cpp
    ${BASE_DIRECTORY}/source/game/Table.cpp
    ${BASE_DIRECTORY}/source/game/Weapon.cpp
    ${BASE_DIRECTORY}/source/interface/menu/Menu.cpp
    ${BASE_DIRECTORY}/source/interface/ArcadeInput.cpp
    ${BASE_DIRECTORY}/source/interface/CombatText.cpp
    ${BASE_DIRECTORY}/source/interface/CreditRoll.cpp
    ${BASE_DIRECTORY}/source/interface/Figure.cpp
    ${BASE_DIRECTORY}/source/interface/Interface.cpp
    ${BASE_DIRECTORY}/source/interface/MsgBox.cpp
    ${BASE_DIRECTORY}/source/interface/MusicBox.cpp
    ${BASE_DIRECTORY}/source/interface/NewIndicator.cpp
    ${BASE_DIRECTORY}/source/interface/ScrollBox.cpp
    ${BASE_DIRECTORY}/source/interface/Tooltip.cpp
    ${BASE_DIRECTORY}/source/visual/Blur.cpp
    ${BASE_DIRECTORY}/source/visual/Distortion.cpp
    ${BASE_DIRECTORY}/source/visual/Exhaust.cpp
    ${BASE_DIRECTORY}/source/visual/Foreground.cpp
    ${BASE_DIRECTORY}/source/visual/Glow.cpp
    ${BASE_DIRECTORY}/source/visual/Headlight.cpp
    ${BASE_DIRECTORY}/source/visual/Icon.cpp
    ${BASE_DIRECTORY}/source/visual/Ink.cpp
    ${BASE_DIRECTORY}/source/visual/Layer.cpp
    ${BASE_DIRECTORY}/source/visual/Outline.cpp
    ${BASE_DIRECTORY}/source/visual/PostProcessing.cpp
    ${BASE_DIRECTORY}/source/visual/Shadow.cpp
    ${BASE_DIRECTORY}/source/visual/Snow.cpp
    ${BASE_DIRECTORY}/source/visual/SpecialEffects.cpp
    ${BASE_DIRECTORY}/source/visual/Turf.cpp
    ${BASE_DIRECTORY}/source/visual/Windscreen.cpp
    ${BASE_DIRECTORY}/source/application.cpp
    ${BASE_DIRECTORY}/source/main.cpp
)

if(NOT CORE_DEBUG)

    set_source_files_properties(
        ${BASE_DIRECTORY}/source/environment/background/Background.cpp
        PROPERTIES
        COMPILE_FLAGS "-O3"
        SKIP_PRECOMPILE_HEADERS ON
    )

endif()