///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_MENU_H_
#define _P1_GUARD_MENU_H_

// TODO 3: unload fonts currently not used (e.g. from score-menu)
// TODO 3: options menu: 15 second on video change, yes, no
// TODO 5: display unattached joysticks and joystick names somehow
// TODO 3: display gamepad/device name in options description
// TODO 3: highlight which joystick is which input set
// TODO 3: update texture filter and render quality in realtime (resource-manager reset ?)
// TODO 3: swapping controls should swap buttons visually
// TODO 3: load replay number only on first entry, load headers async on demand, handle changes during runtime
// TODO 4: locked config input buttons are set with dummy values before getting locked
// TODO 3: add small text movement if switch-box changes
// TODO 1: click-wave when clicking on active button or tab (not for switch-box), what about stage tile ?
// TODO 3: whole menu wobbles/shifts when you change tab
// TODO 3: menu sound response is super-confused with gamepad-input, related to having focus on multiple sub-menus (unnecessary button-fokus sound -> catch initial focusing), and being able to focus disabled buttons (active tab, save button)
// TODO 3: de-couple interface-class and display in options when game is not running (for HUD type option)
// TODO 4: switch more menus to SetHighlightColor, which is more efficient
// TODO 2: this->ChangeSurface(XXX, 0.0f) wrap with timeless
// TODO 4: remove unnecessary tiles, medals, and others related to the missing Ater segments (and possible second bosses everywhere else)
// TODO 1: show mission summary for Ater before arcade summary on ?
// TODO 1: show player separation for arcade summary
// TODO 3: add auto-scroll for armory-segment-switch, for shoulder-buttons and arrow-keys
// TODO 2: latam language, text in summary menu is a little too close together
// TODO 1: optimize all menu render orderings, especially for shaders, especially in the game menu (also bind-object, in ALL menus and view-boxes)
// TODO 1: (remove mission page in armory)
// TODO 3: get rid of the additional interface object in config-menu
// TODO 3: when switching resolution (AA change, engine reset), the next mouse click is not recognized (no press event is coming from SDL, only the release event) (not always!)
// TODO 3: support for chinese names in leaderboard (s+t)
// TODO 3: hidden medals on arcade summary will blend in after 10000.0f
// TODO 3: make use of coreTranslate in menus (inherited, like in interface) to simplify language-string updates
// TODO 3: entering a menu with option-lines will always trigger a sound-effect (with gamepad), even though it's unnecessary, TIME+GetAlpha changes did not help

// NOTE: only short YES-NO questions: Exit Game ? Return to Menu ?
// NOTE: every object in menu needs outline: weapons, medals, icons


// ****************************************************************
// menu definitions
#define MENU_LIGHT_ACTIVE             (1.0f)                        // visible strength of active menu objects
#define MENU_LIGHT_IDLE               (0.65f)                       // visible strength of idle menu objects
#define MENU_CONTRAST_WHITE           (0.8f)                        // white contrast value (to reduce eye strain)
#define MENU_CONTRAST_BLACK           (0.04f)                       // black contrast value
#define MENU_CONTRAST_INSIDE          (0.92f)                       // 
#define MENU_INSIDE_ALPHA             (0.95f)                       // 
#define MENU_BUTTON_SHIFT             (coreVector2(0.0001f,0.0f))   // prevent rounding-issue and rectify-shift of caption on focus on 720p

#define MENU_RESOLUTION_DESKTOP       (0xEEu)
#define MENU_RESOLUTION_CUSTOM        (0xFFu)

#define MENU_LAYER_TEXOFFSET          (coreVector2(0.0f, FRACT(-0.04f * Core::System->GetTotalTimeFloat(100.0))))

#define MENU_GAME_PLAYERS             (PLAYERS)
#define MENU_GAME_MISSIONS            (11u)
#define MENU_GAME_SEGMENTS            (6u)
#define MENU_GAME_ARCADES             (1u)
#define MENU_GAME_ARMORIES            (6u)
#define MENU_GAME_FIRSTS              (4u)
#define MENU_GAME_DEMOS               (5u)
#define MENU_GAME_ARROWS              (MENU_GAME_SEGMENTS - 1u)
#define MENU_GAME_ARMORY_MEDALS       (9u + 1u)
#define MENU_GAME_ARMORY_BADGES       (BADGES - 4u)
#define MENU_GAME_ARMORY_BADGES_ALL   (MENU_GAME_ARMORY_BADGES * WAVES)
#define MENU_GAME_ARMORY_HELPERS      (8u)
#define MENU_GAME_ARMORY_ICONS        (9u)
#define MENU_GAME_ARMORY_ARROWS       (8u)
#define MENU_SCORE_FILTERS            (4u)
#define MENU_SCORE_ENTRIES            (20u)
#define MENU_REPLAY_ENTRIES           (20u)
#define MENU_REPLAY_PLAYERS           (PLAYERS)
#define MENU_REPLAY_MISSIONS          (MISSIONS - 3u)
#define MENU_REPLAY_DETAILS           (5u + MENU_REPLAY_DETAIL_DATAS + MENU_REPLAY_MISSIONS)
#define MENU_REPLAY_DETAIL_DATAS      (3u)
#define MENU_REPLAY_DETAIL_RUNS       (CONTINUES + 1u)
#define MENU_REPLAY_DETAIL_MEDALS     (MENU_GAME_ARMORY_MEDALS)
#define MENU_REPLAY_DETAIL_ICONS      (MENU_GAME_ARMORY_ICONS)
#define MENU_REPLAY_DETAIL_ARROWS     (MENU_GAME_ARMORY_ARROWS)
#define MENU_REPLAY_MISSION_OFFSET    (MENU_REPLAY_DETAILS - MENU_REPLAY_MISSIONS)
#define MENU_EXTRA_TROPHIES           (48u)
#define MENU_EXTRA_FILTERS            (3u)
#define MENU_EXTRA_STATS              (27u)
#define MENU_EXTRA_OTHERS             (4u)
#define MENU_CONFIG_INPUTS            (PLAYERS)
#define MENU_PAUSE_RESUME_POSITION    (coreVector2(0.0f,0.135f))
#define MENU_PAUSE_BADGES             (BADGES - 4u)
#define MENU_SUMMARY_ARCADES          (9u)
#define MENU_SUMMARY_RUNS             (CONTINUES + 1u)
#define MENU_SUMMARY_MEDALS           (6u)
#define MENU_SUMMARY_ENTRIES          (2u)
#define MENU_SUMMARY_PARTS            (PLAYERS)
#define MENU_SUMMARY_BANNER_SPEED     (4.0f)
#define MENU_SUMMARY_BANNER_SPEED_REV (1.0f / MENU_SUMMARY_BANNER_SPEED)
#define MENU_SUMMARY_BANNER_ANIMATION (6.8f)
#define MENU_SUMMARY_SKIP_MISSION     (5.5f)
#define MENU_SUMMARY_SKIP_SEGMENT     (2.2f)
#define MENU_DEFEAT_DELAY_INTRO       (0.5f)
#define MENU_DEFEAT_DELAY_OUTRO       (1.0f)
#define MENU_DEFEAT_CONTINUES         (CONTINUES)
#define MENU_DEFEAT_BANNER_SPEED      (4.0f)
#define MENU_DEFEAT_BANNER_SPEED_REV  (1.0f / MENU_DEFEAT_BANNER_SPEED)
#define MENU_DEFEAT_BANNER_ANIMATION  (2.9f)
#define MENU_FINISH_DELAY_INTRO       (1.0f)
#define MENU_FINISH_PARTS             (PLAYERS)
#define MENU_FINISH_BANNER_SPEED      (4.0f)
#define MENU_FINISH_BANNER_SPEED_REV  (1.0f / MENU_FINISH_BANNER_SPEED)
#define MENU_FINISH_BANNER_ANIMATION  (2.9f)

STATIC_ASSERT(REPLAY_SLOTS <= MENU_REPLAY_ENTRIES)

#define MENU_BUTTON             "menu_background_black.png", "menu_background_black.png"
#define MENU_SWITCHBOX          "default_black.webp", "default_black.webp"
#define MENU_FONT_STANDARD      "keifont.ttf"
#define MENU_FONT_DYNAMIC       "dynamic_font"
#define MENU_FONT_ICON          "fontawesome.ttf"
#define MENU_FONT_STANDARD_1    MENU_FONT_STANDARD, (20u)
#define MENU_FONT_STANDARD_2    MENU_FONT_STANDARD, (25u)
#define MENU_FONT_STANDARD_3    MENU_FONT_STANDARD, (35u)
#define MENU_FONT_STANDARD_4    MENU_FONT_STANDARD, (46u)
#define MENU_FONT_STANDARD_5    MENU_FONT_STANDARD, (79u)
#define MENU_FONT_STANDARD_6    MENU_FONT_STANDARD, (58u)
#define MENU_FONT_DYNAMIC_1     MENU_FONT_DYNAMIC,  (20u)
#define MENU_FONT_DYNAMIC_2     MENU_FONT_DYNAMIC,  (25u)
#define MENU_FONT_DYNAMIC_3     MENU_FONT_DYNAMIC,  (35u)
#define MENU_FONT_DYNAMIC_4     MENU_FONT_DYNAMIC,  (46u)
#define MENU_FONT_DYNAMIC_5     MENU_FONT_DYNAMIC,  (79u)
#define MENU_FONT_ICON_1        MENU_FONT_ICON,     (20u)
#define MENU_FONT_ICON_2        MENU_FONT_ICON,     (24u)
#define MENU_FONT_ICON_3        MENU_FONT_ICON,     (30u)
#define MENU_FONT_ICON_4        MENU_FONT_ICON,     (44u)
#define MENU_OUTLINE_SMALL      (3u)
#define MENU_OUTLINE_BIG        (4u)
#define MENU_SWITCHBOX_ZOOM     (3u)

