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
IEnemy::IEnemy()noexcept
: m_fLifeTime        (0.0f)
, m_fLifeTimeBefore  (0.0f)
, m_iLastAttacker    (0u)
, m_bWasDamaged      (false)
, m_iExtraDamage     (0)
, m_iDamageForwarded (0)
{
    // load object resources
    this->DefineTexture(0u, "ship_enemy.png");
    this->DefineProgram("object_ship_blink_program");

    // reset base properties
    this->ResetProperties();
}


// ****************************************************************
// configure the enemy
void IEnemy::Configure(const coreInt32 iHealth, const coreVector3 vColor, const coreBool bInverted, const coreBool bIgnored, const coreBool bWhite)
{
    // set health and color
    this->SetMaxHealth(iHealth);
    this->SetBaseColor(vColor, bInverted, bIgnored, bWhite);
}


// ****************************************************************
// render the enemy
void IEnemy::Render()
{
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM))
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP))
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))
    {
        // 
        this->_EnableBlink();

        // 
        CLodObject::RenderHighObject(this);
    }
}


// ****************************************************************
// move the enemy
void IEnemy::Move()
{
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))
    {
        // 
        m_fLifeTimeBefore = m_fLifeTime;
        m_fLifeTime.Update(1.0f);

        // call individual move routines
        this->__MoveOwn();

        // move the 3d-object
        this->coreObject3D::Move();

        // 
        m_bWasDamaged = false;

        // 
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))   // may change in __MoveOwn
        {
            if(g_pForeground->IsVisibleObject(this))
            {
                this->SetEnabled(HAS_FLAG(m_iStatus, ENEMY_STATUS_HIDDEN) ? CORE_OBJECT_ENABLE_MOVE : CORE_OBJECT_ENABLE_ALL);
                this->ChangeType(TYPE_ENEMY);   // # make it available in CEnemyManager::ForEachEnemy
            }
            else
            {
                this->SetEnabled(CORE_OBJECT_ENABLE_MOVE);
            }

            // reduce collision overhead for ghost enemies without bounding volume
            const coreModelPtr& pLowQuad = Core::Manager::Object->GetLowQuad();
            if(HAS_FLAG(m_iStatus, ENEMY_STATUS_GHOST) && !HAS_FLAG(m_iStatus, ENEMY_STATUS_KEEPVOLUME))
            {
                if(m_pVolume.GetHandle() == NULL) this->DefineVolume(pLowQuad);
            }
            else
            {
                if(m_pVolume.GetHandle() == pLowQuad.GetHandle()) this->DefineVolume(NULL);
            }

            // 
            if(STATIC_ISVALID(g_pGame))
            {
                if(HAS_FLAG(m_iStatus, ENEMY_STATUS_INVINCIBLE) && !HAS_FLAG(m_iStatus, ENEMY_STATUS_SECRET)) g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_INVINCIBLE)->BindEnemy  (this);
                else                                                                                          g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_INVINCIBLE)->UnbindEnemy(this);
                    //if(HAS_FLAG(m_iStatus, ENEMY_STATUS_DAMAGING)   && !HAS_FLAG(m_iStatus, ENEMY_STATUS_SECRET)) g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_DAMAGING)  ->BindEnemy  (this);
                    //else                                                                                          g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_DAMAGING)  ->UnbindEnemy(this);
                // TODO 1: same shield state is checked in both types
            }
        }
    }

    // 
    this->_UpdateAlwaysAfter();
}


// ****************************************************************
// reduce current health
coreInt32 IEnemy::TakeDamage(const coreInt32 iDamage, const coreUint8 iElement, const coreVector2 vImpact, CPlayer* OUTPUT pAttacker, const coreBool bNeutral)
{
    ASSERT(STATIC_ISVALID(g_pGame))

    // 
    m_iLastAttacker = pAttacker ? g_pGame->GetPlayerIndex(pAttacker) : 0u;

    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_INVINCIBLE))
    {
        // 
        m_bWasDamaged = (iDamage != 0) && (m_iCurHealth != 0);   // TODO 1: can be overwritten in the same frame

        // forward to parent
        if(this->IsChild())
        {
            const coreInt32 iTaken = m_apMember.front()->TakeDamage(iDamage, iElement, vImpact, pAttacker, bNeutral);
            m_iDamageForwarded += iTaken;

            return iTaken;
        }

        if(iDamage)
        {
            coreInt32 iTaken;
            if(bNeutral)
            {
                // 
                iTaken = ABS(this->_TakeDamage(iDamage, iElement, vImpact));
            }
            else
            {
                // 
                const coreInt32 iPower = ((pAttacker && g_pGame->IsMulti()) || (this->GetCurHealth() == 1)) ? 1 : GAME_PLAYERS;

                // 
                const coreInt32 iTotal = iDamage * iPower * (g_pGame->IsEasy() ? 110 : 101) * (g_pGame->IsMulti() ? 110 : 100) + m_iExtraDamage;
                m_iExtraDamage = iTotal % 10000;

                // 
                iTaken = ABS(this->_TakeDamage(iTotal / 10000, iElement, vImpact) / iPower);
                ASSERT(coreMath::IsAligned(this->GetMaxHealth(), iPower))
            }

            if(iTaken)
            {
                // 
                this->RefreshColorAll();
                this->InvokeBlinkAll();

                if(pAttacker)
                {
                    // 
                    pAttacker->GetScoreTable()->RefreshCooldown();

                    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_WORTHLESS))
                    {
                        if(HAS_FLAG(m_iStatus, ENEMY_STATUS_BOSS) || HAS_FLAG(m_iStatus, ENEMY_STATUS_CHAIN))
                        {
                            // 
                            pAttacker->GetScoreTable()->AddChain(iTaken);
                        }

                        // 
                        pAttacker->GetDataTable()->EditCounterTotal  ()->iDamageGiven += iTaken;
                        pAttacker->GetDataTable()->EditCounterMission()->iDamageGiven += iTaken;
                        pAttacker->GetDataTable()->EditCounterSegment()->iDamageGiven += iTaken;

                        // 
                        g_pSave->EditGlobalStats      ()->iDamageGiven += iTaken;
                        g_pSave->EditLocalStatsArcade ()->iDamageGiven += iTaken;
                        g_pSave->EditLocalStatsMission()->iDamageGiven += iTaken;
                        g_pSave->EditLocalStatsSegment()->iDamageGiven += iTaken;
                    }
                }
            }

            if(!m_iCurHealth)
            {
                if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_IMMORTAL))
                {
                    // 
                    this->Kill(true);

                    // 
                    if(pAttacker) this->ApplyScore(pAttacker);
                }
            }

            return iTaken;
        }
    }

    return 0;
}


