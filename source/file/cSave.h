///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_SAVE_H_
#define _P1_GUARD_SAVE_H_

// TODO 3: add more stats, e.g. for favorite weapon+support, direction
// TODO 5: move time, shoot time, move WASD, move dir 1234, min and max
// TODO 5: output if loading (even backup) or saving did not work -> indicator in game, message box in menu
// TODO 4: fix _WEAPONS and _SUPPORTS defines in save and replay
// TODO 2: disable save stats while playing replays
// TODO 2: disable or handle save stats while in error-mission
// TODO 3: add various static asserts for values and bitfields, on save & replay & table (e.g. STATIC_ASSERT(SEGMENTS * BADGES <= BITSOF(aiBadge[0])))
// TODO 1: scoring + leaderboard also needs to be version specific
// TODO 2: iDamageGiven and iEnemiesDone only considers non-worthless enemies (also not objects)


// ****************************************************************
// 
#define SAVE_FILE_FOLDER    ""                       // 
#define SAVE_FILE_EXTENSION "p1sv"                   // 
#define SAVE_FILE_MAGIC     (UINT_LITERAL("P1SV"))   // 
#define SAVE_FILE_VERSION   (0x00000005u)            // 

#define SAVE_NAME_LENGTH    (32u)                    // 
#define SAVE_PLAYERS        (PLAYERS)                // 
#define SAVE_MISSIONS       (MISSIONS)               // 
#define SAVE_SEGMENTS       (SEGMENTS)               // 
#define SAVE_TYPES          (3u + 1u)                // 
#define SAVE_MODES          (3u + 1u)                // 
#define SAVE_DIFFICULTIES   (3u + 1u)                // 
#define SAVE_EQUIP_WEAPONS  (EQUIP_WEAPONS)          // 
#define SAVE_EQUIP_SUPPORTS (EQUIP_SUPPORTS)         // 
#define SAVE_MEDALS         (MEDAL_MAX)              // 

enum ESaveStatus : coreUint8
{
    SAVE_STATUS_OK            = 0u,
    SAVE_STATUS_ERROR_UNKNOWN = 1u,
    SAVE_STATUS_ERROR_SPACE   = 2u,
    SAVE_STATUS_ERROR_ACCESS  = 3u
};

enum ESaveFeat : coreUint8   // # never change bits after release
{
    FEAT_TWOHUNDRED = 0u
};

enum ESaveTrophy : coreUint8   // # never change bits after release
{
    TROPHY_ONECOLORCLEAR = 0u
};

enum ESaveUnlock : coreUint8   // # never change bits after release
{
    UNLOCK_MIRRORMODE   = 0u,
    UNLOCK_GAMESPEEDUP  = 1u,
    UNLOCK_POWERSHIELD  = 2u,
    UNLOCK_MUSICBOX     = 3u,
    UNLOCK_RENDERSTYLE  = 4u,
    UNLOCK_WEAPON_PULSE = 10u,
    UNLOCK_WEAPON_WAVE  = 11u,
    UNLOCK_WEAPON_TESLA = 12u,
    UNLOCK_WEAPON_ANTI  = 13u,
};

enum ESaveNew : coreUint8   // # never change bits after release
{
    NEW_MAIN_START        = 0u,
    NEW_MAIN_SCORE        = 3u,
    NEW_MAIN_REPLAY       = 4u,
    NEW_MAIN_EXTRA        = 1u,
    NEW_MAIN_CONFIG       = 2u,
    NEW_EXTRA_OTHER       = 30u,
    NEW_EXTRA_MUSICBOX    = 31u,
    NEW_EXTRA_RENDERSTYLE = 32u,
    NEW_CONFIG_GAME       = 10u,
    NEW_CONFIG_MIRRORMODE = 11u,
    NEW_ARMORY_GAMESPEED  = 20u,
    NEW_ARMORY_SHIELD     = 21u,
    NEW_ARMORY_WEAPON     = 22u
};