enum EMenuUpdate : coreUint8
{
    MENU_UPDATE_DEFAULT  = 0x00u,   // 
    MENU_UPDATE_NO_GROW  = 0x01u,   // 
    MENU_UPDATE_NO_SOUND = 0x02u,   // 
    MENU_UPDATE_STATIC   = 0x04u    // 
};
ENABLE_BITWISE(EMenuUpdate)

struct SLanguage final
{
    coreString sName;   // 
    coreString sPath;   // 
    coreString sFont;   // 
};


// ****************************************************************
// menu surface indices
enum ESurface : coreUint8
{
    SURFACE_EMPTY = 0u,
    SURFACE_INTRO,
    SURFACE_TITLE,
    SURFACE_MAIN,
    SURFACE_GAME,
    SURFACE_SCORE,
    SURFACE_REPLAY,
    SURFACE_EXTRA,
    SURFACE_CONFIG,
    SURFACE_PAUSE,
    SURFACE_SUMMARY,
    SURFACE_DEFEAT,
    SURFACE_FINISH,
    SURFACE_BRIDGE,
    SURFACE_CREDITS,
    SURFACE_MAX,

    SURFACE_INTRO_EMPTY = 0u,
    SURFACE_INTRO_WELCOME,
    SURFACE_INTRO_LANGUAGE,
    SURFACE_INTRO_IMPORT,
    SURFACE_INTRO_MAX,

    SURFACE_TITLE_LOGO = 0u,
    SURFACE_TITLE_FIRST,
    SURFACE_TITLE_MAX,

    SURFACE_MAIN_DEFAULT = 0u,
    SURFACE_MAIN_MAX,

    SURFACE_GAME_MAIN = 0u,
    SURFACE_GAME_ARMORY,
    SURFACE_GAME_FIRST,
    SURFACE_GAME_DEMO,
    SURFACE_GAME_MAX,

    SURFACE_SCORE_DEFAULT = 0u,
    SURFACE_SCORE_MAX,

    SURFACE_REPLAY_OVERVIEW = 0u,
    SURFACE_REPLAY_SLOTS,
    SURFACE_REPLAY_DETAILS,
    SURFACE_REPLAY_RENAME,
    SURFACE_REPLAY_MAX,

    SURFACE_EXTRA_TROPHY = 0u,
    SURFACE_EXTRA_STATS,
    SURFACE_EXTRA_OTHER,
    SURFACE_EXTRA_PASSWORD,
    SURFACE_EXTRA_CREDITS,
    SURFACE_EXTRA_MUSIC,
    SURFACE_EXTRA_MAX,

    SURFACE_CONFIG_VIDEO = 0u,
    SURFACE_CONFIG_AUDIO,
    SURFACE_CONFIG_INPUT,
    SURFACE_CONFIG_GAME,
    SURFACE_CONFIG_MAX,

    SURFACE_PAUSE_FULL = 0u,
    SURFACE_PAUSE_LIGHT,
    SURFACE_PAUSE_MAX,

    SURFACE_SUMMARY_ARCADE_1 = 0u,
    SURFACE_SUMMARY_ARCADE_2,
    SURFACE_SUMMARY_MISSION_SOLO,
    SURFACE_SUMMARY_MISSION_COOP,
    SURFACE_SUMMARY_SEGMENT_SOLO,
    SURFACE_SUMMARY_SEGMENT_COOP,
    SURFACE_SUMMARY_BEGINNING,
    SURFACE_SUMMARY_TITLE,
    SURFACE_SUMMARY_ENDING_NORMAL,
    SURFACE_SUMMARY_ENDING_SECRET,
    SURFACE_SUMMARY_MAX,

    SURFACE_DEFEAT_CONTINUE = 0u,
    SURFACE_DEFEAT_GAMEOVER,
    SURFACE_DEFEAT_REPLAY,
    SURFACE_DEFEAT_MAX,

    SURFACE_FINISH_DEFAULT = 0u,
    SURFACE_FINISH_MAX,

    SURFACE_BRIDGE_ENTER = 0u,
    SURFACE_BRIDGE_RETURN_1,
    SURFACE_BRIDGE_RETURN_2,
    SURFACE_BRIDGE_INPUT,
    SURFACE_BRIDGE_CONTINUE,
    SURFACE_BRIDGE_NEXT,
    SURFACE_BRIDGE_RESTART,
    SURFACE_BRIDGE_UNLOCK,
    SURFACE_BRIDGE_MAX
};


// ****************************************************************
// configuration entry indices
enum EEntry : coreUint8
{
    ENTRY_VIDEO_MONITOR = 0u,
    ENTRY_VIDEO_RESOLUTION,
    ENTRY_VIDEO_DISPLAYMODE,
    ENTRY_VIDEO_VSYNC,
    ENTRY_VIDEO_BRIGHTNESS,
    ENTRY_VIDEO_ANTIALIASING,
    ENTRY_VIDEO_TEXTUREFILTER,
    ENTRY_VIDEO_RENDERQUALITY,
    ENTRY_VIDEO_SHADOWQUALITY,
    ENTRY_VIDEO_WATERQUALITY,
    ENTRY_VIDEO_PARTICLEEFFECTS,
    ENTRY_VIDEO_SHAKEEFFECTS,
    ENTRY_VIDEO_FLASHEFFECTS,
    ENTRY_VIDEO_HITSTOPEFFECTS,
    ENTRY_VIDEO_CHROMAEFFECTS,
    ENTRY_VIDEO,

    ENTRY_AUDIO_GLOBALVOLUME = ENTRY_VIDEO,
    ENTRY_AUDIO_MUSICVOLUME,
    ENTRY_AUDIO_EFFECTVOLUME,
    ENTRY_AUDIO_AMBIENTVOLUME,
    ENTRY_AUDIO_MENUVOLUME,
    ENTRY_AUDIO_QUALITY,
    ENTRY_AUDIO_MODE,
    ENTRY_AUDIO_3DSOUND,
    ENTRY_AUDIO,

    ENTRY_INPUT_TYPE = ENTRY_AUDIO,
    ENTRY_INPUT_RUMBLE,
    ENTRY_INPUT_FIREMODE,
    ENTRY_INPUT_CONTROLMODE,
    ENTRY_INPUT_ACTION4,
    ENTRY_INPUT_ACTION5,
    ENTRY_INPUT_ACTION6,
    ENTRY_INPUT_ACTION7,
    ENTRY_INPUT_ACTION10,
    ENTRY_INPUT_ACTION1,
    ENTRY_INPUT_ACTION9,
    ENTRY_INPUT_ACTION2,
    ENTRY_INPUT_ACTION3,
    ENTRY_INPUT_ACTION8,
    ENTRY_INPUT_MOVEUP,
    ENTRY_INPUT_MOVELEFT,
    ENTRY_INPUT_MOVEDOWN,
    ENTRY_INPUT_MOVERIGHT,
    ENTRY_INPUT,

    ENTRY_GAME_LANGUAGE = ENTRY_INPUT,
    ENTRY_GAME_GAMEDIRECTION,
    ENTRY_GAME_MIRRORMODE,
    ENTRY_GAME_HUDDIRECTION,
    ENTRY_GAME_HUDTYPE,
    ENTRY_GAME_COMBATTEXT,
    ENTRY_GAME_BACKROTATION,
    ENTRY_GAME_BACKSPEED,
    ENTRY_GAME_UPDATEFREQ,
    ENTRY_GAME_PUREMODE,
    ENTRY_GAME_LEADERBOARD,
    ENTRY_GAME_VERSION,
    ENTRY_MAX
};