// ****************************************************************
// add enemy to the game
void IEnemy::Resurrect()
{
    // resurrect enemy
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD)) return;
    REMOVE_FLAG(m_iStatus, ENEMY_STATUS_DEAD)

    // 
    const coreBool bSingle = HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE);
    const coreBool bEnergy = HAS_FLAG(m_iStatus, ENEMY_STATUS_ENERGY);
    const coreBool bBottom = HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM);
    const coreBool bTop    = HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP);
    ASSERT(!bEnergy || bSingle)   
    //ASSERT(!bBottom || bSingle)   

    // 
    m_fLifeTime       = 0.0f;
    m_fLifeTimeBefore = 0.0f;
    
    m_bWasDamaged = false;
    
    m_iExtraDamage = 0;

    if(bEnergy)
    {
        // add ship to glow and outline
        g_pGlow->BindObject(this);
        if(!bBottom && !bTop) g_pOutline->GetStyle(this->GetOutlineStyle())->BindObject(this);
    }
    else if(bSingle)
    {
        // add ship to global shadow and outline
        CShadow::GetGlobalContainer()->BindObject(this);
        if(!bBottom && !bTop) g_pOutline->GetStyle(this->GetOutlineStyle())->BindObject(this);
    }

    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_BOSS))
    {
        // 
        if(this->IsParent()) FOR_EACH(it, m_apMember) (*it)->ChangeType(TYPE_ENEMY);
        this->ChangeType(TYPE_ENEMY);
    }

    // add ship to the game
    this->_Resurrect();
    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_HIDDEN)) this->SetEnabled(CORE_OBJECT_ENABLE_MOVE);

    // 
    this->__ResurrectOwn();

    // 
    if(this->IsParent()) FOR_EACH(it, m_apMember) (*it)->Resurrect();
}


// ****************************************************************
// remove enemy from the game
void IEnemy::Kill(const coreBool bAnimated)
{
    // kill enemy
    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD)) return;
    ADD_FLAG(m_iStatus, ENEMY_STATUS_DEAD)

    // 
    const coreBool bSingle = HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE);
    const coreBool bEnergy = HAS_FLAG(m_iStatus, ENEMY_STATUS_ENERGY);
    const coreBool bBottom = HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM);
    const coreBool bTop    = HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP);
    ASSERT(!bEnergy || bSingle)
    //ASSERT(!bBottom || bSingle)

    // 
    if(STATIC_ISVALID(g_pGame))
    {
        g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_INVINCIBLE)->UnbindEnemy(this);
        g_pGame->GetShieldManager()->GetEffect(SHIELD_EFFECT_DAMAGING)  ->UnbindEnemy(this);
    }

    // 
    if(bAnimated && this->GetType())   // sollten am rand explodieren
    {
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_SKIPEXPLOSION))
        {
            // 
            if(HAS_BIT(m_iBaseColor, SHIP_INVERTED_BIT))
            {
                const coreVector3 vColor = (g_pEnvironment->GetBackground()->GetID() == CSnowBackground::ID) ? COLOR_FIRE_BLUE : COLOR_FIRE_ORANGE;
                g_pSpecialEffects->MacroDestructionColor(this, vColor);
            }
            else
            {
                g_pSpecialEffects->MacroDestructionDark(this);
            }

            // 
            const coreFloat fVolume = ((g_pEnvironment->GetBackground()->GetID() == CCloudBackground::ID) && (this->GetExplosionSound() == SOUND_ENEMY_EXPLOSION_10)) ? 0.8f : 1.0f;
            g_pSpecialEffects->PlaySound(this->GetPosition(), fVolume, this->GetExplosionPitch(), this->GetExplosionSound());

            // 
            if(STATIC_ISVALID(g_pGame) && HAS_FLAG(m_iStatus, ENEMY_STATUS_CRASH))
            {
                g_pGame->GetCrashManager()->AddCrash(*this, this->GetPosition().xy() - this->GetPosition().xy().Normalized() * 20.0f, NULL);
                //g_pGame->GetCrashManager()->AddCrash(*this, coreVector2(0.0f,0.0f), NULL);
            }
        }
    }

    if(bEnergy)
    {
        // remove ship from glow and outline
        g_pGlow->UnbindObject(this);
        if(!bBottom && !bTop) g_pOutline->GetStyle(this->GetOutlineStyle())->UnbindObject(this);
    }
    else if(bSingle)
    {
        // remove ship from global shadow and outline
        CShadow::GetGlobalContainer()->UnbindObject(this);
        if(!bBottom && !bTop) g_pOutline->GetStyle(this->GetOutlineStyle())->UnbindObject(this);
    }

    // disable collision
    this->ChangeType(0);

    // remove ship from the game
    this->_Kill(bAnimated);

    // 
    this->__KillOwn(bAnimated);

    // 
    if(this->IsParent()) FOR_EACH(it, m_apMember) (*it)->Kill(false);   // # never animate
}


