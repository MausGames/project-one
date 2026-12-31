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
CAterMission::CAterMission()noexcept
: m_pInnerMission (NULL)
, m_iNextID       (-1)
, m_bTurfState    (false)
, m_bSecret       (false)
, m_iCredits      ((g_pGame->GetKind() == GAME_KIND_ALL) ? 0u : (g_pSave->GetHeader().oProgress.aiAdvance[MISSION_ATER] - 6u))   // # replays haben immer credits
{
    // 
    m_apBoss[0] = &m_ProjectOne;
    m_apBoss[1] = &m_Eigengrau;

    // 
    this->LoadInnerMission(CNoMission::ID);
}


// ****************************************************************
// destructor
CAterMission::~CAterMission()
{
    // 
    SAFE_DELETE(m_pInnerMission)
}


// ****************************************************************
// 
void CAterMission::RequestInnerMission(const coreInt32 iID)
{
    ASSERT(m_iNextID == -1)
    m_iNextID = iID;
}


// ****************************************************************
// 
void CAterMission::LoadInnerMission(const coreInt32 iID)
{
    // hold old mission (to keep resources valid)
    const IMission* pOldMission = m_pInnerMission;

    // create new mission
    switch(iID)
    {
    default: UNREACHABLE
    case CNoMission     ::ID: m_pInnerMission = new CNoMission     (); break;
    case CViridoMission ::ID: m_pInnerMission = new CViridoMission (); break;
    case CNevoMission   ::ID: m_pInnerMission = new CNevoMission   (); break;
    case CHarenaMission ::ID: m_pInnerMission = new CHarenaMission (); break;
    case CRutilusMission::ID: m_pInnerMission = new CRutilusMission(); break;
    case CGeluMission   ::ID: m_pInnerMission = new CGeluMission   (); break;
    case CCalorMission  ::ID: m_pInnerMission = new CCalorMission  (); break;
    case CMuscusMission ::ID: m_pInnerMission = new CMuscusMission (); break;
    }

    // delete possible old mission
    SAFE_DELETE(pOldMission)

    Core::Log->Info("Inner Mission (%s) created", m_pInnerMission->GetName());
}


// ****************************************************************
// 
void CAterMission::TransformPlayers()
{
    CPlayer* pPlayer = g_pGame->GetPlayer(0u);

    // 
    pPlayer->Configure  (PLAYER_SHIP_P1);
    pPlayer->EquipWeapon(0u, CFinalWeapon::ID);
    pPlayer->EquipShield(0);
    pPlayer->SetScale   (1.5f / PLAYER_SIZE_FACTOR);
    pPlayer->AddStatus  (PLAYER_STATUS_KEEP_RANGE);

    if(g_pGame->IsMulti())
    {
        CPlayer* pOther = g_pGame->GetPlayer(1u);

        // 
        pOther->EquipWeapon(0u, CFinalWeapon::ID);
        pOther->EquipShield(0);
        pOther->SetScale   (1.5f / PLAYER_SIZE_FACTOR);
        pOther->AddStatus  (PLAYER_STATUS_KEEP_RANGE);
    }

    // 
    g_pGame->SetRainbow(true);

    // 
    g_pGame->GetInterface()->UpdateEnabled();

    STATIC_ASSERT(GAME_PLAYERS == 2u)
}


// ****************************************************************
// 
void CAterMission::__RenderOwnBottom()
{
    if(m_pInnerMission) m_pInnerMission->RenderBottom();

    glDisable(GL_DEPTH_TEST);
    {
        // 
        m_Turf.Render();
    }
    glEnable(GL_DEPTH_TEST);
}


// ****************************************************************
// 
void CAterMission::__RenderOwnUnder()
{
    if(m_pInnerMission) m_pInnerMission->RenderUnder();
}


// ****************************************************************
// 
void CAterMission::__RenderOwnOver()
{
    if(m_pInnerMission) m_pInnerMission->RenderOver();
}


// ****************************************************************
// 
void CAterMission::__RenderOwnTop()
{
    if(m_pInnerMission) m_pInnerMission->RenderTop();
}


// ****************************************************************
// 
void CAterMission::__MoveOwnAlways()
{
    if(m_pInnerMission) m_pInnerMission->MoveAlways();
}


// ****************************************************************
// 
void CAterMission::__MoveOwnBefore()
{
    if(m_pInnerMission) m_pInnerMission->MoveBefore();
}


// ****************************************************************
// 
void CAterMission::__MoveOwnMiddle()
{
    if(m_pInnerMission) m_pInnerMission->MoveMiddle();
}


// ****************************************************************
// 
void CAterMission::__MoveOwnAfter()
{
    if(m_pInnerMission) m_pInnerMission->MoveAfter();

    if(m_iNextID > -1)
    {
        this->LoadInnerMission(m_iNextID);
        m_iNextID = -1;
    }

    if(m_Turf.IsActive())
    {
        const coreFloat fOld = m_Turf.CalcPercent();

        g_pGame->GetBulletManagerPlayer()->ForEachBullet([this](const IBullet* pBullet)
        {
            m_Turf.DrawPoint(pBullet->GetPosition().xy() + 0.5f * pBullet->GetFlyMove(), 4.0f, SNOW_TYPE_ADD);
            m_Turf.DrawPoint(pBullet->GetPosition().xy(),                                4.0f, SNOW_TYPE_ADD);
        });

        g_pGame->GetBulletManagerEnemy()->ForEachBullet([this](const IBullet* pBullet)
        {
            if(pBullet->GetID() != CRayBullet::ID) return;

            m_Turf.DrawPoint(pBullet->GetPosition().xy() + 0.5f * pBullet->GetFlyMove(), 4.0f, SNOW_TYPE_REMOVE);
            m_Turf.DrawPoint(pBullet->GetPosition().xy(),                                4.0f, SNOW_TYPE_REMOVE);
        });

        const coreFloat fNew = m_Turf.CalcPercent();

        if(m_bTurfState)
        {
            if((fOld > 0.1f) && (fNew <= 0.1f))
            {
                m_Turf.DrawAll(SNOW_TYPE_REMOVE);
                m_Turf.Flash();

                m_bTurfState = false;
            }
        }
        else
        {
            if((fOld < 0.5f) && (fNew >= 0.5f))
            {
                m_Turf.DrawAll(SNOW_TYPE_ADD);
                m_Turf.Flash();

                m_bTurfState = true;
            }
        }
    }

    // 
    m_Turf.Move();
}