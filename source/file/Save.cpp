///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#include "main.h"


// ****************************************************************
// constructor
CSave::CSave()noexcept
: m_Header    {}
, m_sPath     (coreData::UserFolderPrivate(SAVE_FILE_FOLDER "save."      SAVE_FILE_EXTENSION))
, m_sPathDemo (coreData::UserFolderPrivate(SAVE_FILE_FOLDER "save_demo." SAVE_FILE_EXTENSION))
, m_iToken    (CORE_THREAD_TOKEN_INVALID)
, m_bIgnore   (false)
, m_eStatus   (SAVE_STATUS_OK)
, m_iActive   (0u)
{
    // 
    if(g_bDemoVersion) m_sPath = m_sPathDemo;

    // 
    this->LoadFile();
}


// ****************************************************************
// destructor
CSave::~CSave()
{
    // 
    this->SaveFile();

    // 
    Core::Manager::Resource->UpdateFunctions();

    // 
    FOR_EACH(it, m_apScoreQueue) MANAGED_DELETE(*it)
    m_apScoreQueue.clear();

    // 
    FOR_EACH(it, m_apReplayQueue) SAFE_DELETE_ARRAY((*it)->pData)
    FOR_EACH(it, m_apReplayQueue) MANAGED_DELETE(*it)
    m_apReplayQueue.clear();
}


// ****************************************************************
// 
CSave::SGlobalStats* CSave::EditGlobalStats()
{
    if(!m_bIgnore)
    {
        // 
        return &m_Header.oGlobalStats;
    }

    // 
    static SGlobalStats s_GlobalStatsDummy;
    return &s_GlobalStatsDummy;
}

CSave::SLocalStats* CSave::EditLocalStatsArcade(const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty)
{
    if(!m_bIgnore)
    {
        // 
        if(!STATIC_ISVALID(g_pGame) || (g_pGame->GetKind() == GAME_KIND_ALL))
        {
            // 
            return &m_Header.aaaLocalStatsArcade[iType][iMode][iDifficulty];
        }
    }

    // 
    static SLocalStats s_LocalStatsDummy;
    return &s_LocalStatsDummy;
}

CSave::SLocalStats* CSave::EditLocalStatsArcade()
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return this->EditLocalStatsArcade(g_pGame->GetType(), g_pGame->GetMode(), g_pGame->GetDifficulty());
}

CSave::SLocalStats* CSave::EditLocalStatsMission(const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty, const coreUintW iMissionIndex)
{
    if(!m_bIgnore)
    {
        // 
        if(!STATIC_ISVALID(g_pGame) || (g_pGame->GetKind() == GAME_KIND_ALL) || (g_pGame->GetKind() == GAME_KIND_MISSION))
        {
            // 
            ASSERT(iMissionIndex < SAVE_MISSIONS)
            return &m_Header.aaaaLocalStatsMission[iType][iMode][iDifficulty][iMissionIndex];
        }
    }

    // 
    static SLocalStats s_LocalStatsDummy;
    return &s_LocalStatsDummy;
}

CSave::SLocalStats* CSave::EditLocalStatsMission(const coreUintW iMissionIndex)
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return this->EditLocalStatsMission(g_pGame->GetType(), g_pGame->GetMode(), g_pGame->GetDifficulty(), iMissionIndex);
}

CSave::SLocalStats* CSave::EditLocalStatsMission()
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return this->EditLocalStatsMission(g_pGame->GetType(), g_pGame->GetMode(), g_pGame->GetDifficulty(), g_pGame->GetCurMissionIndex());
}

CSave::SLocalStats* CSave::EditLocalStatsSegment(const coreUint8 iType, const coreUint8 iMode, const coreUint8 iDifficulty, const coreUintW iMissionIndex, const coreUintW iSegmentIndex)
{
    if(!m_bIgnore)
    {
        if(iSegmentIndex != MISSION_NO_SEGMENT)
        {
            // 
            ASSERT(iMissionIndex < SAVE_MISSIONS)
            ASSERT(iSegmentIndex < SAVE_SEGMENTS)
            return &m_Header.aaaaaLocalStatsSegment[iType][iMode][iDifficulty][iMissionIndex][iSegmentIndex];
        }

        WARN_IF(false) {}
    }

    // 
    static SLocalStats s_LocalStatsDummy;
    return &s_LocalStatsDummy;
}