// ****************************************************************
// reset base properties
void IEnemy::ResetProperties()
{
    // set object properties
    this->SetPosition         (coreVector3(HIDDEN_POS, 0.0f));
    this->SetSize             (coreVector3(1.0f, 1.0f, 1.0f) * ENEMY_SIZE_FACTOR);
    this->SetDirection        (coreVector3(0.0f,-1.0f, 0.0f));
    this->SetOrientation      (coreVector3(0.0f, 0.0f, 1.0f));
    this->SetCollisionModifier(coreVector3(1.0f, 1.0f, 1.0f));
    this->SetColor4           (coreVector4(1.0f, 1.0f, 1.0f, 1.0f));

    // set initial status
    m_iStatus = ENEMY_STATUS_DEAD;
}


// ****************************************************************
// 
void IEnemy::ApplyScore(CPlayer* OUTPUT pPlayer)
{
    ASSERT(STATIC_ISVALID(g_pGame))
    ASSERT(!HAS_FLAG(m_iStatus, ENEMY_STATUS_BOSS))

    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_WORTHLESS))
    {
        // 
        const coreUint32 iScore = pPlayer->GetScoreTable()->AddScore(g_pGame->RaiseValue(10u * m_iMaxHealth), true);
        pPlayer->GetScoreTable()->AddCombo(1u);

        // 
        g_pGame->GetCombatText()->DrawScore(iScore, this->GetPosition(), false);

        // 
        this->TrackEnemy();
    }
}

void IEnemy::ApplyScore()
{
    // 
    this->ApplyScore(this->LastAttacker());
}


// ****************************************************************
// 
void IEnemy::TrackEnemy()
{
    // 
    g_pSave->EditGlobalStats()->iEnemiesDone += 1u;
}


// ****************************************************************
// 
void IEnemy::RefreshColorAll(const coreFloat fFactor)
{
    // 
    this->RefreshColor(fFactor);

    // 
    if(this->IsParent())
    {
        FOR_EACH(it, m_apMember) (*it)->RefreshColor(fFactor);
    }

}

void IEnemy::RefreshColorAll()
{
    // 
    this->RefreshColorAll(this->GetCurHealthPct());
}


// ****************************************************************
// 
void IEnemy::InvokeBlinkAll()
{
    // 
    this->InvokeBlink();

    // 
    if(this->IsParent())
    {
        FOR_EACH(it, m_apMember)(*it)->InvokeBlink();
    }
}


// ****************************************************************
// 
void IEnemy::ChangeToBottom()
{
    //ASSERT(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))
    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))

    // 
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))
    {
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM) && !HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP))
            g_pOutline->GetStyle(this->GetOutlineStyle())->UnbindObject(this);
    }

    // 
    ADD_FLAG   (m_iStatus, ENEMY_STATUS_BOTTOM)
    REMOVE_FLAG(m_iStatus, ENEMY_STATUS_TOP)
}

void IEnemy::ChangeToTop()
{
    //ASSERT(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))
    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))

    // 
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))
    {
        if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM) && !HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP))
            g_pOutline->GetStyle(this->GetOutlineStyle())->UnbindObject(this);
    }

    // 
    REMOVE_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM)
    ADD_FLAG   (m_iStatus, ENEMY_STATUS_TOP)
}

void IEnemy::ChangeToNormal()
{
    //ASSERT(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))
    if(HAS_FLAG(m_iStatus, ENEMY_STATUS_SINGLE))

    // 
    if(!HAS_FLAG(m_iStatus, ENEMY_STATUS_DEAD))
    {
        if(HAS_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM) || HAS_FLAG(m_iStatus, ENEMY_STATUS_TOP))
            g_pOutline->GetStyle(this->GetOutlineStyle())->BindObject(this);
    }

    // 
    REMOVE_FLAG(m_iStatus, ENEMY_STATUS_BOTTOM)
    REMOVE_FLAG(m_iStatus, ENEMY_STATUS_TOP)
}


// ****************************************************************
// 
CPlayer* IEnemy::LastAttacker()const
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return g_pGame->GetPlayer(this->LastAttackerIndex());
}

coreUintW IEnemy::LastAttackerIndex()const
{
    // 
    ASSERT(m_iLastAttacker < GAME_PLAYERS)
    return m_iLastAttacker;
}


// ****************************************************************
// 
CPlayer* IEnemy::NearestPlayerSide()const
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return g_pGame->FindPlayerSide(this->GetPosition().xy());
}