// ****************************************************************
// icon codes (UTF-8)
#define __ICON(x)            (r_cast<const coreChar*>(x))
#define ICON_SWITCH          (__ICON(u8"\u0030"))
#define ICON_MUSIC           (__ICON(u8"\uF001"))
#define ICON_CHECK           (__ICON(u8"\uF00C"))
#define ICON_TIMES           (__ICON(u8"\uF00D"))
#define ICON_GEAR            (__ICON(u8"\uF013"))
#define ICON_LOCK            (__ICON(u8"\uF023"))
#define ICON_PAUSE           (__ICON(u8"\uF04C"))
#define ICON_FORWARD         (__ICON(u8"\uF04E"))
#define ICON_ARROW_UP        (__ICON(u8"\uF062"))
#define ICON_SHARE           (__ICON(u8"\uF064"))
#define ICON_TROPHY          (__ICON(u8"\uF091"))
#define ICON_BOLT            (__ICON(u8"\uF0E7"))
#define ICON_FLOPPY_DISK     (__ICON(u8"\uF0C7"))
#define ICON_UNDO_ALT        (__ICON(u8"\uF2EA"))
#define ICON_TRASH_CAN       (__ICON(u8"\uF2ED"))
#define ICON_REDO_ALT        (__ICON(u8"\uF2F9"))
#define ICON_PEN             (__ICON(u8"\uF304"))
#define ICON_BURN            (__ICON(u8"\uF46A"))
#define ICON_FILE_ARROW_DOWN (__ICON(u8"\uF56D"))
#define ICON_FIRE_ALT        (__ICON(u8"\uF7E4"))


// ****************************************************************
// intro menu class
class CIntroMenu final : public coreMenu
{
private:
    UGuiLabel m_WelcomeText;                               // 

    coreFlow  m_fIntroTimer;                               // intro animation timer
    coreUint8 m_iIntroStatus;                              // 

    coreFlow m_fDelayTimer;                                // 

    coreMap<coreString, UGuiButton*> m_apLanguageButton;   // list with buttons for valid language files
    CScrollBox m_LanguageBox;                              // 

    CMenuNavigator m_Navigator;


public:
    CIntroMenu()noexcept;
    ~CIntroMenu()final;

    DISABLE_COPY(CIntroMenu)

    // move the intro menu
    void Move()final;

    // 
    void StartIntro();

    // 
    void ActivateFirstPlay();
};


// ****************************************************************
// title menu class
class CTitleMenu final : public coreMenu
{
private:
    UGuiObject m_GameLogo;          // game logo
    UGuiObject m_GameLogoDemo;      // 
    UGuiObject m_GameLogoKana;      // 
    UGuiObject m_Shadow;            // 

    UGuiLabel m_PromptText;         // 
    coreFlow  m_fPromptAnimation;   // 
    coreFlow  m_fPromptExpand;      // 

    UGuiLabel m_aVersionText[2];    // hard-coded version info strings 


public:
    CTitleMenu()noexcept;

    DISABLE_COPY(CTitleMenu)

    // move the title menu
    void Move()final;

    // 
    void ActivateFirstPlay();
    void DeactivateFirstPlay();
};


// ****************************************************************
// main menu class
class CMainMenu final : public coreMenu
{
private:
    UGuiButton m_StartButton;     // start button
    UGuiButton m_ScoreButton;     // score button
    UGuiButton m_ReplayButton;    // replay button
    UGuiButton m_ExtraButton;     // extra button
    UGuiButton m_ConfigButton;    // config button
    UGuiButton m_StoreButton;     // store button
    UGuiButton m_CreditsButton;   // credits button
    UGuiButton m_ExitButton;      // exit button

    CNewIndicator m_StartNew;
    CNewIndicator m_ScoreNew;
    CNewIndicator m_ReplayNew;
    CNewIndicator m_ExtraNew;
    CNewIndicator m_ConfigNew;

    CMenuNavigator m_Navigator;


public:
    CMainMenu()noexcept;

    DISABLE_COPY(CMainMenu)

    // move the main menu
    void Move()final;

    // 
    void ActivateFirstPlay();
    void DeactivateFirstPlay();

    // 
    void ActivateDemoVersion();

    // 
    inline void ResetNavigator() {m_Navigator.ResetFirst();}
};


// ****************************************************************
// game menu class
class CGameMenu final : public coreMenu
{
private:
    UGuiObject m_BackgroundMain;                                  // 
    UGuiObject m_BackgroundArmory;                                // 
    UGuiObject m_BackgroundFirst;                                 // 
    UGuiObject m_BackgroundDemo;                                  // 

    UGuiButton m_StartButtonArmory;                               // start button   
    UGuiButton m_StartButtonFirst;                                // start button   
    UGuiButton m_StartButtonDemo;                                 // start button   
    UGuiButton m_InputButtonArmory;                               // input button   
    UGuiButton m_InputButtonFirst;                                // input button   
    UGuiButton m_InputButtonDemo;                                 // input button   
    UGuiButton m_BackButtonMain;                                  // back button   
    UGuiButton m_BackButtonArmory;                                // back button   
    UGuiButton m_BackButtonFirst;                                 // back button   
    UGuiButton m_BackButtonDemo;                                  // back button   

    UGuiLabel  m_aSegmentName  [MENU_GAME_MISSIONS];              // 
    UGuiLabel  m_aSegmentNumber[MENU_GAME_MISSIONS];              // 
    UGuiObject m_aSegmentIcon  [MENU_GAME_MISSIONS];              // 
    UGuiObject m_aSegmentIconBack  [MENU_GAME_MISSIONS];              // 
    UGuiObject m_aSegmentLine  [MENU_GAME_MISSIONS];              // 

    UGuiObject m_aaSegmentTile[MENU_GAME_MISSIONS][MENU_GAME_SEGMENTS];   // 
    UGuiObject m_aaSegmentBack[MENU_GAME_MISSIONS][MENU_GAME_SEGMENTS];   // 
    UGuiObject m_aaSegmentArrow[MENU_GAME_MISSIONS][MENU_GAME_ARROWS];                // 
    UGuiObject m_aSegmentCursor[3];                               // 
    UGuiObject m_SegmentMedal;                                    // 
    UGuiObject m_aSegmentBadge    [MENU_GAME_ARMORY_BADGES];      // 
    UGuiObject m_aSegmentBadgeWave[MENU_GAME_ARMORY_BADGES];      // 
    coreUint8  m_aiSegmentSelection[2];                           // 
    coreUint8  m_iSegmentLast;                                    // 
    coreFlow   m_fSegmentTime;                                    // 
    CScrollBox m_SegmentBox;                                      // 

    UGuiLabel  m_aArcadeName[MENU_GAME_ARCADES];                  // 
    UGuiObject m_aArcadeBack[MENU_GAME_ARCADES];                  // 
    UGuiObject m_aArcadeLine[MENU_GAME_ARCADES];                  // 

    UGuiButton m_ArcadeComplete;                                  // 

    UGuiLabel  m_ArmoryHeader;                                    // 
    UGuiLabel  m_aArmoryName[MENU_GAME_ARMORIES];                 // 
    UGuiObject m_aArmoryLine[MENU_GAME_ARMORIES];                 // 

    UGuiObject m_ArmoryArea;                                      // 
    UGuiObject m_ArmoryArea2;                                     // 
    UGuiObject m_aArmoryMedal    [MENU_GAME_ARMORY_MEDALS];       // 
    UGuiObject m_aArmoryMedalBest[MENU_GAME_ARMORY_MEDALS];       // 
    UGuiObject m_ArmoryMedalBack;                                 // 
    UGuiObject m_aArmoryMedalBack2[MENU_GAME_ARMORY_MEDALS];      // 
    UGuiObject m_ArmoryFragment;                                  // 
    UGuiObject m_ArmoryFragmentBack;                              // 
    UGuiObject m_aArmoryBadge    [MENU_GAME_ARMORY_BADGES_ALL];   // 
    UGuiObject m_aArmoryBadgeWave[MENU_GAME_ARMORY_BADGES_ALL];   // 
    UGuiObject m_aArmoryBadgeBack[MENU_GAME_ARMORY_BADGES];       // 
    UGuiLabel  m_aArmoryBadgeDesc[MENU_GAME_ARMORY_BADGES];       // 
    UGuiLabel  m_aArmoryBadgeDesc2[MENU_GAME_ARMORY_BADGES][2];       // 
    UGuiObject m_aArmoryHelperBack;                               // 
    UGuiObject m_aArmoryHelper   [MENU_GAME_ARMORY_HELPERS];      // 
    UGuiObject m_aArmoryHelperWave[MENU_GAME_ARMORY_HELPERS];      //    
    UGuiObject m_aArmoryIcon     [MENU_GAME_ARMORY_ICONS];        // 
    UGuiObject m_aArmoryIconBack [MENU_GAME_ARMORY_ICONS];        // 
    UGuiObject m_aArmoryArrow    [MENU_GAME_ARMORY_ARROWS];       // 
    UGuiLabel  m_aArmoryTitle    [2];                             // 
    UGuiLabel  m_aArmoryScore    [2];                             // 
    UGuiLabel  m_aArmoryTime     [2];                             // 
    UGuiObject m_ArmoryTile;                                      // 
    UGuiObject m_ArmoryBack;                                      // 
    UGuiObject m_ArmoryIconBig;                                   // 
    UGuiObject m_ArmoryLogo;                                      // 
    UGuiLabel  m_ArmoryTrophy;                                    // 

    UGuiSwitchBox m_ArmorySelection;                              // 

    UGuiObject m_aArmoryStartArrow[2];                            // 
    UGuiLabel  m_ArmoryStartLabel;                                // 
    UGuiObject m_ArmoryStartBack;                                 // 
    coreUint8  m_iArmoryStartIndex;                               // 