CSave::SLocalStats* CSave::EditLocalStatsSegment(const coreUintW iMissionIndex, const coreUintW iSegmentIndex)
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return this->EditLocalStatsSegment(g_pGame->GetType(), g_pGame->GetMode(), g_pGame->GetDifficulty(), iMissionIndex, iSegmentIndex);
}

CSave::SLocalStats* CSave::EditLocalStatsSegment()
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return this->EditLocalStatsSegment(g_pGame->GetType(), g_pGame->GetMode(), g_pGame->GetDifficulty(), g_pGame->GetCurMissionIndex(), g_pGame->GetCurMission()->GetCurSegmentIndex());
}

CSave::SOptions* CSave::EditOptions()
{
    if(!m_bIgnore)
    {
        // 
        return &m_Header.oOptions;
    }

    // 
    static SOptions s_OptionsDummy;
    return &s_OptionsDummy;
}

CSave::SProgress* CSave::EditProgress()
{
    if(!m_bIgnore)
    {
        // 
        return &m_Header.oProgress;
    }

    // 
    static SProgress s_ProgressDummy;
    return &s_ProgressDummy;
}


// ****************************************************************
// 
coreBool CSave::LoadFile(const coreChar* pcPath)
{
    // 
    if(!CSave::__LoadHeader(&m_Header, &m_apScoreQueue, &m_apReplayQueue, pcPath))
    {
        // 
        coreData::FileMove(pcPath, PRINT("%s.invalid_%s", pcPath, coreData::DateTimePrint("%Y%m%d_%H%M%S")));

        // 
        if(!CSave::__LoadHeader(&m_Header, &m_apScoreQueue, &m_apReplayQueue, PRINT("%s.backup", pcPath)))
        {
            // 
            this->Clear();
            return false;
        }
    }

    // 
    CSave::__UpgradeHeader(&m_Header);
    CSave::__CheckHeader  (&m_Header);
    return true;
}

coreBool CSave::LoadFile()
{
    // 
    return this->LoadFile(m_sPath.c_str());
}


// ****************************************************************
// 
void CSave::SaveFile()
{
    // 
    this->ResetStatus();
    m_iActive = 1u;

    // 
    m_Header.iSaveTimestamp = std::time(NULL);
    m_Header.iSaveCount     = m_Header.iSaveCount + 1u;

    // 
    Core::Manager::Resource->DetachFunction(m_iToken);

    // 
    static coreByte s_aHeaderData[sizeof(SHeader)];
    std::memcpy(s_aHeaderData, &m_Header, sizeof(SHeader));

    // 
    static coreByte*  s_pScoreQueueData = NULL;
    static coreUint32 s_iScoreQueueSize = 0u;
    CSave::__CreateScoreQueueData(m_apScoreQueue, &s_pScoreQueueData, &s_iScoreQueueSize);

    // 
    static coreByte*  s_pReplayQueueData = NULL;
    static coreUint32 s_iReplayQueueSize = 0u;
    CSave::__CreateReplayQueueData(m_apReplayQueue, &s_pReplayQueueData, &s_iReplayQueueSize);

    m_iToken = Core::Manager::Resource->AttachFunction([this]()
    {
    #if defined(CORE_FILE_SAFEWRITE)

        // 
        coreData::FileMove(m_sPath.c_str(), PRINT("%s.backup", m_sPath.c_str()));

    #endif

        // 
        SHeader* pHeader   = r_cast<SHeader*>(s_aHeaderData);
        pHeader->iChecksum = CSave::__GenerateChecksum(*pHeader);

        // 
        coreArchive oArchive;
        oArchive.CreateFile("header", s_aHeaderData, sizeof(SHeader), true)->Compress();

        // 
        if(s_pScoreQueueData)
        {
            oArchive.CreateFile("score", s_pScoreQueueData, s_iScoreQueueSize)->Compress();
            s_pScoreQueueData = NULL;
        }

        // 
        if(s_pReplayQueueData)
        {
            oArchive.CreateFile("replay", s_pReplayQueueData, s_iReplayQueueSize);
            s_pReplayQueueData = NULL;
        }

        // 
        WARN_IF(oArchive.Save(m_sPath.c_str()) != CORE_OK)
        {
            coreUint64 iAvailable;
            coreData::SystemSpace(&iAvailable, NULL);

                 if(iAvailable < 1u * 1024u * 1024u)                                       m_eStatus = SAVE_STATUS_ERROR_SPACE;
            else if(!coreData::DirectoryWritable(coreData::StrDirectory(m_sPath.c_str()))) m_eStatus = SAVE_STATUS_ERROR_ACCESS;
            else                                                                           m_eStatus = SAVE_STATUS_ERROR_UNKNOWN;

            // 
            m_iActive = 2u;

            Core::Log->Warning("Save (%s) could not be saved (status %u)", m_sPath.c_str(), coreUint32(m_eStatus));
            return CORE_OK;
        }

        // 
        coreFile::FlushFilesystem();

        // 
        m_iActive = 2u;

        Core::Log->Info("Save (%s) saved", m_sPath.c_str());
        return CORE_OK;
    });
}