CPlayer* IEnemy::NearestPlayerSideRev()const
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return g_pGame->FindPlayerSide(this->GetPosition().xy().InvertedX());
}

CPlayer* IEnemy::NearestPlayerDual(const coreUintW iIndex)const
{
    // 
    ASSERT(STATIC_ISVALID(g_pGame))
    return g_pGame->FindPlayerDual(iIndex);
}


// ****************************************************************
// 
coreVector2 IEnemy::AimAtPlayerSide()const
{
    // 
    return (this->NearestPlayerSide()->GetPosition().xy() - this->GetPosition().xy());
}

coreVector2 IEnemy::AimAtPlayerSideRev()const
{
    // 
    return (this->NearestPlayerSideRev()->GetPosition().xy() - this->GetPosition().xy());
}

coreVector2 IEnemy::AimAtPlayerDual(const coreUintW iIndex)const
{
    // 
    return (this->NearestPlayerDual(iIndex)->GetPosition().xy() - this->GetPosition().xy());
}


// ****************************************************************
// 
void IEnemy::_SetParent(IEnemy* pParent)
{
    ASSERT(!this->IsParent())

    if(!m_apMember.empty())
    {
        // 
        m_apMember.front()->m_apMember.erase(this);
        m_apMember.clear();
    }

    if(pParent)
    {
        ASSERT(!pParent->IsChild())

        // 
        m_apMember.insert(pParent);
        this->AddStatus(ENEMY_STATUS_CHILD);

        // 
        pParent->m_apMember.insert(this);
        pParent->RemoveStatus(ENEMY_STATUS_CHILD);
    }

    // 
    this->RefreshColor((pParent ? pParent : this)->GetCurHealthPct());
}


// ****************************************************************
// constructor
CEnemyManager::SEnemySetGen::SEnemySetGen()noexcept
: oEnemyActive ()
, iTopEnemy    (0u)
{
}


// ****************************************************************
// constructor
CEnemyManager::CEnemyManager()noexcept
: m_apEnemySet {}
{
}


// ****************************************************************
// destructor
CEnemyManager::~CEnemyManager()
{
    ASSERT(m_apAdditional.empty())

    // 
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
        SAFE_DELETE(m_apEnemySet[i])

    // clear memory
    m_apAdditional.clear();
}


// ****************************************************************
// render the enemy manager
void CEnemyManager::Render()
{
    // render all additional enemies
    FOR_EACH(it, m_apAdditional)
    {
        if((*it)->HasStatus(ENEMY_STATUS_DEAD))
            continue;

        (*it)->Render();
    }

    // loop through all enemy sets
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
    {
        if(!m_apEnemySet[i]) continue;
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;

        // 
        if(!pEnemyActive->GetNumEnabled()) continue;

        // render all active enemies
        CLodObject::RenderHighList(pEnemyActive);
    }
}

#define __RENDER_OWN(f)                                               \
{                                                                     \
    /* */                                                             \
    const auto nRenderFunc = [](IEnemy* OUTPUT pEnemy)                \
    {                                                                 \
        if(pEnemy->HasStatus(ENEMY_STATUS_DEAD))                      \
            return;                                                   \
                                                                      \
        pEnemy->f();                                                  \
    };                                                                \
                                                                      \
    /* render all additional enemies */                               \
    FOR_EACH(it, m_apAdditional)                                      \
        nRenderFunc(*it);                                             \
                                                                      \
    /* loop through all enemy sets */                                 \
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)                   \
    {                                                                 \
        if(!m_apEnemySet[i]) continue;                                \
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive; \
                                                                      \
        /* render all active enemies */                               \
        FOR_EACH(it, *pEnemyActive->List())                           \
            nRenderFunc(d_cast<IEnemy*>(*it));                        \
    }                                                                 \
} 

void CEnemyManager::RenderBottom()
{
    __RENDER_OWN(__RenderOwnBottom)

    DEPTH_PUSH

    /* */ 
    const auto nRenderFunc = [](IEnemy* OUTPUT pEnemy)
    {
        if(pEnemy->HasStatus(ENEMY_STATUS_DEAD))
            return;

        if(pEnemy->HasStatus(ENEMY_STATUS_BOTTOM))
        {
            pEnemy->_EnableBlink();

            // 
            CLodObject::RenderHighObject(pEnemy);
            g_pOutline->GetStyle(pEnemy->GetOutlineStyle())->ApplyObject(pEnemy);   // TODO 1: batching
        }
    };

    /* render all additional enemies */
    FOR_EACH(it, m_apAdditional)
        nRenderFunc(*it);

    /* loop through all enemy sets */
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
    {
        if(!m_apEnemySet[i]) continue;
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;

        /* render all active enemies */
        FOR_EACH(it, *pEnemyActive->List())
            nRenderFunc(d_cast<IEnemy*>(*it));
    }
}