    UGuiSwitchBox m_ArmoryType;                                   // 
    UGuiSwitchBox m_ArmoryMode;                                   // 
    UGuiSwitchBox m_ArmoryDifficulty;                             // 
    UGuiSwitchBox m_ArmorySpeed;                                  // 
    UGuiSwitchBox m_aArmoryShield    [MENU_GAME_PLAYERS];         // 
    UGuiSwitchBox m_aArmoryWeapon    [MENU_GAME_PLAYERS];         // 
    UGuiObject    m_aArmoryWeaponIcon[MENU_GAME_PLAYERS];         // 
    UGuiLabel     m_aArmoryPlayer    [MENU_GAME_PLAYERS];         // 
    UGuiLabel     m_aArmoryRaise     [3];                         // 
    UGuiLabel     m_ArmoryRaiseText;                              // 
    UGuiLabel     m_aArmoryCueLock[2];                            // 

    UGuiLabel  m_FirstHeader;                                     // 
    UGuiLabel  m_aFirstName[MENU_GAME_FIRSTS];                    // 
    UGuiObject m_aFirstLine[MENU_GAME_FIRSTS];                    // 

    UGuiSwitchBox m_FirstType;                                    // 
    UGuiSwitchBox m_FirstDifficulty;                              // 
    UGuiSwitchBox m_FirstSpeed;                                   // 
    UGuiSwitchBox m_aFirstShield[MENU_GAME_PLAYERS];              // 
    UGuiLabel     m_aFirstPlayer[MENU_GAME_PLAYERS];              // 
    UGuiLabel     m_aFirstRaise [3];                              // 
    UGuiLabel     m_FirstRaiseText;                               // 
    UGuiLabel     m_aFirstCueLock[2];                             // 

    UGuiLabel  m_DemoHeader;                                      // 
    UGuiLabel  m_aDemoName[MENU_GAME_DEMOS];                      // 
    UGuiObject m_aDemoLine[MENU_GAME_DEMOS];                      // 

    UGuiSwitchBox m_DemoType;                                     // 
    UGuiSwitchBox m_DemoDifficulty;                               // 
    UGuiSwitchBox m_DemoSpeed;                                    // 
    UGuiSwitchBox m_DemoStage;                                    // 
    UGuiObject    m_DemoStageIcon;                                // 
    UGuiSwitchBox m_aDemoShield[MENU_GAME_PLAYERS];               // 
    UGuiLabel     m_aDemoPlayer[MENU_GAME_PLAYERS];               // 
    UGuiLabel     m_aDemoRaise [3];                               // 
    UGuiLabel     m_DemoRaiseText;                                // 
    UGuiLabel     m_aDemoCueLock[2];                              // 

    coreUint8 m_iCurPage;                                         // 
    coreUintW m_aiCurIndex[4];                                    // 
    coreBool  m_bFromTrophy;                                      // 

    coreUint8 m_iBaseType;                                        // 
    coreUint8 m_iBaseMode;                                        // 
    coreUint8 m_iBaseDifficulty;                                  // 

    coreBool m_bFirstPlay;

    coreTexturePtr m_apFragment[FRAGMENTS];
    coreTexturePtr m_apSegment [2];

    CNewIndicator m_SpeedNew;
    CNewIndicator m_ShieldNew;
    CNewIndicator m_WeaponNew;

    CMenuNavigator m_NavigatorMain;
    CMenuNavigator m_NavigatorArmory;
    CMenuNavigator m_NavigatorFirst;
    CMenuNavigator m_NavigatorDemo;


public:
    CGameMenu()noexcept;

    DISABLE_COPY(CGameMenu)

    // move the game menu
    void Move()final;

    // 
    void ActivateFirstPlay();
    void DeactivateFirstPlay();

    // 
    void LoadValues();
    void SaveValues();

    // 
    void RetrieveStartData(coreInt32* OUTPUT piMissionID, coreUint8* OUTPUT piTakeFrom, coreUint8* OUTPUT piTakeTo, coreUint8* OUTPUT piKind)const;
    void RetrievePageData (coreUintW* OUTPUT piMissionIndex, coreUintW* OUTPUT piSegmentIndex)const;

    // 
    void SelectPrevious();
    void SelectNext    ();
    void SelectTrophy  (const coreUintW iMissionIndex, const coreUintW iSegmentIndex);

    // 
    inline const coreUint8& GetSelectedType      ()const                       {return m_ArmoryType      .GetCurValue();}
    inline const coreUint8& GetSelectedMode      ()const                       {return m_ArmoryMode      .GetCurValue();}
    inline const coreUint8& GetSelectedDifficulty()const                       {return m_ArmoryDifficulty.GetCurValue();}
    inline const coreUint8& GetSelectedShield    (const coreUintW iIndex)const {ASSERT(iIndex < MENU_GAME_PLAYERS) return m_aArmoryShield[iIndex].GetCurValue();}
    inline const coreUint8& GetSelectedWeapon    (const coreUintW iIndex)const {ASSERT(iIndex < MENU_GAME_PLAYERS) return m_aArmoryWeapon[iIndex].GetCurValue();}
    inline       coreUint8  GetSelectedSupport   (const coreUintW iIndex)const {ASSERT(iIndex < MENU_GAME_PLAYERS) return 0u;}

    // 
    inline void ResetNavigator() {/*m_NavigatorMain.ResetFirst();*/ m_NavigatorArmory.ResetFirst(); m_NavigatorFirst.ResetFirst(); m_NavigatorDemo.ResetFirst();}


private:
    // 
    void __LoadUnlocks();

    // 
    void __RefreshBase();
    void __RefreshCursor(const coreUintW iMissionIndex, const coreUintW iSegmentIndex);

    // 
    void __SelectMission(const coreUintW iMissionIndex);
    void __SelectSegment(const coreUintW iMissionIndex, const coreUintW iSegmentIndex);

    // 
    void __PrepareArcade ();
    void __PrepareMission(const coreUintW iMissionIndex);
    void __PrepareSegment(const coreUintW iMissionIndex, const coreUintW iSegmentIndex);

    // 
    coreBool __SetupInput(const coreBool bAlways);
};


// ****************************************************************
// score menu class
class CScoreMenu final : public coreMenu
{
private:
    UGuiObject m_Background;                        // 

    UGuiLabel m_Header;                             // 

    UGuiButton m_BackButton;                        // back button

    UGuiObject m_aFilterLine[MENU_SCORE_FILTERS];   // 
    UGuiObject m_FilterIcon;                        // 

    UGuiSwitchBox m_FilterMission;                  // 
    UGuiSwitchBox m_FilterSegment;                  // 
    UGuiSwitchBox m_FilterPure;                     // 
    UGuiSwitchBox m_FilterDifficulty;               // 

    UGuiLabel  m_aRank [MENU_SCORE_ENTRIES];        // 
    UGuiLabel  m_aName [MENU_SCORE_ENTRIES];        // 
    UGuiLabel  m_aTime [MENU_SCORE_ENTRIES];        // 
    UGuiLabel  m_aScore[MENU_SCORE_ENTRIES];        // 
    UGuiLabel  m_aFile [MENU_SCORE_ENTRIES];        // 
    UGuiObject m_aIcon [MENU_SCORE_ENTRIES];        // 
    UGuiObject m_aMedal[MENU_SCORE_ENTRIES];        // 
    UGuiObject m_aLine [MENU_SCORE_ENTRIES];        // 
    CScrollBox m_ScoreBox;                          // 

    UGuiLabel  m_PlayerRank;                        // 
    UGuiLabel  m_PlayerName;                        // 
    UGuiLabel  m_PlayerTime;                        // 
    UGuiLabel  m_PlayerScore;                       // 
    UGuiObject m_PlayerIcon;                        // 
    UGuiObject m_PlayerMedal;                       // 
    UGuiObject m_PlayerLine;                        // 

    UGuiSwitchBox m_PageSelection;                  // 
    UGuiLabel     m_PageText;                       // 

    UGuiLabel m_Loading;                            // 
    UGuiLabel m_LoadingPlayer;                      // 
    UGuiLabel m_Nothing;                            // 

    coreMap<coreUint8, coreUint8> m_aiCurFilter;
    coreUint8 m_iCurIndex;

    coreUint32 m_iPageOffset;                       // 
    coreUint32 m_iPageMax;                          // 
    coreBool   m_bPageChanged;                      // 
    coreUint8  m_iWorkUpload;                       // 
    coreUint8  m_iWorkDownload1;                    // 
    coreUint8  m_iWorkDownload2;                    // 
    coreUint8  m_iCurRequest;                       // 

    corePlatformFileHandle m_aiFileHandle[MENU_SCORE_ENTRIES];   // 

    coreBool m_bLimitRequest;                       // 
    coreFlow m_fLimitCooldown;                      // 

    CMenuNavigator m_Navigator;


public:
    CScoreMenu()noexcept;

    DISABLE_COPY(CScoreMenu)

    // move the score menu
    void Move()final;

    // 
    void LoadMissions();
    void LoadSegments(const coreUintW iMissionIndex);