// ****************************************************************
// 
void CSave::Clear()
{
    // 
    std::memset(&m_Header, 0, sizeof(m_Header));

    // 
    m_Header.iMagic               = SAVE_FILE_MAGIC;
    m_Header.iVersion             = SAVE_FILE_VERSION;
    m_Header.oProgress.bFirstPlay = true;
    ADD_BIT_EX(m_Header.oProgress.aiNew, NEW_MAIN_CONFIG)

    // 
    for(coreUintW i = 0u; i < SAVE_PLAYERS; ++i)
    {
        m_Header.oOptions.aiShield  [i]    = i ? 0u : 10u;
        m_Header.oOptions.aaiWeapon [i][0] = 1u;
        m_Header.oOptions.aaiSupport[i][0] = 0u;
    }
}


// ****************************************************************
// 
void CSave::ImportDemo()
{
    ASSERT(!g_bDemoVersion)

    // 
    if(this->LoadFile(m_sPathDemo.c_str()))
    {
        // 
        m_Header.oOptions.iNavigation = 0u;
        if(!m_Header.oProgress.bFirstPlay)
        {
            ADD_BIT_EX(m_Header.oProgress.aiNew, NEW_MAIN_START)
            ADD_BIT_EX(m_Header.oProgress.aiNew, NEW_MAIN_SCORE)
            ADD_BIT_EX(m_Header.oProgress.aiNew, NEW_MAIN_REPLAY)
            ADD_BIT_EX(m_Header.oProgress.aiNew, NEW_MAIN_EXTRA)
        }
        ADD_BIT_EX(m_Header.oProgress.aiState, STATE_DEMO_IMPORTED)
    }
}


// ****************************************************************
// 
coreBool CSave::CanImportDemo()const
{
    // 
    if(g_bDemoVersion || coreData::FileExists(m_sPath.c_str()) || coreData::FileExists(PRINT("%s.backup", m_sPath.c_str())))
    {
        return false;
    }

    return coreData::FileExists(m_sPathDemo.c_str());
}


// ****************************************************************
// 
coreUint16 CSave::NextReplayFileNum()
{
    if(!m_Header.iReplayFileNum) m_Header.iReplayFileNum++;
    return m_Header.iReplayFileNum++;
}


// ****************************************************************
// 
coreUint16 CSave::NextReplayDataNum()
{
    if(!m_Header.iReplayDataNum) m_Header.iReplayDataNum++;
    return m_Header.iReplayDataNum++;
}


