# Eigengrau - Project One

[![engine: core](material/readme/badge_engine.svg)](https://codeberg.org/MausGames/core-engine)
[![software license: zlib](material/readme/badge_license_software.svg)](LICENSE.txt)
[![content license: CC BY](material/readme/badge_license_content.svg)](https://creativecommons.org/licenses/by/4.0/)
[![credits.txt](material/readme/badge_credits.svg)](executable/data/credits.txt)

**A twist at every turn!**

Explore a colorful shoot 'em up with varied and diverse gameplay beyond the familiar shooting and dodging. Every situation, every enemy, and every boss offers a different handcrafted experience.

Journey across burning mountains, frozen plains, below the ocean, and outer space, driven towards an unknown goal. Collect ancient fragments of mysterious origin, and try to find yourself, while the world around you falls into darkness.

Are you really doing the right thing?

**Have Fun (Gameplay)**
- Experience more than 50 different handcrafted arcade stages and 10 challenging bosses across 8.5 areas.
- Swing around enemies, hide in the dark, jump through space and time, rotate with the environment, and avoid tricky obstacles.
- Each stage is carefully introduced, gradually advanced, and twisted into countless exciting variations.

**Be in Control (Accessibility)**
- You can change difficulty and game speed, or equip a shield to fit your playing style.
- Practice individual stages and find the best strategy, or play everything at once in Classic Mode.
- Disable unwanted effects, adjust the interface, rotate the screen (Tate), and remap controls to your liking.

**Reach the Top (Scoring)**
- Race against time, keep up your multiplier, and break the highscore.
- Solve additional tasks to receive bonus points and try to get the highest medal in every stage.
- Unlock trophies/achievements by turning the rules upside down and thinking outside the box.

**Work Together (Multiplayer)**
- A completely new experience: Local co-op changes how some of the stages work and feel.
- Play with a friend on the same computer and support one another. Or don't. 🙂

## Highlights

### Areas

- Intro: [Stages](source/game/mission/99_IntroMission_setup.cpp), [Base](source/game/mission/99_IntroMission.cpp)
- Virido: [Stages](source/game/mission/01_ViridoMission_setup.cpp), [Base](source/game/mission/01_ViridoMission.cpp)
- Nevo: [Stages](source/game/mission/02_NevoMission_setup.cpp), [Base](source/game/mission/02_NevoMission.cpp)
- Harena: [Stages](source/game/mission/03_HarenaMission_setup.cpp), [Base](source/game/mission/03_HarenaMission.cpp)
- Rutilus: [Stages](source/game/mission/04_RutilusMission_setup.cpp), [Base](source/game/mission/04_RutilusMission.cpp)
- Gelu: [Stages](source/game/mission/05_GeluMission_setup.cpp), [Base](source/game/mission/05_GeluMission.cpp)
- Calor: [Stages](source/game/mission/06_CalorMission_setup.cpp), [Base](source/game/mission/06_CalorMission.cpp) (Snow: [Source](source/visual/Snow.cpp), [Header](source/visual/Snow.h))
- Muscus: [Stages](source/game/mission/07_MuscusMission_setup.cpp), [Base](source/game/mission/07_MuscusMission.cpp) (Darkness: [Source](source/visual/Headlight.cpp), [Header](source/visual/Headlight.h))
- Ater: [Stages](source/game/mission/08_AterMission_setup.cpp), [Base](source/game/mission/08_AterMission.cpp)

### Bosses

- [Shinai](source/game/boss/9901_IntroBoss.cpp)
- [Torus](source/game/boss/0102_TorusBoss.cpp)
- [Leviathan](source/game/boss/0203_LeviathanBoss.cpp)
- [Tiger MK-III](source/game/boss/0302_TigerBoss.cpp)
- [Messier 87](source/game/boss/0403_MessierBoss.cpp)
- [Chol](source/game/boss/0503_CholBoss.cpp)
- [Zeroth](source/game/boss/0603_ZerothBoss.cpp)
- [Nagual](source/game/boss/0702_GemingaBoss.cpp)
- [Dharuk](source/game/boss/0101_DharukBoss.cpp)
- [P1](source/game/boss/0801_ProjectOneBoss.cpp)
- [???](source/game/boss/0802_EigengrauBoss.cpp)

### Other

- Game: [Source](source/game/Game.cpp), [Header](source/game/Game.h)
  - Player: [Source](source/game/Player.cpp), [Header](source/game/Player.h)
  - Enemies: [Source](source/game/Enemy.cpp), [Header](source/game/Enemy.h)
  - Bullets: [Source](source/game/Bullet.cpp), [Header](source/game/Bullet.h)
  - Weapons: [Source](source/game/Weapon.cpp), [Header](source/game/Weapon.h)
  - Areas (general): [Source](source/game/mission/Mission.cpp), [Header](source/game/mission/Mission.h)
  - Bosses (general): [Source](source/game/boss/Boss.cpp), [Header](source/game/boss/Boss.h)
- Environment: [Source](source/environment/Environment.cpp), [Header](source/environment/Environment.h)
  - [Backgrounds](source/environment/background)
  - Outdoor: [Source](source/environment/Outdoor.cpp), [Header](source/environment/Outdoor.h)
  - Water, Ice, Lava: [Source](source/environment/Water.cpp), [Header](source/environment/Water.h)
- User Interface
  - [Menus](source/interface/menu)
  - HUD: [Source](source/interface/Interface.cpp), [Header](source/interface/Interface.h)
  - Floating Text: [Source](source/interface/CombatText.cpp), [Header](source/interface/CombatText.h)
  - Button Prompts: [Source](source/interface/Figure.cpp), [Header](source/interface/Figure.h)
  - Gamepad Navigation: [Source](source/additional/MenuNavigator.cpp), [Header](source/additional/MenuNavigator.h)
  - Arcade Input: [Source](source/interface/ArcadeInput.cpp), [Header](source/interface/ArcadeInput.h)
  - Credit Roll: [Source](source/interface/CreditRoll.cpp), [Header](source/interface/CreditRoll.h)
- Visuals
  - [Shaders](executable/data/shaders)
  - Special Effects: [Source](source/visual/SpecialEffects.cpp), [Header](source/visual/SpecialEffects.h)
  - Post Processing, Viewport: [Source](source/visual/PostProcessing.cpp), [Header](source/visual/PostProcessing.h)
  - Shadow: [Source](source/visual/Shadow.cpp), [Header](source/visual/Shadow.h)
- Main, Frame Lock: [Source](source/main.cpp), [Header](source/main.h)
- Save System: [Source](source/file/Save.cpp), [Header](source/file/Save.h)
- Replay System: [Source](source/file/Replay.cpp), [Header](source/file/Replay.h)
- Input Handling, Configuration: [Source](source/file/Config.cpp), [Header](source/file/Config.h)
- [Passwords](source/additional/Passwords.cpp)
- [Languages](executable/data/languages)

## Documentation

- [Design Doodles](https://drive.google.com/drive/folders/19IDtXZdvwtx6ng-0dzGaivwl6W_nE1Nq) (high-resolution scans of drawings and written records)
- [Design Notes](resources/notes) (various scratch files with tasks, ideas, concepts and more)
- [Screenshots](https://drive.google.com/drive/folders/1wUOl3Ni1_uNE3cLdaLv8gQ8veeAd05Rv) (a decade of screenshots, from the beginning to the end)

## Notes

- This repository should not include any proprietary assets, confidential APIs, private keys or anything similar. This means that it does not provide (and open-source) the full playable game and it might not compile out-of-the-box due to missing features in engine and game code.
- The source code contains many empty comments for structural and historical reasons. I don't want to remove them anymore.
- There were 3 different editions of Eigengrau. Here you can find mainly the third and final edition, which was started around 2014.
- If you have any questions, please feel free to open an issue or [contact me](https://www.maus-games.at/) directly.

## Links

**Windows, Linux and macOS Version:**  
<https://store.steampowered.com/app/1624320/Eigengrau>  
<https://mausgames.itch.io/eigengrau> (also with browser demo)  
<https://www.fanatical.com/game/eigengrau>  

**Nintendo Switch™ Version:**  
<https://www.nintendo.com/us/store/products/eigengrau-switch> (Americas)  
<https://store.nintendo.com/en-gb/eigengrau-Dee4q9j7dv9qwktmj> (Europe)  
<https://store-jp.nintendo.com/item/software/D70010000071402> (Japan)

<br>

<table>
    <tr>
        <td><a href="material/screenshots/p1_screen_021.jpg"><img src="material/screenshots/p1_screen_021t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_022.jpg"><img src="material/screenshots/p1_screen_022t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_023.jpg"><img src="material/screenshots/p1_screen_023t.jpg"></a></td>
    </tr>
    <tr>
        <td><a href="material/screenshots/p1_screen_024.jpg"><img src="material/screenshots/p1_screen_024t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_025.jpg"><img src="material/screenshots/p1_screen_025t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_026.jpg"><img src="material/screenshots/p1_screen_026t.jpg"></a></td>
    </tr>
    <tr>
        <td><a href="material/screenshots/p1_screen_027.jpg"><img src="material/screenshots/p1_screen_027t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_028.jpg"><img src="material/screenshots/p1_screen_028t.jpg"></a></td>
        <td><a href="material/screenshots/p1_screen_030.jpg"><img src="material/screenshots/p1_screen_030t.jpg"></a></td>
    </tr>
</table>