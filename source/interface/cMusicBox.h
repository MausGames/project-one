///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_MUSICBOX_H_
#define _P1_GUARD_MUSICBOX_H_

// TODO 3: volume control


// ****************************************************************
// music box definitions
#define MUSIC_TRACKS  (ARRAY_SIZE(g_aMusicTrack))   // 
#define MUSIC_ICONS   (3u)                          // 
#define MUSIC_DEFAULT (0u)                          // 

struct SMusicTrack final
{
    const coreChar* pcArtist;      // 
    const coreChar* pcTitle;       // 
    const coreChar* pcContext;     // 
    const coreChar* pcFile;        // 
    coreVector3     vColor;        // 
    coreInt32       iBackground;   // 
};

static constexpr SMusicTrack g_aMusicTrack[] =
{
    {"Tim Beek",       "Tech Background",                       "",             "menu",             CDarkBackground   ::Color, 0},
    {"Isao Yamaguchi", "Melty",                                 "INTRO",        "mission_00_intro", CCloudBackground  ::Color, CCloudBackground  ::ID},
    {"Isao Yamaguchi", "Lonesome Stranger",                     "VIRIDO",       "mission_01_intro", CGrassBackground  ::Color, CGrassBackground  ::ID},
    {"Isao Yamaguchi", "2NEONS II",                             "NEVO",         "mission_02_intro", CSeaBackground    ::Color, CSeaBackground    ::ID},
    {"Isao Yamaguchi", "Ready to kick your \u2217\u2217\u2217", "HARENA",       "mission_03_intro", CDesertBackground ::Color, CDesertBackground ::ID},
    {"Isao Yamaguchi", "Eyes on Darkness",                      "RUTILUS",      "mission_04_intro", CSpaceBackground  ::Color, CSpaceBackground  ::ID},
    {"Isao Yamaguchi", "The Reverse of Destruction",            "GELU",         "mission_05",       CVolcanoBackground::Color, CVolcanoBackground::ID},
    {"Isao Yamaguchi", "Algebraic Love",                        "CALOR",        "mission_06_intro", CSnowBackground   ::Color, CSnowBackground   ::ID},
    {"Isao Yamaguchi", "The Pale of World",                     "MUSCUS",       "mission_07_intro", CMossBackground   ::Color, CMossBackground   ::ID},
    {"Andrew Sitkov",  "Be Faster",                             "SHINAI",       "boss_00",          CCloudBackground  ::Color, CCloudBackground  ::ID},
    {"Andrew Sitkov",  "Time For Action",                       "TORUS",        "boss_01",          CGrassBackground  ::Color, CGrassBackground  ::ID},
    {"Andrew Sitkov",  "No Way Back",                           "LEVIATHAN",    "boss_02",          CSeaBackground    ::Color, CSeaBackground    ::ID},
    {"Andrew Sitkov",  "Can't Stop Me",                         "TIGER MK-III", "boss_03",          CDesertBackground ::Color, CDesertBackground ::ID},
    {"Andrew Sitkov",  "Unbreakable",                           "MESSIER 87",   "boss_04",          CSpaceBackground  ::Color, CSpaceBackground  ::ID},
    {"Andrew Sitkov",  "Let's Rock",                            "CHOL",         "boss_05",          CVolcanoBackground::Color, CVolcanoBackground::ID},
    {"Andrew Sitkov",  "Rage Machine",                          "ZEROTH",       "boss_06",          CSnowBackground   ::Color, CSnowBackground   ::ID},
    {"Andrew Sitkov",  "Heart of Warrior",                      "NAGUAL",       "boss_07",          CMossBackground   ::Color, CMossBackground   ::ID},
    {"Isao Yamaguchi", "Blue Garnet",                           "P1",           "boss_08_intro",    CDarkBackground   ::Color, CDarkBackground   ::ID},
    {"Isao Yamaguchi", "Red Sapphire",                          "EIGENGRAU",    "boss_99",          CDarkBackground   ::Color, CDarkBackground   ::ID},
    {"WOW Sound",      "A Waltz",                               "",             "ending_normal",    CDarkBackground   ::Color, 0},
    {"WOW Sound",      "Reminiscence",                          "",             "ending_secret",    CDarkBackground   ::Color, 0}
};


// ****************************************************************
// music box class
class CMusicBox final : public UGuiObject
{
private:
    UGuiObject m_Background;               // 

    UGuiLabel  m_Header;                   // 
    coreButton m_BackButton;               // 

    UGuiLabel m_BigTitle;                  // 
    UGuiLabel m_BigArtist;                 // 

    UGuiLabel  m_aTitle  [MUSIC_TRACKS];   // 
    UGuiLabel  m_aContext[MUSIC_TRACKS];   // 
    UGuiObject m_aLine   [MUSIC_TRACKS];   // 
    UGuiObject m_aFocus  [MUSIC_TRACKS];   // 

    UGuiLabel m_PlayIcon;                  // 
    UGuiLabel m_aMusicIcon[MUSIC_ICONS];   // 

    CScrollBox m_ScrollBox;                // 

    coreUint8 m_iSelection;                // 
    coreFlow  m_fDelay;                    // 

    CMenuNavigator m_Navigator;            // 


public:
    CMusicBox()noexcept;

    DISABLE_COPY(CMusicBox)

    // render and move the music box
    void Render()final;
    void Move  ()final;

    // 
    void ResetSelection();
    void ResetNavigator();

    // 
    inline coreBool GetFinished()const {return m_BackButton.IsClicked();}
};


#endif // _P1_GUARD_MUSICBOX_H_