// ****************************************************************
// 
coreBool CSave::__LoadHeader(SHeader* OUTPUT pHeader, coreSet<SScorePack*>* OUTPUT pScoreQueue, coreSet<SReplayPack*>* OUTPUT pReplayQueue, const coreChar* pcPath)
{
    // 
    if(!coreData::FileExists(pcPath))
    {
        Core::Log->Warning("Save (%s) does not exist!", pcPath);
        return false;
    }

    // 
    coreArchive oArchive(pcPath);
    coreFile* pHeaderFile = oArchive.GetFile("header");
    WARN_IF(!pHeaderFile)
    {
        Core::Log->Warning("Save (%s) could not be loaded!", pcPath);
        return false;
    }

    // 
    pHeaderFile->LoadData(true);

    // 
    coreUint32 iHeaderSize = sizeof(SHeader);
    if(coreData::Decompress(pHeaderFile->GetData(), pHeaderFile->GetSize(), r_cast<coreByte*>(pHeader), &iHeaderSize) != CORE_OK)
    {
        std::memcpy(pHeader, pHeaderFile->GetData(), MIN(pHeaderFile->GetSize(), sizeof(SHeader)));
    }

    // 
    WARN_IF((pHeader->iMagic    != SAVE_FILE_MAGIC)   ||
            (pHeader->iVersion  >  SAVE_FILE_VERSION) ||
            (pHeader->iChecksum != CSave::__GenerateChecksum(*pHeader)))
    {
        Core::Log->Warning("Save (%s) is not a valid save-file!", pcPath);
        return false;
    }

    // 
    coreFile* pScoreFile = oArchive.GetFile("score");
    if(pScoreFile)
    {
        // 
        pScoreFile->LoadData(true);
        pScoreFile->Decompress(10u * 1024u * 1024u);

        // 
        WARN_IF(!CSave::__RestoreScoreQueueData(pScoreQueue, pScoreFile->GetData(), pScoreFile->GetSize()))
        {
            Core::Log->Warning("Save (%s) contains a broken score-queue!", pcPath);
        }
    }

    // 
    coreFile* pReplayFile = oArchive.GetFile("replay");
    if(pReplayFile)
    {
        // 
        WARN_IF(!CSave::__RestoreReplayQueueData(pReplayQueue, pReplayFile->GetData(), pReplayFile->GetSize()))
        {
            Core::Log->Warning("Save (%s) contains a broken replay-queue!", pcPath);
        }
    }

    Core::Log->Info("Save (%s) loaded", pcPath);
    return true;
}


// ****************************************************************
// 
void CSave::__UpgradeHeader(SHeader* OUTPUT pHeader)
{
    // 
    if(pHeader->iVersion <= 2u)
    {
        if(pHeader->oProgress.aiAdvance[1] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_VIRIDO)
        if(pHeader->oProgress.aiAdvance[2] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_NEVO)
        if(pHeader->oProgress.aiAdvance[3] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_HARENA)
        if(pHeader->oProgress.aiAdvance[4] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_RUTILUS)
        if(pHeader->oProgress.aiAdvance[5] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_GELU)
        if(pHeader->oProgress.aiAdvance[6] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_CALOR)
        if(pHeader->oProgress.aiAdvance[7] >= 7) ADD_BIT_EX(pHeader->oProgress.aiState, STATE_STORY_MUSCUS)
    }

    // 
    if(pHeader->iVersion <= 3u)
    {
        if(!pHeader->oProgress.bFirstPlay && !g_bDemoVersion)
        {
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_SCORE)
        }
    }

    // 
    if(pHeader->iVersion <= 4u)
    {
        if(!pHeader->oProgress.bFirstPlay && !g_bDemoVersion)
        {
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_REPLAY)
        }
    }

    // 
    pHeader->iVersion = SAVE_FILE_VERSION;
}