    // 
    inline void ResetNavigator() {m_Navigator.ResetFirst();}


private:
    // 
    void __UpdateScores(const coreBool bPlayer);
    void __ResetScores();

    // 
    static void __SetWeaponIcon     (UGuiObject* OUTPUT pObject, const coreUint8 iWeapon);
    static void __SetMedalIcon      (UGuiObject* OUTPUT pObject, const coreUint8 iMedal, const coreUint8 iMedalType);
    static void __SetMedalIconArcade(UGuiObject* OUTPUT pObject, const coreUint8 (&aaiMedal)[SCORE_MISSIONS / 2u][SCORE_SEGMENTS]);
};


// ****************************************************************
// replay menu class
class CReplayMenu final : public coreMenu
{
private:
    UGuiObject m_Background;                    // 

    UGuiLabel m_Header;                         // 

    UGuiButton m_StartButton;                   // 
    UGuiButton m_DeleteButton;                  // 
    UGuiButton m_RenameButton;                  // 
    UGuiButton m_SaveButton;                    // 
    UGuiButton m_BackButtonOverview;            // 
    UGuiButton m_BackButtonDetails;             // 

    UGuiSwitchBox m_PageSelection;              // 
    UGuiLabel     m_PageText;                   // 

    UGuiLabel  m_aName [MENU_REPLAY_ENTRIES];   // 
    UGuiLabel  m_aTime [MENU_REPLAY_ENTRIES];   // 
    UGuiLabel  m_aScore[MENU_REPLAY_ENTRIES];   // 
    UGuiObject m_aLine [MENU_REPLAY_ENTRIES];   // 
    CScrollBox m_ReplayBox;                     // 

    UGuiLabel m_Nothing;                        // 

    UGuiSwitchBox m_DetailSelection;                              // 

    UGuiLabel  m_aDetailName[MENU_REPLAY_DETAILS];                // 
    UGuiObject m_aDetailLine[MENU_REPLAY_DETAILS];                // 

    UGuiObject m_DetailArea;                                      // 
    UGuiObject m_DetailArea2;                                     // 
    UGuiObject m_aDetailMedal    [MENU_REPLAY_DETAIL_MEDALS];     // 
    UGuiObject m_aDetailMedalBack[MENU_REPLAY_DETAIL_MEDALS];     // 
    UGuiObject m_aDetailIcon     [MENU_REPLAY_DETAIL_ICONS];      // 
    UGuiObject m_aDetailIconBack [MENU_REPLAY_DETAIL_ICONS];      // 
    UGuiObject m_aDetailArrow    [MENU_REPLAY_DETAIL_ARROWS];     // 
    UGuiLabel  m_DetailTitle;                                     // 
    UGuiLabel  m_DetailTitleSmall;                                // 
    UGuiLabel  m_DetailTitleSmall2;                               // 
    UGuiLabel  m_aDetailScore[2];                                 // 
    UGuiLabel  m_aDetailTime [2];                                 // 
    UGuiLabel  m_DetailOneColorClear;                             // 
    UGuiObject m_DetailOneColorClearBack;                         // 

    UGuiSwitchBox m_DetailType;                                   // 
    UGuiSwitchBox m_DetailDifficulty;                             // 
    UGuiSwitchBox m_DetailSpeed;                                  // 
    UGuiSwitchBox m_aDetailShield    [MENU_REPLAY_PLAYERS];       // 
    UGuiSwitchBox m_aDetailWeapon    [MENU_REPLAY_PLAYERS];       // 
    UGuiObject    m_aDetailWeaponIcon[MENU_REPLAY_PLAYERS];       // 
    UGuiLabel     m_aDetailData[MENU_REPLAY_DETAIL_DATAS];        // 
    UGuiLabel     m_aaDetailRun[MENU_REPLAY_MISSIONS][MENU_REPLAY_DETAIL_RUNS];

    UGuiObject m_aDetailStartArrow[2];                            // 
    UGuiLabel  m_DetailStartLabel;                                // 
    UGuiObject m_DetailStartBack;                                 // 
    coreUint8  m_iDetailStartIndex;                               // 

    CScrollBox m_DetailBox;                                       // 

    UGuiLabel m_RenameHeader;                  // 

    coreList<CReplay::SInfo> m_aInfoList;      // 
    coreUintW m_iSelected;                     // 
    coreUintW m_iOverwrite;                    // 
    coreBool  m_bDelete;                       // 
    coreBool  m_bRename;                       // 
    coreBool  m_bSave;                         // 
    coreBool  m_bReturn;                       // 
    coreBool  m_bDownloaded;                   // 

    coreUint32 m_iPageOffset;                  // 
    coreUint32 m_iPageMax;                     // 
    coreBool   m_bPageChanged;                 // 

    CMenuNavigator m_NavigatorOverview;
    CMenuNavigator m_NavigatorDetails;


public:
    CReplayMenu()noexcept;

    DISABLE_COPY(CReplayMenu)

    // move the replay menu
    void Move()final;

    // 
    void LoadOverview();
    void LoadDetails(const coreUintW iIndex);
    void LoadDownload();

    // 
    void SelectPrevious();
    void SelectNext    ();

    // 
    inline void ResetNavigator() {m_NavigatorOverview.AssignFirst(m_aLine[0].IsEnabled(CORE_OBJECT_ENABLE_ALL) ? s_cast<coreObject2D*>(&m_aLine[0]) : &m_PageSelection); m_NavigatorOverview.ResetFirst(); m_NavigatorDetails.ResetFirst();}

    // 
    static void HandleSaveError(const std::function<void(coreInt32)> nCallback);


private:
    // 
    void __UpdateFiles();
    void __UpdateList(const coreBool bReset);
    void __UpdateSelection();

    // 
    void __UpdateDownloaded(const coreBool bDownloaded);

    // 
    void __MarkSaved();

    // 
    static coreUint32 __GetTotalScore(const CReplay::SHeader& oHeader);

    // 
    static const coreChar* __PrintWithName(const coreHashString sLanguageKey, const coreChar* pcName);
};


// ****************************************************************
// extra menu class
class CExtraMenu final : public coreMenu
{
private:
    UGuiObject m_Background;                          // 

    UGuiButton m_TrophyTab;                           // 
    UGuiButton m_StatsTab;                            // 
    UGuiButton m_OtherTab;                            // 

    UGuiButton m_BackButton;                          // back button

    UGuiLabel  m_SummaryName;                         // 
    UGuiLabel  m_SummaryValue;                        // 
    UGuiObject m_SummaryLine;                         // 

    UGuiLabel  m_CueTrophy;                           // 

    UGuiLabel  m_aTrophyName [MENU_EXTRA_TROPHIES];   // 
    UGuiLabel  m_aaTrophyDesc[MENU_EXTRA_TROPHIES][2];   // 
    UGuiLabel  m_aTrophyCheck[MENU_EXTRA_TROPHIES];   // 
    UGuiButton m_aTrophyArrow[MENU_EXTRA_TROPHIES];   // 
    UGuiObject m_aTrophyTile [MENU_EXTRA_TROPHIES];   // 
    UGuiObject m_aTrophyBack [MENU_EXTRA_TROPHIES];   // 
    UGuiObject m_aTrophyLine [MENU_EXTRA_TROPHIES];   // 
    CScrollBox m_TrophyBox;                           // 

    UGuiObject m_aFilterLine[MENU_EXTRA_FILTERS];     // 
    UGuiObject m_FilterIcon;                          // 

    UGuiSwitchBox m_FilterMission;                    // 
    UGuiSwitchBox m_FilterSegment;                    // 
    UGuiSwitchBox m_FilterType;                       // 
    UGuiSwitchBox m_FilterDifficulty;                 // 

    UGuiLabel  m_aStatsName [MENU_EXTRA_STATS];       // 
    UGuiLabel  m_aStatsValue[MENU_EXTRA_STATS];       // 
    UGuiObject m_aStatsLine [MENU_EXTRA_STATS];       // 
    CScrollBox m_StatsBox;                            // 

    UGuiLabel  m_aOtherName[MENU_EXTRA_OTHERS];       // 
    UGuiObject m_aOtherLine[MENU_EXTRA_OTHERS];       // 

    UGuiButton    m_Password;                         // 
    UGuiButton    m_Credits;                          // 
    UGuiButton    m_Music;                            // 
    UGuiSwitchBox m_Style;                            // 

    UGuiObject m_StylePreview;                        // 
    UGuiLabel  m_NoLeaderboards;                      // 

    UGuiLabel m_PasswordHeader;                       // 

    coreMap<coreUint8, coreUint8> m_aiCurFilter;
    coreUint8 m_iCurIndex;

    CSave::SLocalStats m_Stats;

    coreUintW m_iTrophyMission;
    coreUintW m_iTrophySegment;

    CNewIndicator m_OtherNew;
    CNewIndicator m_MusicBoxNew;
    CNewIndicator m_RenderStyleNew;

    CMenuNavigator m_Navigator;


public:
    CExtraMenu()noexcept;

    DISABLE_COPY(CExtraMenu)

    // move the extra menu
    void Move()final;