enum ESaveState : coreUint8   // # never change bits after release
{
    STATE_AFTER_FIRST   = 0u,
    STATE_STORY_VIRIDO  = 1u,
    STATE_STORY_NEVO    = 2u,
    STATE_STORY_HARENA  = 3u,
    STATE_STORY_RUTILUS = 4u,
    STATE_STORY_GELU    = 5u,
    STATE_STORY_CALOR   = 6u,
    STATE_STORY_MUSCUS  = 7u,
    STATE_STORY_ATER    = 8u,
    STATE_STORY_BONUS1  = 9u,
    STATE_STORY_BONUS2  = 10u,
    STATE_DEMO_IMPORTED = 11u,
    STATE_FULL_ACCESS   = 12u
};

template <typename T, typename F> FORCE_INLINE coreBool AllVariants(T& tArray, F&& nFunction)
{
    for(coreUintW i = 0u; i < SAVE_TYPES; ++i)
    {
        for(coreUintW j = 0u; j < SAVE_MODES; ++j)
        {
            for(coreUintW k = 0u; k < SAVE_DIFFICULTIES; ++k)
            {
                if(nFunction(tArray[i][j][k], i, j, k))
                    return true;
            }
        }
    }
    return false;
}

#define ALL_MEDAL_ARCADE(a)  AllVariants(g_pSave->GetHeader().oProgress.aaaiMedalArcade,    [&](const coreUint8 a,                               const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)
#define ALL_MEDAL_MISSION(a) AllVariants(g_pSave->GetHeader().oProgress.aaaaiMedalMission,  [&](const coreUint8 a[SAVE_MISSIONS],                const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)
#define ALL_MEDAL_SEGMENT(a) AllVariants(g_pSave->GetHeader().oProgress.aaaaaiMedalSegment, [&](const coreUint8 a[SAVE_MISSIONS][SAVE_SEGMENTS], const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)

#define ALL_STATS_ARCADE(a)  AllVariants(g_pSave->GetHeader().aaaLocalStatsArcade,    [&](const CSave::SLocalStats&  a,                                const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)
#define ALL_STATS_MISSION(a) AllVariants(g_pSave->GetHeader().aaaaLocalStatsMission,  [&](const CSave::SLocalStats (&a)[SAVE_MISSIONS],                const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)
#define ALL_STATS_SEGMENT(a) AllVariants(g_pSave->GetHeader().aaaaaLocalStatsSegment, [&](const CSave::SLocalStats (&a)[SAVE_MISSIONS][SAVE_SEGMENTS], const coreUintW iType, const coreUintW iMode, const coreUintW iDifficulty)


// ****************************************************************
// 
class CSave final
{
public:
    // 
    struct SGlobalStats final
    {
        coreUint64 iScoreGained;                  // 
        coreUint64 iTimePlayed;                   // 
        coreUint32 iMissionsDone;                 // 
        coreUint32 iBossesDone;                   // 
        coreUint32 iWavesDone;                    // 
        coreUint32 iEnemiesDone;                  // 

        coreUint64 iDamageGiven;                  // 
        coreUint32 iDamageTaken;                  // 
        coreUint32 iContinuesUsed;                // 
        coreUint32 iRepairsUsed;                  // 
        coreUint32 iShiftGoodAdded;               // 
        coreUint32 iShiftBadAdded;                // 
        coreUint32 iTurnsMade;                    // 
        coreUint64 iMovesMade;                    // 
        coreUint64 iBulletsShot;                  // 
        coreUint32 aiMedalsEarned[SAVE_MEDALS];   // 
        coreUint32 iBadgesEarned;                 // 
        coreUint32 iHelperHit;                    // 
    };

    // 
    struct SLocalStats final
    {
        coreUint32 iScoreBest;                    // 
        coreUint32 iScoreWorst;                   // 
        coreUint64 iScoreTotal;                   // 
        coreUint32 iTimeBest;                     // 
        coreUint32 iTimeWorst;                    // 
        coreUint64 iTimeTotal;                    // 
        coreUint32 iCountStart;                   // 
        coreUint32 iCountEnd;                     // 