// ****************************************************************
// 
void CSave::__CheckHeader(SHeader* OUTPUT pHeader)
{
    // 
    pHeader->oOptions.acName[SAVE_NAME_LENGTH - 1u] = '\0';

    // 
    pHeader->oOptions.iType       = CLAMP(pHeader->oOptions.iType,       0u, GAME_TYPE_MAX      -1u);
    pHeader->oOptions.iMode       = CLAMP(pHeader->oOptions.iMode,       0u, GAME_MODE_MAX      -1u);
    pHeader->oOptions.iDifficulty = CLAMP(pHeader->oOptions.iDifficulty, 0u, GAME_DIFFICULTY_MAX-1u);
    for(coreUintW i = 0u; i < SAVE_PLAYERS; ++i)
    {
        pHeader->oOptions.aiShield[i] = CLAMP(pHeader->oOptions.aiShield[i], 0u, SHIELD_MAX);
        for(coreUintW j = 0u; j < SAVE_EQUIP_WEAPONS;  ++j) pHeader->oOptions.aaiWeapon [i][j] = CLAMP(pHeader->oOptions.aaiWeapon [i][j], 0u, WEAPONS -1u);
        for(coreUintW j = 0u; j < SAVE_EQUIP_SUPPORTS; ++j) pHeader->oOptions.aaiSupport[i][j] = CLAMP(pHeader->oOptions.aaiSupport[i][j], 0u, SUPPORTS-1u);
    }

    // 
    for(coreUintW i = 0u; i < SAVE_MISSIONS; ++i)
    {
        pHeader->oProgress.aiAdvance[i] = CLAMP(pHeader->oProgress.aiAdvance[i], 0u, SAVE_SEGMENTS+1u);
    }
    for(coreUintW i = 0u; i < SAVE_TYPES; ++i)
    {
        for(coreUintW j = 0u; j < SAVE_MODES; ++j)
        {
            for(coreUintW k = 0u; k < SAVE_DIFFICULTIES; ++k)
            {
                for(coreUintW l = 0u; l < SAVE_MISSIONS; ++l)
                {
                    pHeader->oProgress.aaaaiMedalMission[i][j][k][l] = CLAMP(pHeader->oProgress.aaaaiMedalMission[i][j][k][l], 0u, SAVE_MEDALS-1u);
                    for(coreUintW m = 0u; m < SAVE_SEGMENTS; ++m)
                    {
                        pHeader->oProgress.aaaaaiMedalSegment[i][j][k][l][m] = CLAMP(pHeader->oProgress.aaaaaiMedalSegment[i][j][k][l][m], 0u, SAVE_MEDALS-1u);
                    }
                }
            }
        }
    }

    // handle players which use ALT+F4 after finishing the intro mission
    if(pHeader->oProgress.bFirstPlay && (pHeader->oProgress.aiAdvance[0] >= 7u))
    {
        pHeader->oProgress.bFirstPlay = false;
        if(!g_bDemoVersion)
        {
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_START)
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_SCORE)
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_REPLAY)
            ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_EXTRA)
        }
    }

    // 
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_MIRRORMODE))   g_CurConfig.Game.iMirrorMode = 0u;
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_GAMESPEEDUP))  g_CurConfig.Game.iGameSpeed  = MIN(g_CurConfig.Game.iGameSpeed, 100u);
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_POWERSHIELD))  for(coreUintW i = 0u; i < SAVE_PLAYERS; ++i) pHeader->oOptions.aiShield [i]    = MIN(pHeader->oOptions.aiShield [i],    SHIELD_DEFAULT);
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_PULSE)) for(coreUintW i = 0u; i < SAVE_PLAYERS; ++i) pHeader->oOptions.aaiWeapon[i][0] = MIN(pHeader->oOptions.aaiWeapon[i][0], 1u);
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_WAVE))  for(coreUintW i = 0u; i < SAVE_PLAYERS; ++i) pHeader->oOptions.aaiWeapon[i][0] = MIN(pHeader->oOptions.aaiWeapon[i][0], 2u);

    // 
    if(!HAS_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_RENDERSTYLE) && ALL_MEDAL_SEGMENT(aaiMedal) {return aaiMedal[8][6];}))
    {
        ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_MAIN_EXTRA)
        ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_EXTRA_OTHER)
        ADD_BIT_EX(pHeader->oProgress.aiNew, NEW_EXTRA_RENDERSTYLE)   // TODO 1: remove, once it has it's own unlock event
        ADD_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_RENDERSTYLE)   // TODO 1: remove, once it has it's own unlock event
    }

#if defined(_CORE_DEBUG_)
    ADD_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_TESLA)
    ADD_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_ANTI)
#else
    REMOVE_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_TESLA)
    REMOVE_BIT_EX(pHeader->oProgress.aiUnlock, UNLOCK_WEAPON_ANTI)
#endif
}


// ****************************************************************
// 
void CSave::__CreateScoreQueueData(const coreSet<SScorePack*>& apQueue, coreByte** OUTPUT ppData, coreUint32* OUTPUT piSize)
{
    ASSERT(ppData && piSize)

    // 
    if(*ppData) SAFE_DELETE_ARRAY(*ppData)

    // 
    const coreUint32 iQueueNum  = apQueue.size();
    const coreUint32 iQueueSize = sizeof(coreUint32) + sizeof(SScorePack) * iQueueNum;

    if(iQueueNum)
    {
        coreByte* pQueueData = new coreByte[iQueueSize];
        coreByte* pCursor    = pQueueData;

        std::memcpy(pCursor, &iQueueNum, sizeof(coreUint32)); pCursor += sizeof(coreUint32);

        for(coreUintW i = 0u, ie = iQueueNum; i < ie; ++i)
        {
            std::memcpy(pCursor, apQueue[i], sizeof(SScorePack)); pCursor += sizeof(SScorePack);
        }

        ASSERT(iQueueSize == coreUint32(pCursor - pQueueData))

        (*ppData) = pQueueData;
        (*piSize) = iQueueSize;
    }
    else
    {
        (*ppData) = NULL;
        (*piSize) = 0u;
    }
}