    // 
    void LoadTrophies();
    void LoadMissions();
    void LoadSegments(const coreUintW iMissionIndex);

    // 
    void SetSelectedTrophy(const coreUintW   iMissionIndex,  const coreUintW   iSegmentIndex);
    void GetSelectedTrophy(coreUintW* OUTPUT piMissionIndex, coreUintW* OUTPUT piSegmentIndex)const;

    // 
    inline void ResetNavigator() {m_Navigator.ResetFirst();}


private:
    // 
    void __UpdateStats();

    // 
    const CSave::SLocalStats& __PrepareStats(const coreUint8 iTypeValue, const coreUint8 iModeValue, const coreUint8 iDifficultyValue, const coreUint8 iMissionValue, const coreUint8 iSegmentValue);
};


// ****************************************************************
// config menu class
class CConfigMenu final : public coreMenu
{
private:
    // 
    struct SPlayerInput final
    {
        UGuiLabel     oHeader;                            // 
        UGuiSwitchBox oType;                              // 
        UGuiSwitchBox oRumble;                            // 
        UGuiSwitchBox oFireMode;                          // 
        UGuiSwitchBox oControlMode;                       // 
        UGuiButton    oMoveUp;                            // 
        UGuiButton    oMoveLeft;                          // 
        UGuiButton    oMoveDown;                          // 
        UGuiButton    oMoveRight;                         // 
        UGuiButton    aAction[INPUT_KEYS_ACTION];         // 
        CFigure       oFigureMoveUp;                      // 
        CFigure       oFigureMoveLeft;                    // 
        CFigure       oFigureMoveDown;                    // 
        CFigure       oFigureMoveRight;                   // 
        CFigure       aFigureAction[INPUT_KEYS_ACTION];   // 
        CFigure       oFigureStickL;                      // 
        CFigure       oFigureStickR;                      // 
    };


private:
    UGuiObject m_Background;                             // 

    UGuiButton m_VideoTab;                               // 
    UGuiButton m_AudioTab;                               // 
    UGuiButton m_InputTab;                               // 
    UGuiButton m_GameTab;                                // 

    UGuiButton m_SaveButton;                             // save button
    UGuiButton m_DiscardButton;                          // discard button
    UGuiButton m_InputButton;                            // input button
    UGuiButton m_BackButton;                             // back button

    UGuiLabel  m_aLabel[ENTRY_MAX];                      // 
    UGuiObject m_aLine [ENTRY_MAX];                      // 

    UGuiLabel       m_Description;                       // 
    const coreChar* m_apcDescKey[ENTRY_MAX];             // 

    UGuiSwitchBox m_Monitor;                             // 
    UGuiSwitchBox m_Resolution;                          // 
    UGuiSwitchBox m_DisplayMode;                         // 
    UGuiSwitchBox m_Vsync;                               // 
    UGuiSwitchBox m_Brightness;                          // 
    UGuiSwitchBox m_AntiAliasing;                        // 
    UGuiSwitchBox m_TextureFilter;                       // 
    UGuiSwitchBox m_RenderQuality;                       // 
    UGuiSwitchBox m_ShadowQuality;                       // 
    UGuiSwitchBox m_WaterQuality;                        // 
    UGuiSwitchBox m_ParticleEffects;                     // 
    UGuiSwitchBox m_ShakeEffects;                        // 
    UGuiSwitchBox m_FlashEffects;                        // 
    UGuiSwitchBox m_HitStopEffects;                      // 
    UGuiSwitchBox m_ChromaEffects;                       // 
    UGuiSwitchBox m_GlobalVolume;                        // 
    UGuiSwitchBox m_MusicVolume;                         // 
    UGuiSwitchBox m_EffectVolume;                        // 
    UGuiSwitchBox m_AmbientVolume;                       // 
    UGuiSwitchBox m_MenuVolume;                          // 
    UGuiSwitchBox m_AudioQuality;                        // 
    UGuiSwitchBox m_AudioMode;                           // 
    UGuiSwitchBox m_3DSound;                             // 
    UGuiSwitchBox m_Language;                            // 
    UGuiSwitchBox m_GameDirection;                       // 
    UGuiSwitchBox m_MirrorMode;                          // 
    UGuiSwitchBox m_HudDirection;                        // 
    UGuiSwitchBox m_HudType;                             // 
    UGuiSwitchBox m_CombatText;                          // 
    UGuiSwitchBox m_BackRotation;                        // 
    UGuiSwitchBox m_BackSpeed;                           // 
    UGuiSwitchBox m_UpdateFreq;                          // 
    UGuiSwitchBox m_PureMode;                            // 
    UGuiSwitchBox m_Leaderboard;                         // 
    UGuiSwitchBox m_Version;                             // 

    SPlayerInput m_aInput[MENU_CONFIG_INPUTS];           // 
    UGuiButton   m_SwapInput;                            //

    UGuiLabel m_aCueInput[INPUT_KEYS];                   // 
    UGuiLabel m_aCueRota [2];                            // 
    UGuiLabel m_aCueLock [5];                            // 

    CScrollBox m_VideoBox;                               // 
    CScrollBox m_InputBox;                               // 

    coreUintW                      m_iCurMonitorIndex;   // 
    coreMap<coreUintW, coreString> m_asCurResolution;    // 

    coreUintW m_iMonitorNum;                             // 
    coreUintW m_iJoystickNum;                            // 

    CNewIndicator m_GameNew;                             // 
    CNewIndicator m_MirrorModeNew;                       // 

    CMenuNavigator m_Navigator;                          // 


public:
    CConfigMenu()noexcept;

    DISABLE_COPY(CConfigMenu)

    // move the config menu
    void Move()final;

    // 
    void CheckValues();
    void LoadValues();
    void SaveValues();

    // 
    void ResetNavigator();

    // convert input key to readable string                 
    static void PrintFigure(CFigure* OUTPUT pFigure, const coreUint8 iType, const coreInt16 iKey);


private:
    // 
    void __UpdateBrightness();
    void __UpdateRenderQuality();
    void __UpdateShadowQuality();
    void __UpdateWaterQuality();
    void __UpdateVolume();
    void __UpdateLanguage();
    void __UpdateBackSpeed();
    void __UpdatePureModeBase();
    void __UpdatePureMode();
    void __UpdateInterface();

    // 
    void __LoadMonitors();
    void __LoadResolutions(const coreUintW iMonitorIndex);
    void __LoadFrequencies(const coreUintW iMonitorIndex);
    void __LoadInputs();
    void __LoadUnlocks();

    // 
    void __RefreshManual();
    void __RefreshTabs();

    // 
    coreVector2 __RetrieveCurResolution()const;

    // 
    coreBool __SetupInput();

    // 
    inline UGuiButton& __RetrieveInputButton     (const coreUintW iPlayerIndex, const coreUintW iKeyIndex) {ASSERT((iPlayerIndex < MENU_CONFIG_INPUTS) && (iKeyIndex < INPUT_KEYS)) return *((&m_aInput[iPlayerIndex].oMoveUp)                                         + iKeyIndex);}
    inline CFigure&    __RetrieveInputFigure     (const coreUintW iPlayerIndex, const coreUintW iKeyIndex) {ASSERT((iPlayerIndex < MENU_CONFIG_INPUTS) && (iKeyIndex < INPUT_KEYS)) return *((&m_aInput[iPlayerIndex].oFigureMoveUp)                                   + iKeyIndex);}
    inline coreInt16&  __RetrieveInputCurValue   (const coreUintW iPlayerIndex, const coreUintW iKeyIndex) {ASSERT((iPlayerIndex < INPUT_TYPES)        && (iKeyIndex < INPUT_KEYS)) return *((&g_CurConfig.Input.aSet[g_CurConfig.Input.aiType[iPlayerIndex]].iMoveUp) + iKeyIndex);}
    inline coreInt16&  __RetrieveInputDirCurValue(const coreUintW iType,        const coreUintW iKeyIndex) {ASSERT((iType        < INPUT_SETS)         && (iKeyIndex < INPUT_KEYS)) return *((&g_CurConfig.Input.aSet[iType].iMoveUp)                                  + iKeyIndex);}
    inline coreInt16&  __RetrieveInputDirOldValue(const coreUintW iType,        const coreUintW iKeyIndex) {ASSERT((iType        < INPUT_SETS)         && (iKeyIndex < INPUT_KEYS)) return *((&g_OldConfig.Input.aSet[iType].iMoveUp)                                  + iKeyIndex);}

    // 
    static inline coreFloat __VolumeToFloat(const coreUint8 iVolume) {return I_TO_F(iVolume) * 0.01f;}
    static inline coreUint8 __VolumeToUint8(const coreFloat fVolume) {return F_TO_UI(ROUND(CLAMP01(fVolume) * 20.0f) * 5.0f);}

    // 
    static inline coreUint8 __ShakeToUint8(const coreInt16 iShake) {return coreUint8(iShake  / 5 + 40);}
    static inline coreInt16 __ShakeToInt16(const coreUint8 iShake) {return coreInt16(iShake) * 5 - 200;}
};