void CEnemyManager::RenderUnder () {__RENDER_OWN(__RenderOwnUnder)}
void CEnemyManager::RenderOver  () {__RENDER_OWN(__RenderOwnOver)}
void CEnemyManager::RenderTop   () {

DEPTH_PUSH

    /* */                                                            
    const auto nRenderFunc2 = [](IEnemy* OUTPUT pEnemy)              
    {                                                                
        if(pEnemy->HasStatus(ENEMY_STATUS_DEAD))                     
            return;   
        
        if(pEnemy->HasStatus(ENEMY_STATUS_TOP))
        {
            pEnemy->_EnableBlink();
    
            // 
            CLodObject::RenderHighObject(pEnemy);
            g_pOutline->GetStyle(pEnemy->GetOutlineStyle())->ApplyObject(pEnemy);   // TODO 1: batching
        }
    };                                                               
                                                                     
    /* render all additional enemies */                              
    FOR_EACH(it, m_apAdditional)                                     
        nRenderFunc2(*it);                                           
                                                                     
    /* loop through all enemy sets */                                
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)                  
    {                                                                
        if(!m_apEnemySet[i]) continue;                               
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;
                                                                     
        /* render all active enemies */                              
        FOR_EACH(it, *pEnemyActive->List())                          
            nRenderFunc2(d_cast<IEnemy*>(*it));                      
    }                                                                
    
//glEnable(GL_DEPTH_TEST);

__RENDER_OWN(__RenderOwnTop)   // always after base
}

#undef __RENDER_OWN


// ****************************************************************
// move the enemy manager
void CEnemyManager::MoveBefore()
{
    // 
    FOR_EACH(it, m_apAdditional)
        (*it)->_UpdateAlwaysBefore();

    // 
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
    {
        if(!m_apEnemySet[i]) continue;
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;

        // 
        FOR_EACH(it, *pEnemyActive->List())
            d_cast<IEnemy*>(*it)->_UpdateAlwaysBefore();
    }
}

void CEnemyManager::MoveMiddle()
{
    // move all additional enemies (# bosses need to move before other enemies)
    FOR_EACH(it, m_apAdditional)
        (*it)->Move();

    // loop through all enemy sets
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
    {
        if(!m_apEnemySet[i]) continue;
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;

        // move the enemy set
        pEnemyActive->MoveNormal();
    }
}

void CEnemyManager::MoveAfter()
{
    // not used
}


// ****************************************************************
// 
void CEnemyManager::FreeEnemy(IEnemy** OUTPUT ppEnemy)
{
    IEnemy*       pEnemy    = (*ppEnemy);
    SEnemySetGen* pEnemySet = m_apEnemySet[pEnemy->GetID()];

    // 
    pEnemy->Kill(false);

    // 
    pEnemy->RemoveStatus(ENEMY_STATUS_ASSIGNED);
    pEnemySet->oEnemyActive.UnbindObject(pEnemy);

    // 
    pEnemySet->iTopEnemy = 0u;

    // 
    (*ppEnemy) = NULL;
}


// ****************************************************************
// remove all enemies
void CEnemyManager::ClearEnemies(const coreBool bAnimated)
{
    // loop trough all enemy sets
    for(coreUintW i = 0u; i < ENEMY_SET_COUNT; ++i)
    {
        if(!m_apEnemySet[i]) continue;
        coreBatchList* pEnemyActive = &m_apEnemySet[i]->oEnemyActive;

        // deactivate all active enemies
        FOR_EACH(it, *pEnemyActive->List())
            d_cast<IEnemy*>(*it)->Kill(bAnimated);
    }

    // deactivate all additional enemies
    FOR_EACH(it, m_apAdditional)
        (*it)->Kill(bAnimated);
}


// ****************************************************************
// 
IEnemy* CEnemyManager::FindEnemy(const coreVector2 vPosition)const
{
    // 
    IEnemy*   pEnemy = NULL;
    coreFloat fLenSq = FLT_MAX;

    // 
    this->ForEachEnemy([&](IEnemy* OUTPUT pCurEnemy)
    {
        // 
        const coreFloat fCurLenSq = (pCurEnemy->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq < fLenSq)
        {
            // 
            pEnemy = pCurEnemy;
            fLenSq = fCurLenSq;
        }
    });

    return pEnemy;
}


// ****************************************************************
// 
IEnemy* CEnemyManager::FindEnemyRev(const coreVector2 vPosition)const
{
    // 
    IEnemy*   pEnemy = NULL;
    coreFloat fLenSq = 0.0f;

    // 
    this->ForEachEnemy([&](IEnemy* OUTPUT pCurEnemy)
    {
        // 
        const coreFloat fCurLenSq = (pCurEnemy->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq > fLenSq)
        {
            // 
            pEnemy = pCurEnemy;
            fLenSq = fCurLenSq;
        }
    });

    return pEnemy;
}


// ****************************************************************
// destructor
CEnemySquad::~CEnemySquad()
{
    // 
    this->FreeEnemies();
}


// ****************************************************************
// 
void CEnemySquad::FreeEnemies()
{
    // 
    FOR_EACH(it, m_apEnemy)
        CEnemySquad::__GetDefaultEnemyManager()->FreeEnemy(&(*it));

    // clear memory
    m_apEnemy.clear();
}


// ****************************************************************
// 
void CEnemySquad::ClearEnemies(const coreBool bAnimated)const
{
    // 
    FOR_EACH(it, m_apEnemy)
        (*it)->Kill(bAnimated);
}


// ****************************************************************
// 
IEnemy* CEnemySquad::FindEnemy(const coreVector2 vPosition)const
{
    // 
    IEnemy*   pEnemy = NULL;
    coreFloat fLenSq = FLT_MAX;

    // 
    this->ForEachEnemy([&](IEnemy* OUTPUT pCurEnemy, const coreUintW i)
    {
        // 
        const coreFloat fCurLenSq = (pCurEnemy->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq < fLenSq)
        {
            // 
            pEnemy = pCurEnemy;
            fLenSq = fCurLenSq;
        }
    });

    return pEnemy;
}