// ****************************************************************
// 
coreBool CSave::__RestoreScoreQueueData(coreSet<SScorePack*>* OUTPUT pQueue, const coreByte* pData, const coreUint32 iSize)
{
    if(iSize < sizeof(coreUint32)) return false;

    const coreByte* pCursor = pData;

    coreUint32 iQueueNum;
    std::memcpy(&iQueueNum, pCursor, sizeof(coreUint32)); pCursor += sizeof(coreUint32);

    if(iSize != sizeof(coreUint32) + sizeof(SScorePack) * iQueueNum) return false;

    ASSERT(pQueue->empty())
    pQueue->reserve(iQueueNum);

    for(coreUintW i = 0u, ie = iQueueNum; i < ie; ++i)
    {
        SScorePack* pPack = MANAGED_NEW(SScorePack);
        std::memcpy(pPack, pCursor, sizeof(SScorePack)); pCursor += sizeof(SScorePack);

        pPack->iStatus = 0u;

        pQueue->insert_unsafe(pPack);
    }

    ASSERT(iSize == coreUint32(pCursor - pData))

    return true;
}


// ****************************************************************
// 
void CSave::__CreateReplayQueueData(const coreSet<SReplayPack*>& apQueue, coreByte** OUTPUT ppData, coreUint32* OUTPUT piSize)
{
    ASSERT(ppData && piSize)

    // 
    if(*ppData) SAFE_DELETE_ARRAY(*ppData)

    // 
    const coreUint32 iQueueNum  = apQueue.size();
    const coreUint32 iQueueSize = sizeof(coreUint32) + sizeof(coreUint64) * iQueueNum + std::accumulate(apQueue.begin(), apQueue.end(), 0u, [](const coreUint32 A, const SReplayPack* B) {return A + B->iSize;});

    if(iQueueNum)
    {
        coreByte* pQueueData = new coreByte[iQueueSize];
        coreByte* pCursor    = pQueueData;

        std::memcpy(pCursor, &iQueueNum, sizeof(coreUint32)); pCursor += sizeof(coreUint32);

        for(coreUintW i = 0u, ie = iQueueNum; i < ie; ++i)
        {
            std::memcpy(pCursor, apQueue[i],        sizeof(coreUint64)); pCursor += sizeof(coreUint64);
            std::memcpy(pCursor, apQueue[i]->pData, apQueue[i]->iSize);  pCursor += apQueue[i]->iSize;
        }

        ASSERT(iQueueSize == coreUint32(pCursor - pQueueData))

        (*ppData) = pQueueData;
        (*piSize) = iQueueSize;
    }
    else
    {
        (*ppData) = NULL;
        (*piSize) = 0u;
    }
}


// ****************************************************************
// 
coreBool CSave::__RestoreReplayQueueData(coreSet<SReplayPack*>* OUTPUT pQueue, const coreByte* pData, const coreUint32 iSize)
{
    if(iSize < sizeof(coreUint32)) return false;

    const coreByte* pCursor = pData;

    coreUint32 iQueueNum;
    std::memcpy(&iQueueNum, pCursor, sizeof(coreUint32)); pCursor += sizeof(coreUint32);

    ASSERT(pQueue->empty())
    pQueue->reserve(iQueueNum);

    for(coreUintW i = 0u, ie = iQueueNum; i < ie; ++i)
    {
        SReplayPack* pPack = MANAGED_NEW(SReplayPack);
        std::memcpy(pPack, pCursor, sizeof(coreUint64)); pCursor += sizeof(coreUint64);

        pPack->pData = new coreByte[pPack->iSize];
        std::memcpy(pPack->pData, pCursor, pPack->iSize); pCursor += pPack->iSize;

        pQueue->insert_unsafe(pPack);
    }

    ASSERT(iSize == coreUint32(pCursor - pData))

    return true;
}


// ****************************************************************
// 
coreUint64 CSave::__GenerateChecksum(const SHeader& oHeader)
{
    // 
    STATIC_ASSERT(offsetof(SHeader, iChecksum) == sizeof(SHeader) - sizeof(SHeader::iChecksum))
    return coreHashXXH64(r_cast<const coreByte*>(&oHeader), sizeof(SHeader) - sizeof(SHeader::iChecksum));
}