// ****************************************************************
// pause menu class
class CPauseMenu final : public coreMenu
{
private:
    UGuiButton m_ResumeButton;                        // resume button
    UGuiButton m_RestartButton;                       // restart button
    UGuiButton m_ConfigButton;                        // config button
    UGuiButton m_ExitButton;                          // exit button

    UGuiObject m_aBadge     [MENU_PAUSE_BADGES];      // 
    UGuiObject m_aBadgeWave [MENU_PAUSE_BADGES];      // 
    UGuiObject m_aBadgeBack [MENU_PAUSE_BADGES];      // 
    UGuiLabel  m_aaBadgeDesc[MENU_PAUSE_BADGES][2];   // 

    UGuiObject m_Trophy;                              // 
    UGuiObject m_TrophyWave;                          // 
    UGuiObject m_TrophyBack;                          // 
    UGuiLabel  m_TrophyMark;                          // 
    UGuiLabel  m_aTrophyDesc[2];                      // 

    CMenuNavigator m_Navigator;


public:
    CPauseMenu()noexcept;

    DISABLE_COPY(CPauseMenu)

    // move the pause menu
    void Move()final;

    // 
    void LoadDescriptions();

    // 
    void ActivateFirstPlay();
    void DeactivateFirstPlay();

    // 
    void ResetNavigator();
};


// ****************************************************************
// summary menu class
class CSummaryMenu final : public coreMenu
{
private:
    // 
    enum ESummaryState : coreUint8
    {
        SUMMARY_INTRO   = 0u,
        SUMMARY_SKIPPED = 1u,
        SUMMARY_WAIT    = 2u,
        SUMMARY_OUTRO   = 3u
    };


private:
    UGuiObject m_BackgroundMain;                                    // 
    UGuiObject m_BackgroundCoop;                                    // 

    UGuiButton m_NextButton;                                        // next button
    UGuiButton m_AgainButton;                                       // again button
    UGuiButton m_ExitButton;                                        // exit button

    UGuiLabel m_aTitle[2];                                          // 

    coreFullscreen m_ArcadeLayer;                                   // 
    UGuiLabel      m_ArcadeHeader;                                  // 

    UGuiLabel  m_aArcadeName         [MENU_SUMMARY_ARCADES];              // 
    UGuiLabel  m_aaArcadeScoreRun    [MENU_SUMMARY_ARCADES][MENU_SUMMARY_RUNS];   // 
    UGuiLabel  m_aArcadeScore        [MENU_SUMMARY_ARCADES];   // 
    UGuiLabel  m_aArcadeTime         [MENU_SUMMARY_ARCADES];              // 
    UGuiObject m_aArcadeIcon         [MENU_SUMMARY_ARCADES];              // 
    UGuiObject m_aArcadeIconBack     [MENU_SUMMARY_ARCADES];              // 
    UGuiObject m_aArcadeMedalMission [MENU_SUMMARY_ARCADES];
    UGuiObject m_aaArcadeMedalSegment[MENU_SUMMARY_ARCADES][MENU_SUMMARY_MEDALS];
    UGuiObject m_aArcadeLine         [MENU_SUMMARY_ARCADES];              // 

    UGuiLabel  m_aArcadeSum[MENU_SUMMARY_RUNS];                     // 
    UGuiLabel  m_aArcadeTotalName[2];
    UGuiLabel  m_aArcadeTotalBest[2];
    UGuiLabel  m_ArcadeTotalScore;
    UGuiLabel  m_ArcadeTotalTime;
    UGuiLabel  m_ArcadeOptions;
    UGuiObject m_ArcadeTotalMedal;

    UGuiObject m_aContinueImage[MENU_SUMMARY_RUNS];                 // 

    UGuiLabel  m_aHeader[2];                                        // 
    UGuiObject m_Icon;                                              // 

    UGuiObject m_MedalMission;                                      // 
    UGuiObject m_aMedalSegment[MENU_SUMMARY_MEDALS];                // 

    UGuiLabel m_aName [MENU_SUMMARY_ENTRIES];                       // 
    UGuiLabel m_aValue[MENU_SUMMARY_ENTRIES];                       // 
    UGuiLabel m_aaPart[MENU_SUMMARY_ENTRIES][MENU_SUMMARY_PARTS];   // 

    UGuiLabel m_TotalName;                                          // 
    UGuiLabel m_TotalValue;                                         // 
    UGuiLabel m_aTotalPart[MENU_SUMMARY_PARTS];                     // 
    UGuiLabel m_TotalBest;                                          // 

    UGuiLabel m_Raise;

    coreUint32 m_iFinalValue;                                       // (just for display) 
    coreUint32 m_aiFinalPart [MENU_SUMMARY_PARTS];                  // (just for display) 
    coreUint32 m_aiApplyBonus[MENU_SUMMARY_PARTS];                  // 
    coreUint8  m_aiApplyMedal[MENU_SUMMARY_PARTS];                  // 

    coreFloat m_fOtherTime;
    coreInt32 m_iOtherShift;
    coreUint8 m_iOtherNumMission;
    coreUint8 m_iOtherNumMedal;
    coreUint8 m_iOtherStart;


#define MENU_SUMMARY_ENTRIES_SEGMENT (2u)
#define MENU_SUMMARY_SIDES (2u)
#define MENU_SUMMARY_BADGES (BADGES - 4u)

    UGuiLabel m_aSegmentName [MENU_SUMMARY_ENTRIES_SEGMENT];                       // 
    UGuiLabel m_aaSegmentValue[MENU_SUMMARY_ENTRIES_SEGMENT][MENU_SUMMARY_SIDES];                       // 
    UGuiLabel m_aaSegmentPart[MENU_SUMMARY_ENTRIES_SEGMENT][MENU_SUMMARY_PARTS];   // 
    
    UGuiLabel m_aSegmentShift[MENU_SUMMARY_SIDES];                       // 
    
    UGuiObject m_SegmentMedal;
    
    UGuiObject m_aSegmentBadge    [MENU_SUMMARY_BADGES];
    UGuiObject m_aSegmentBadgeWave[MENU_SUMMARY_BADGES];
    
    UGuiLabel m_SegmentRaise;
    
    coreUint8 m_iSelection;
    
    
    UGuiLabel m_aPerfect[2];
    UGuiLabel m_aRecord[6];   // TODO 1: one too much (from max series)
    coreFlow  m_afSignalTime[2];
    coreUint8 m_iSignalActive;
    

    coreFlow  m_fIntroTimer;                                        // 
    coreFlow  m_fOutroTimer;                                        // 
    coreFloat m_fTimeShift;                                         // 

    coreFloat m_fFinalSpinOld;                                      // 

    ESummaryState m_eState;                                         // 
    coreBool m_bHasReplay;

    CMenuNavigator m_Navigator;


public:
    CSummaryMenu()noexcept;

    DISABLE_COPY(CSummaryMenu)

    // render and move the summary menu
    void Render()final;
    void Move  ()final;

    // 
    void ShowArcade();
    void ShowMission();
    void ShowSegment();
    void ShowBeginning();
    void ShowEndingNormal();
    void ShowEndingSecret();

    // 
    void SetHighlightColor(const coreVector3 vColor);


private:
    // 
    void __SetMedalMission(const coreUint8 iMedal);
    void __SetMedalSegment(const coreUintW iIndex, const coreUint8 iMedal);

    // 
    void __ApplyDeferred();

    // 
    void __ResetState();
};


// ****************************************************************
// defeat menu class
class CDefeatMenu final : public coreMenu
{
private:
    // 
    enum EDefeatState : coreUint8
    {
        DEFEAT_INTRO = 0u,
        DEFEAT_WAIT  = 1u,
        DEFEAT_BURST = 2u,
        DEFEAT_OUTRO = 3u
    };


private:
    UGuiObject m_Background;                              // 

    UGuiLabel  m_GameOverText;                            // 
    UGuiLabel  m_ContinueText;                            // 
    UGuiLabel  m_ContinueTimer;                           // 
    UGuiObject m_aContinueImage[MENU_DEFEAT_CONTINUES];   // 

    coreFlow m_fCountdown;                                // 
    coreFlow m_fBurst;                                    // 

    coreFlow m_fIntroTimer;                               // 
    coreFlow m_fOutroTimer;                               // 

    EDefeatState m_eState;                                // 


public:
    CDefeatMenu()noexcept;

    DISABLE_COPY(CDefeatMenu)

    // render and move the defeat menu
    void Render()final;
    void Move  ()final;

    // 
    void ShowContinue();
    void ShowGameOver();
    void ShowReplay();


private:
    // 
    void __ResetState();
};


// ****************************************************************
// finish menu class
class CFinishMenu final : public coreMenu
{
private:
    // 
    enum EFinishState : coreUint8
    {
        FINISH_INTRO = 0u,
        FINISH_WAIT  = 1u,
        FINISH_OUTRO = 2u
    };


private:
    UGuiObject m_Background;                     // 

    UGuiLabel m_ThankYouText;                    // 

    UGuiLabel m_TotalName;                       // 
    UGuiLabel m_TotalValue;                      // 
    UGuiLabel m_aTotalPart[MENU_FINISH_PARTS];   // 