// ****************************************************************
// 
IEnemy* CEnemySquad::FindEnemyRev(const coreVector2 vPosition)const
{
    // 
    IEnemy*   pEnemy = NULL;
    coreFloat fLenSq = 0.0f;

    // 
    this->ForEachEnemy([&](IEnemy* OUTPUT pCurEnemy, const coreUintW i)
    {
        // 
        const coreFloat fCurLenSq = (pCurEnemy->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq > fLenSq)
        {
            // 
            pEnemy = pCurEnemy;
            fLenSq = fCurLenSq;
        }
    });

    return pEnemy;
}


// ****************************************************************
// 
CEnemyManager* CEnemySquad::__GetDefaultEnemyManager()
{
    ASSERT(STATIC_ISVALID(g_pGame))
    return g_pGame->GetEnemyManager();
}


// ****************************************************************
// constructor
CDummyEnemy::CDummyEnemy()noexcept
{
    // load models
    this->DefineModelHigh(Core::Manager::Object->GetLowQuad());
    this->DefineModelLow (Core::Manager::Object->GetLowQuad());
}


// ****************************************************************
// constructor
CScoutEnemy::CScoutEnemy()noexcept
{
    // load models
    this->DefineModelHigh("ship_enemy_scout_high.md3");
    this->DefineModelLow ("ship_enemy_scout_low.md3");
    this->DefineVolume   ("ship_enemy_scout_volume.md3");
}


// ****************************************************************
// 
void CScoutEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_SCOUT);
}


// ****************************************************************
// 
void CScoutEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_SCOUT);
}


// ****************************************************************
// constructor
CWarriorEnemy::CWarriorEnemy()noexcept
{
    // load models
    this->DefineModelHigh("ship_enemy_warrior_high.md3");
    this->DefineModelLow ("ship_enemy_warrior_low.md3");
    this->DefineVolume   ("ship_enemy_warrior_volume.md3");
}


// ****************************************************************
// 
void CWarriorEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_WARRIOR);
}


// ****************************************************************
// 
void CWarriorEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_WARRIOR);
}


// ****************************************************************
// constructor
CStarEnemy::CStarEnemy()noexcept
: m_fAngle (0.0f)
{
    // load models
    this->DefineModelHigh("ship_enemy_star_high.md3");
    this->DefineModelLow ("ship_enemy_star_low.md3");
    this->DefineVolume   ("ship_enemy_star_volume.md3");
}


// ****************************************************************
// 
void CStarEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_STAR);
}


// ****************************************************************
// 
void CStarEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_STAR);
}


// ****************************************************************
// move the star enemy
void CStarEnemy::__MoveOwn()
{
    // update rotation angle (opposed to cinder enemy)
    m_fAngle.Update(-3.0f);

    // rotate around z-axis
    this->DefaultRotate(m_fAngle);
}


// ****************************************************************
// constructor
CArrowEnemy::CArrowEnemy()noexcept
: m_fAngle (0.0f)
{
    // load models
    this->DefineModelHigh("ship_enemy_arrow_high.md3");
    this->DefineModelLow ("ship_enemy_arrow_low.md3");
    this->DefineVolume   ("ship_enemy_arrow_volume.md3");
}


// ****************************************************************
// 
void CArrowEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_ARROW);
}


// ****************************************************************
// 
void CArrowEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_ARROW);
}


// ****************************************************************
// move the arrow enemy
void CArrowEnemy::__MoveOwn()
{
    // update rotation angle (opposed to freezer enemy)
    m_fAngle.Update(-3.0f);

    // rotate around direction axis
    this->DefaultOrientate(m_fAngle);
}


// ****************************************************************
// constructor
CMinerEnemy::CMinerEnemy()noexcept
{
    // load models
    this->DefineModelHigh("ship_enemy_miner_high.md3");
    this->DefineModelLow ("ship_enemy_miner_low.md3");
    this->DefineVolume   ("ship_enemy_miner_volume.md3");
}


// ****************************************************************
// 
void CMinerEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_MINER);
}


// ****************************************************************
// 
void CMinerEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_MINER);
}


// ****************************************************************
// constructor
CFreezerEnemy::CFreezerEnemy()noexcept
: m_fAngle (0.0f)
{
    // load models
    this->DefineModelHigh("ship_enemy_freezer_high.md3");
    this->DefineModelLow ("ship_enemy_freezer_low.md3");
    this->DefineVolume   ("ship_enemy_freezer_volume.md3");
}


// ****************************************************************
// 
void CFreezerEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_FREEZER);
}


// ****************************************************************
// 
void CFreezerEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_FREEZER);
}


// ****************************************************************
// move the freezer enemy
void CFreezerEnemy::__MoveOwn()
{
    // update rotation angle (opposed to arrow enemy)
    m_fAngle.Update(2.0f);

    // rotate around direction axis
    this->DefaultOrientate(m_fAngle);
}


// ****************************************************************
// constructor
CCinderEnemy::CCinderEnemy()noexcept
: m_fAngle (0.0f)
{
    // load models
    this->DefineModelHigh("ship_enemy_cinder_high.md3");
    this->DefineModelLow ("ship_enemy_cinder_low.md3");
    this->DefineVolume   ("ship_enemy_cinder_volume.md3");
}