        coreUint32 iMaxSeries;                    // 

        coreUint32 iTimeBestShifted;              // (already shifted) 
        coreUint16 iTimeBestShiftGood;            // 
        coreUint16 iTimeBestShiftBad;             // 
        coreUint32 iTimeWorstShifted;             // (already shifted) 
        coreUint16 iTimeWorstShiftGood;           // 
        coreUint16 iTimeWorstShiftBad;            // 

        coreUint32 iFeat;                         // (bitfield) 

        coreUint64 iDamageGiven;                  // 
        coreUint32 iDamageTaken;                  // 
        coreUint32 iContinuesUsed;                // 
        coreUint32 iRepairsUsed;                  // 
        coreUint32 iShiftGoodAdded;               // 
        coreUint32 iShiftBadAdded;                // 
        coreUint32 iTurnsMade;                    // 
        coreUint64 iMovesMade;                    // 
        coreUint64 iBulletsShot;                  // 
        coreUint32 aiMedalsEarned[SAVE_MEDALS];   // 
        coreUint32 iBadgesEarned;                 // 
        coreUint32 iHelperHit;                    // 
    };

    // 
    struct SOptions final
    {
        coreChar   acName[SAVE_NAME_LENGTH];                        // 
        coreUint32 iNavigation;                                     // 
        coreUint8  iType;                                           // 
        coreUint8  iMode;                                           // 
        coreUint8  iDifficulty;                                     // 
        coreUint8  iFlags;                                          // (bitfield) 
        coreUint8  aiShield  [SAVE_PLAYERS];                        // 
        coreUint8  aaiWeapon [SAVE_PLAYERS][SAVE_EQUIP_WEAPONS];    // 
        coreUint8  aaiSupport[SAVE_PLAYERS][SAVE_EQUIP_SUPPORTS];   // 
    };

    // 
    struct SProgress final
    {
        coreBool   bFirstPlay;                                         // 
        coreUint8  aiAdvance         [SAVE_MISSIONS];                  // 
        coreUint8  aaaiMedalArcade   [SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES];                                 // 
        coreUint8  aaaaiMedalMission [SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES][SAVE_MISSIONS];                  // 
        coreUint8  aaaaaiMedalSegment[SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES][SAVE_MISSIONS][SAVE_SEGMENTS];   // 
        coreUint8  aiFragment        [SAVE_MISSIONS];                  // (bitfield) 
        coreUint8  aaiBadge          [SAVE_MISSIONS][SAVE_SEGMENTS];   // (bitfield) 
        coreUint8  aiHelper          [SAVE_MISSIONS];                  // (bitfield) 
        coreUint64 aiTrophy          [2];                              // (bitfield) 
        coreUint64 aiUnlock          [2];                              // (bitfield) 
        coreUint64 aiNew             [2];                              // (bitfield) 
        coreUint64 aiState           [1];                              // (bitfield) 
    };

    // 
    struct SHeader final
    {
        coreUint32   iMagic;           // 
        coreUint32   iVersion;         // 

        coreUint64   iSaveTimestamp;   // 
        coreUint32   iSaveCount;       // 

        coreUint16   iReplayFileNum;   // 
        coreUint16   iReplayDataNum;   // 

        SGlobalStats oGlobalStats;     // 
        SLocalStats  aaaLocalStatsArcade   [SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES];                                 // 
        SLocalStats  aaaaLocalStatsMission [SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES][SAVE_MISSIONS];                  // 
        SLocalStats  aaaaaLocalStatsSegment[SAVE_TYPES][SAVE_MODES][SAVE_DIFFICULTIES][SAVE_MISSIONS][SAVE_SEGMENTS];   // 

        SOptions     oOptions;         // 
        SProgress    oProgress;        // 

        coreUint64   iChecksum;        // 
    };

    // 
    struct SScorePack final
    {
        coreUint8  iStatus;
        coreUint8  iType;
        coreUint8  iMissionIndex;
        coreUint8  iSegmentIndex;
        coreUint32 iScore;
        SScoreData oData;
    };