    UGuiButton m_StoreButton;                    // store button
    UGuiButton m_ExitButton;                     // exit button

    coreFlow m_fIntroTimer;                      // 
    coreFlow m_fOutroTimer;                      // 

    EFinishState m_eState;                       // 

    CMenuNavigator m_Navigator;


public:
    CFinishMenu()noexcept;

    DISABLE_COPY(CFinishMenu)

    // render and move the finish menu
    void Render()final;
    void Move  ()final;

    // 
    void ShowThankYou();

    // 
    void SetHighlightColor(const coreVector3 vColor);
    // TODO 1: this menu is handling score and replay saving


private:
    // 
    void __ResetState();
};


// ****************************************************************
// bridge menu class
class CBridgeMenu final : public coreMenu
{
private:
    UGuiLabel m_InputHeader;       // 

    UGuiLabel  m_UnlockHeader;     // 
    UGuiLabel  m_UnlockName;       // 
    UGuiLabel  m_aUnlockDesc[2];   // 
    UGuiObject m_UnlockIcon;       // 
    UGuiObject m_UnlockBack;       // 

    coreFlow m_fReturnTime;        // 
    coreBool m_bReturnState;       // 

    coreUint8 m_iTarget;           // 
    coreBool  m_bPaused;           // 
    coreBool  m_bFade;             // 

    coreUintW m_iUnlockIndex;      // 
    coreFlow  m_fUnlockTime;       // 
    coreUint8 m_iUnlockState;      // 


public:
    CBridgeMenu()noexcept;

    DISABLE_COPY(CBridgeMenu)

    // move the bridge menu
    void Move()final;

    // 
    void EnterGame  (const coreBool bFade);
    void ReturnMenu (const coreUint8 iTarget, const coreBool bPaused, const coreBool bFade);
    void UseContinue();
    void UseNext    ();
    void UseRestart (const coreBool bPaused);

    // 
    void     ShowUnlocks(const coreFloat fTimeOffset = 0.0f);
    coreBool HasUnlocks();
    void     ApplyUnlocks();

    // 
    void SetHighlightColor(const coreVector3 vColor);

    // 
    inline coreUint8 GetTarget()const {return m_iTarget;}
    inline coreBool  GetPaused()const {return m_bPaused;}


private:
    // 
    void __ResetState();
};


// ****************************************************************
// primary menu class
class CMenu final : public coreMenu, public coreResourceRelation
{
private:
    // 
    struct SButtonData final
    {
        coreVector2 vPosition;    // 
        coreVector2 vSize;        // 
        coreVector2 vTexOffset;   // 
        coreFlow    fTime;        // 
        coreBool    bGrow;        // 
    };


private:
    CIntroMenu   m_IntroMenu;            // intro menu object
    CTitleMenu   m_TitleMenu;            // title menu object
    CMainMenu    m_MainMenu;             // main menu object
    CGameMenu    m_GameMenu;             // game menu object
    CScoreMenu   m_ScoreMenu;            // score menu object
    CReplayMenu  m_ReplayMenu;           // replay menu object
    CExtraMenu   m_ExtraMenu;            // extra menu object
    CConfigMenu  m_ConfigMenu;           // config menu object
    CPauseMenu   m_PauseMenu;            // pause menu object
    CSummaryMenu m_SummaryMenu;          // summary menu object
    CDefeatMenu  m_DefeatMenu;           // defeat menu object
    CFinishMenu  m_FinishMenu;           // finish menu object
    CBridgeMenu  m_BridgeMenu;           // bridge menu object

    CMsgBox      m_MsgBox;               // message box overlay
    CTooltip     m_Tooltip;              // tooltip overlay
    CArcadeInput m_ArcadeInput;          // 
    CCreditRoll  m_CreditRoll;           // 
    CMusicBox    m_MusicBox;             // 

    coreFullscreen m_PauseLayer;         // 
    coreUint32     m_iPauseFrame;        // 

    UGuiLabel m_NoticeSave;              // 
    coreFlow  m_fNoticeSaveTime;         // 
    coreBool  m_bNoticeSavePrevent;      // 

    coreFrameBuffer m_aFrameBuffer[3];   // 
    coreObject2D    m_MixObject;         // 
    
    coreUint8 iForceA;
    coreUint8 iForceB;

    coreTimer m_TransitionTime;          // 
    coreUint8 m_iTransitionState;        // 
    coreMenu* m_pTransitionMenu;         // 

    coreMapStr<coreFontPtr> m_apFontMap;
    
    coreFlow m_fVolume;
    
    CInterface m_Interface;
    coreFlow   m_fInterfaceAlpha;

    static coreVector3 s_vHighlightColor;       // 
    static coreVector3 s_vButtonColor;       // 
    
    static coreMap<const void*, coreButton*> s_apCurButton;
    static coreMap<const void*, coreButton*> s_apNewButton;
    static UGuiButton* s_pCurTab;
    static UGuiButton* s_pNewTab;
    static UGuiObject* s_pCurLine;
    static UGuiObject* s_pNewLine;
    
    static coreMap<const void*, SButtonData> s_aButtonData;


public:
    CMenu()noexcept;
    ~CMenu()final;

    DISABLE_COPY(CMenu)

    // render and move the menu
    void Render()final;
    void Move  ()final;

    // access special menu overlays
    inline CMsgBox*      GetMsgBox     () {return &m_MsgBox;}
    inline CTooltip*     GetTooltip    () {return &m_Tooltip;}
    inline CArcadeInput* GetArcadeInput() {return &m_ArcadeInput;}
    inline CCreditRoll*  GetCreditRoll () {return &m_CreditRoll;}
    inline CMusicBox*    GetMusicBox   () {return &m_MusicBox;}

    // 
    coreBool IsPaused()const;
    coreBool IsPausedWithStep();
    inline void InvokePauseStep() {m_iPauseFrame = Core::System->GetCurFrame();}

    // 
    coreBool NeedsCursor()const;

    // 
    void ShiftSurface(coreMenu* OUTPUT pMenu, const coreUint8 iNewSurface, const coreFloat fSpeed, const coreUint8 iSound);
    inline coreBool IsShifting()const {return m_TransitionTime.GetStatus();}
    inline const coreTimer& GetShifting()const {return m_TransitionTime;}

    // 
    void SetHighlightColor(const coreVector3 vColor);
    void SetButtonColor(const coreVector3 vColor);
   
    
    inline const coreVector3& GetHighlightColor()const {return s_vHighlightColor;}
    inline const coreVector3& GetButtonColor()const {return s_vButtonColor;}
    
    inline CInterface* GetInterface() {return &m_Interface;}
    
    inline void PreventSaveText() {m_bNoticeSavePrevent = true;}

    // 
    coreBool SetTextWithFont          (coreLabel* OUTPUT pLabel, const coreChar* pcText);
    coreBool CheckTextWithDynamicFont (const coreChar* pcText);
    coreBool CheckTextWithStandardFont(const coreChar* pcText);

    // 
    coreFloat GetVolume()const;

    // 
    static void UpdateLanguageFont();
    static const coreList<SLanguage>& GetLanguageList();
    
    static void ClearScreen();
    
    static const coreChar* GetMissionLetters(const coreUintW iMissionIndex);
    static const coreChar* GetSegmentLetters(const coreUintW iMissionIndex, const coreUintW iSegmentIndex);
    
    static const coreChar* GetStoreText();
    static void            OpenStoreLink();

    // menu helper routines
    static void UpdateButton        (coreButton*    OUTPUT pButton, const void* pMenu, const coreBool bFocused, const coreVector3 vFocusColor,   const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateButton        (coreButton*    OUTPUT pButton, const void* pMenu, const coreBool bFocused,                                  const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateTab           (UGuiButton*    OUTPUT pTab, const coreBool bLocked, const coreBool bFocused, const coreVector3 vFocusColor, const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateTab           (UGuiButton*    OUTPUT pTab, const coreBool bLocked, const coreBool bFocused,                                const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateSwitchBox     (UGuiSwitchBox* OUTPUT pSwitchBox,                                                                           const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateLine          (UGuiObject*    OUTPUT pLine, const coreBool bInteract, const coreVector3 vFocusColor,                       const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateLine          (UGuiObject*    OUTPUT pLine, const coreBool bInteract,                                                      const EMenuUpdate eUpdate = MENU_UPDATE_DEFAULT);
    static void UpdateAnimateProgram(UGuiObject*    OUTPUT pObject);
    static void ApplyMedalTexture   (UGuiObject*    OUTPUT pObject, const coreUint8 iMedal, const coreUint8 iMedalType, const coreBool bHide);
    static void ChangeTab           (coreMenu*      OUTPUT pMenu, const coreUint8 iNewSurface);
    
    static void ClearButtonTime(UGuiButton* OUTPUT pButton);


private:
    // reset with the resource manager
    void __Reset(const coreResourceReset eInit)final;

    // 
    void __StartGame();
    void __EndGame();
};


#endif // _P1_GUARD_MENU_H_