// ****************************************************************
// 
void CCinderEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_CINDER);
}


// ****************************************************************
// 
void CCinderEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_CINDER);
}


// ****************************************************************
// move the cinder enemy
void CCinderEnemy::__MoveOwn()
{
    // update rotation angle (opposed to star enemy)
    m_fAngle.Update(2.0f);

    // rotate around the rotating direction axis
    this->DefaultMultiate(m_fAngle);
}


// ****************************************************************
// constructor
CMeteorEnemy::CMeteorEnemy()noexcept
{
    // load object resources
    this->DefineModelHigh("ship_meteor.md3");
    this->DefineModelLow ("ship_meteor.md3");
    this->DefineTexture  (0u, "environment_stone_diff.png");
    this->DefineTexture  (1u, "environment_stone_norm.png");
    this->DefineProgram  ("object_meteor_blink_program");
}


// ****************************************************************
// 
void CMeteorEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_METEOR);
}


// ****************************************************************
// 
void CMeteorEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_METEOR);
}


// ****************************************************************
// constructor
CUfoEnemy::CUfoEnemy()noexcept
{
    // load models
    this->DefineModelHigh("ship_enemy_miner_high.md3");
    this->DefineModelLow ("ship_enemy_miner_low.md3");
    this->DefineVolume   ("ship_enemy_miner_volume.md3");
}


// ****************************************************************
// 
void CUfoEnemy::__ResurrectOwn()
{
    // 
    g_pGame->GetExhaustManager()->BindEnemy(this, EXHAUST_TYPE_UFO);
}


// ****************************************************************
// 
void CUfoEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGame->GetExhaustManager()->UnbindEnemy(this, EXHAUST_TYPE_UFO);
}


// ****************************************************************
// constructor
CCoreEnemy::CCoreEnemy()noexcept
{
    // load models
    this->DefineModelHigh("ship_boss_messier_core.md3");
    this->DefineModelLow ("ship_boss_messier_core.md3");
    this->DefineVolume   ("ship_boss_messier_core_volume.md3");
}


// ****************************************************************
// constructor
CCustomEnemy::CCustomEnemy()noexcept
{
    // 
    this->AddStatus(ENEMY_STATUS_SINGLE);

    // 
    g_pGame->GetEnemyManager()->BindEnemy(this);
}


// ****************************************************************
// destructor
CCustomEnemy::~CCustomEnemy()
{
    // 
    this->Kill(false);

    // 
    g_pGame->GetEnemyManager()->UnbindEnemy(this);
}


// ****************************************************************
// constructor
CRepairEnemy::CRepairEnemy()noexcept
: m_pPlayer    (NULL)
, m_vDirection (coreVector2(0.0f,1.0f))
, m_fAnimation (0.0f)
{
    // 
    this->Configure(50, COLOR_SHIP_GREY);
    this->AddStatus(ENEMY_STATUS_SINGLE);
    this->AddStatus(ENEMY_STATUS_IMMORTAL);
    this->AddStatus(ENEMY_STATUS_GHOST_PLAYER);
    this->AddStatus(ENEMY_STATUS_HIDDEN);
    this->AddStatus(ENEMY_STATUS_WORTHLESS);

    // 
    g_pGame->GetEnemyManager()->BindEnemy(this);

    // 
    this->DefineModelHigh("object_sphere.md3");
    this->DefineModelLow ("object_sphere.md3");

    // 
    m_Bubble.DefineModel  ("object_sphere.md3");
    m_Bubble.DefineTexture(0u, "effect_energy.png");
    m_Bubble.DefineProgram("effect_energy_blink_flat_spheric_program");
    m_Bubble.SetColor4    (coreVector4(COLOR_ENERGY_WHITE * 0.6f, 0.0f));
    m_Bubble.SetTexSize   (coreVector2(1.0f,1.0f) * 3.5f);

    // 
    m_Ship.DefineTexture(0u, "effect_energy.png");
    m_Ship.DefineProgram("effect_energy_blink_invert_program");
    m_Ship.SetColor4    (coreVector4(COLOR_ENERGY_WHITE * 0.6f, 0.0f));
    m_Ship.SetTexSize   (coreVector2(1.0f,1.0f) * 0.6f);
}


// ****************************************************************
// destructor
CRepairEnemy::~CRepairEnemy()
{
    // 
    this->Kill(false);

    // 
    g_pGame->GetEnemyManager()->UnbindEnemy(this);
}


// ****************************************************************
// 
void CRepairEnemy::AssignPlayer(CPlayer* pPlayer)
{
    ASSERT(pPlayer)

    // 
    m_pPlayer = pPlayer;

    // 
    m_vDirection = coreVector2(-SIGN(pPlayer->GetPosition().x), -SIGN(pPlayer->GetPosition().y) * 2.0f).Normalized();
    m_fAnimation = 0.0f;

    // 
    this->SetPosition(pPlayer->GetPosition());
    this->SetSize    (pPlayer->GetSize    () * 5.0f);

    // 
    m_Ship.DefineModelHigh(pPlayer->GetModelHigh());
    m_Ship.DefineModelLow (pPlayer->GetModelLow ());

    // 
    m_Bubble.SetAlpha(0.0f);
    m_Ship  .SetAlpha(0.0f);
}