    // 
    struct SReplayPack final
    {
        coreUint16 iID;
        coreUint32 iSize;
        coreByte*  pData;
    };


private:
    SHeader    m_Header;                     // 
    coreString m_sPath;                      // 
    coreString m_sPathDemo;                  // 

    coreThreadToken m_iToken;                // 
    coreBool        m_bIgnore;               // 

    coreSet<SScorePack*>  m_apScoreQueue;    // 
    coreSet<SReplayPack*> m_apReplayQueue;   // 

    coreAtomic<ESaveStatus> m_eStatus;       // 
    coreAtomic<coreUint8>   m_iActive;       // 


public:
    CSave()noexcept;
    ~CSave();

    DISABLE_COPY(CSave)

    // 
    SGlobalStats* EditGlobalStats      ();
    SLocalStats*  EditLocalStatsArcade (const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty);
    SLocalStats*  EditLocalStatsArcade ();
    SLocalStats*  EditLocalStatsMission(const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty, const coreUintW iMissionIndex);
    SLocalStats*  EditLocalStatsMission(const coreUintW iMissionIndex);
    SLocalStats*  EditLocalStatsMission();
    SLocalStats*  EditLocalStatsSegment(const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty, const coreUintW iMissionIndex, const coreUintW iSegmentIndex);
    SLocalStats*  EditLocalStatsSegment(const coreUintW iMissionIndex, const coreUintW iSegmentIndex);
    SLocalStats*  EditLocalStatsSegment();
    SOptions*     EditOptions          ();
    SProgress*    EditProgress         ();

    // 
    coreBool LoadFile(const coreChar* pcPath);
    coreBool LoadFile();
    void     SaveFile();
    void     Clear();

    // 
    void     ImportDemo();
    coreBool CanImportDemo()const;

    // 
    coreUint16 NextReplayFileNum();
    coreUint16 NextReplayDataNum();

    // 
    inline void ResetStatus() {m_eStatus = SAVE_STATUS_OK;}
    inline void ResetActive() {if(m_iActive == 2u) m_iActive = 0u;}

    // 
    inline void SetIgnore(const coreBool bIgnore) {m_bIgnore = bIgnore;}

    // 
    inline coreSet<SScorePack*>*  GetScoreQueue () {return &m_apScoreQueue;}
    inline coreSet<SReplayPack*>* GetReplayQueue() {return &m_apReplayQueue;}

    // 
    inline const SHeader& GetHeader()const {return m_Header;}
    inline ESaveStatus    GetStatus()const {return m_eStatus;}
    inline coreUint8      GetActive()const {return m_iActive;}


private:
    // 
    static coreBool __LoadHeader   (SHeader* OUTPUT pHeader, coreSet<SScorePack*>* OUTPUT pScoreQueue, coreSet<SReplayPack*>* OUTPUT pReplayQueue, const coreChar* pcPath);
    static void     __UpgradeHeader(SHeader* OUTPUT pHeader);
    static void     __CheckHeader  (SHeader* OUTPUT pHeader);

    // 
    static void     __CreateScoreQueueData (const coreSet<SScorePack*>&  apQueue, coreByte** OUTPUT ppData, coreUint32* OUTPUT piSize);
    static coreBool __RestoreScoreQueueData(coreSet<SScorePack*>* OUTPUT pQueue,  const coreByte*   pData,  const coreUint32   iSize);

    // 
    static void     __CreateReplayQueueData (const coreSet<SReplayPack*>&  apQueue, coreByte** OUTPUT ppData, coreUint32* OUTPUT piSize);
    static coreBool __RestoreReplayQueueData(coreSet<SReplayPack*>* OUTPUT pQueue,  const coreByte*   pData,  const coreUint32   iSize);

    // 
    static coreUint64 __GenerateChecksum(const SHeader& oHeader);
};


#endif // _P1_GUARD_SAVE_H_