// ****************************************************************
// 
void CRepairEnemy::__ResurrectOwn()
{
    // 
    g_pGlow->BindObject(&m_Bubble);
    g_pGlow->BindObject(&m_Ship);
}


// ****************************************************************
// 
void CRepairEnemy::__KillOwn(const coreBool bAnimated)
{
    // 
    g_pGlow->UnbindObject(&m_Bubble);
    g_pGlow->UnbindObject(&m_Ship);

    // 
    m_pPlayer = NULL;
}


// ****************************************************************
// 
void CRepairEnemy::__RenderOwnOver()
{
    //DEPTH_PUSH   // # should not be used here, to prevent unexpected overflow

    glDepthFunc(GL_ALWAYS);
    {
        // 
        g_pOutline->GetStyle(OUTLINE_STYLE_FLAT_FULL)->ApplyObject(&m_Bubble);

        // 
        this->_EnableBlink(m_Bubble.GetProgram());
        m_Bubble.Render();

        // 
        g_pOutline->GetStyle(OUTLINE_STYLE_FULL)->ApplyObject(&m_Ship);
    }
    glDepthFunc(GL_LEQUAL);

    // 
    this->_EnableBlink(m_Ship.GetProgram());
    m_Ship.Render();
}


// ****************************************************************
// 
void CRepairEnemy::__MoveOwn()
{
    ASSERT(m_pPlayer)

    // 
    m_fAnimation.UpdateMod(0.2f, 4.0f);

    // 
    const coreUintW iIndex = g_pGame->GetPlayerIndex(m_pPlayer);
    const coreBool  bMove  = g_pGame->HasRepairMove(iIndex) && !m_pPlayer->HasStatus(PLAYER_STATUS_NO_INPUT_MOVE);

    // 
    if(!bMove) this->SetPosition(coreVector3(m_pPlayer->GetPosition().xy(), 0.0f));

    // 
    coreVector2       vNewPos = this->GetPosition().xy() + m_vDirection * (30.0f * TIME * (bMove ? 1.0f : 0.0f));
    const coreVector2 vNewDir = coreVector2::Direction(m_fAnimation * (8.0f*PI));
    const coreVector4 vArea   = m_pPlayer->GetArea();

    if(g_pGame->IsVersion(13u))
    {
        // 
             if((vNewPos.x < vArea.x) && (m_vDirection.x < 0.0f)) {vNewPos.x -= 2.0f * (vNewPos.x - vArea.x); m_vDirection.x =  ABS(m_vDirection.x);}
        else if((vNewPos.x > vArea.z) && (m_vDirection.x > 0.0f)) {vNewPos.x -= 2.0f * (vNewPos.x - vArea.z); m_vDirection.x = -ABS(m_vDirection.x);}
             if((vNewPos.y < vArea.y) && (m_vDirection.y < 0.0f)) {vNewPos.y -= 2.0f * (vNewPos.y - vArea.y); m_vDirection.y =  ABS(m_vDirection.y);}
        else if((vNewPos.y > vArea.w) && (m_vDirection.y > 0.0f)) {vNewPos.y -= 2.0f * (vNewPos.y - vArea.w); m_vDirection.y = -ABS(m_vDirection.y);}
    }
    else
    {
        // 
             if((vNewPos.x < vArea.x) && (m_vDirection.x < 0.0f)) m_vDirection.x =  ABS(m_vDirection.x);
        else if((vNewPos.x > vArea.z) && (m_vDirection.x > 0.0f)) m_vDirection.x = -ABS(m_vDirection.x);
             if((vNewPos.y < vArea.y) && (m_vDirection.y < 0.0f)) m_vDirection.y =  ABS(m_vDirection.y);
        else if((vNewPos.y > vArea.w) && (m_vDirection.y > 0.0f)) m_vDirection.y = -ABS(m_vDirection.y);
    }

    // 
    if(!m_pPlayer->HasStatus(PLAYER_STATUS_NO_INPUT_MOVE))
    {
        vNewPos.x = CLAMP(vNewPos.x, vArea.x, vArea.z);
        vNewPos.y = CLAMP(vNewPos.y, vArea.y, vArea.w);
    }

    // 
    this->SetPosition (coreVector3(vNewPos, 0.0f));
    this->SetDirection(coreVector3(vNewDir, 0.0f));

    // 
    const coreFloat fAlpha = MIN1(m_Bubble.GetAlpha() + 4.0f * TIME);

    // 
    m_Bubble.SetPosition (coreVector3(vNewPos, 0.0f));
    m_Bubble.SetDirection(coreVector3(vNewDir, 0.0f));
    m_Bubble.SetSize     (fAlpha * this->GetSize());
    m_Bubble.SetAlpha    (fAlpha);
    m_Bubble.SetTexOffset(coreVector2(0.0f, m_fAnimation * -0.5f));
    m_Bubble.Move();

    // 
    m_Ship.SetPosition (coreVector3(vNewPos, 0.0f));
    m_Ship.SetDirection(coreVector3(vNewDir, 0.0f));
    m_Ship.SetSize     (fAlpha * m_pPlayer->GetSize());
    m_Ship.SetAlpha    (fAlpha);
    m_Ship.SetTexOffset(coreVector2(0.0f, m_fAnimation * 0.5f));
    m_Ship.Move();

    // 
    m_pPlayer->SetPosition(this->GetPosition());
}