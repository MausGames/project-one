///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_ENEMY_H_
#define _P1_GUARD_ENEMY_H_

// TODO 4: manager: Find, ForEach, ForEachAll -> typed
// TODO 3: implement own enemy-types for custom-enemies which would require instancing
// TODO 4: get rid of ENEMY_SIZE_FACTOR, because lots of places override it directly anyway
// TODO 4: move parent-child system to custom-enemy or boss-enemy, if not elsewhere required
// TODO 3: scripted enemy rotation should use DefaultRotate/DefaultOrientate instead of manually using coreVector2::Direction + SetDirection/SetOrientation, to utilize the rota cache
// TODO 1: completely remove PlayerSide aiming (for coop)


// ****************************************************************
// enemy definitions
#define ENEMY_SET_COUNT   (16u)     // 
#define ENEMY_SIZE_FACTOR (1.05f)   // 

enum EEnemyStatus : coreUint32
{
    ENEMY_STATUS_DEAD         = 0x0001u,   // completely removed from the game
    ENEMY_STATUS_ASSIGNED     = 0x0002u,   // enemy is currently assigned to something
    ENEMY_STATUS_CHILD        = 0x0004u,   // 
    ENEMY_STATUS_SHIELDED     = 0x0008u,   // TODO 1: currently not used, needs to be automatic ? 
    ENEMY_STATUS_BOSS         = 0x0010u,   // 
    ENEMY_STATUS_SINGLE       = 0x0020u,   // 
    ENEMY_STATUS_ENERGY       = 0x0040u,   // 
    ENEMY_STATUS_BOTTOM       = 0x0080u,   // 
    ENEMY_STATUS_TOP          = 0x0100u,   //       
    ENEMY_STATUS_INVINCIBLE   = 0x0200u,   // 
    ENEMY_STATUS_DAMAGING     = 0x0400u,   // TODO 1: not required anymore ? + damaging effect    maybe keep for marking but remove SECRET
    ENEMY_STATUS_IMMORTAL     = 0x0800u,   // 
    ENEMY_STATUS_GHOST_PLAYER = 0x1000u,   // 
    ENEMY_STATUS_GHOST_BULLET = 0x2000u,   // 
    ENEMY_STATUS_GHOST        = ENEMY_STATUS_GHOST_PLAYER | ENEMY_STATUS_GHOST_BULLET,
    ENEMY_STATUS_HIDDEN       = 0x4000u,   // 
    ENEMY_STATUS_WORTHLESS    = 0x8000u,   // 
    
    ENEMY_STATUS_LIGHT         = 0x00010000u,
    ENEMY_STATUS_FLAT          = 0x00020000u,
    ENEMY_STATUS_SECRET        = 0x00040000u,
    ENEMY_STATUS_CUSTOM        = 0x00080000u,
    ENEMY_STATUS_CHAIN         = 0x00100000u,
    ENEMY_STATUS_KEEPVOLUME    = 0x00200000u,
    ENEMY_STATUS_SKIPEXPLOSION = 0x00400000u,
    ENEMY_STATUS_CRASH         = 0x00800000u,
    ENEMY_STATUS_DEACTIVATE    = 0x01000000u,
    ENEMY_STATUS_NODELAY       = 0x02000000u
   // ENEMY_STATUS_UNDER = 0x20000u
};

    //ENEMY_STATUS_INVINCIBLE  = 0x0100u,   //    ### bullets are reflected (bubble)  
    //ENEMY_STATUS_DAMAGING    = 0x0200u,   //    ### collision causes damage (spikes)  
    //ENEMY_STATUS_IMMORTAL    = 0x0400u,   //    ### should not die, bullets fly through  
    //ENEMY_STATUS_GHOST       = 0x0800u,   //    ### no collisions with player or bullets anymore    

// ****************************************************************
// enemy entity interface
class INTERFACE IEnemy : public IShip
{
protected:
    coreFlow  m_fLifeTime;         // 
    coreFloat m_fLifeTimeBefore;   // 

    coreUint8 m_iLastAttacker;     // 
    coreBool  m_bWasDamaged;       // 
    coreInt16  m_iExtraDamage;
    coreInt32 m_iDamageForwarded;   // 

    coreSet<IEnemy*> m_apMember;   // 


public:
    IEnemy()noexcept;
    virtual ~IEnemy()override = default;

    FRIEND_CLASS(CEnemyManager)
    ENABLE_COPY (IEnemy)
    ENABLE_ID

    // configure the enemy
    void Configure(const coreInt32 iHealth, const coreVector3 vColor, const coreBool bInverted = false, const coreBool bIgnored = false, const coreBool bWhite = false);

    // render and move the enemy
    void Render()final;
    void Move  ()final;

    // reduce current health
    coreInt32 TakeDamage(const coreInt32 iDamage, const coreUint8 iElement, const coreVector2 vImpact, CPlayer* OUTPUT pAttacker, const coreBool bNeutral);

    // control life and death
    void Resurrect();
    void Kill     (const coreBool bAnimated);

    // reset base properties
    void ResetProperties();

    // 
    void ApplyScore(CPlayer* OUTPUT pPlayer);
    void ApplyScore();

    // 
    void TrackEnemy();

    // 
    void RefreshColorAll(const coreFloat fFactor);
    void RefreshColorAll();
    void InvokeBlinkAll ();
    
    inline void SetBaseColor(const coreVector3 vColor, const coreBool bInverted = false, const coreBool bIgnored = false, const coreBool bWhite = false)
    {
        this->IShip::SetBaseColor(vColor * Core::Rand->Float(0.8f, 1.0f), bInverted, bIgnored, bWhite);    // TODO 1: what if function is called repeatedly, maybe base on address, or just check all occasions
    }

    // 
    inline const coreBool& WasDamaged()const {return m_bWasDamaged;}
    
    inline const coreInt32& GetDamageForwarded()const {return m_iDamageForwarded;}
    inline void ResetDamageForwarded() {m_iDamageForwarded = 0;}

    // 
    inline coreBool IsParent ()const {return !m_apMember.empty() && !HAS_FLAG(m_iStatus, ENEMY_STATUS_CHILD);}
    inline coreBool IsChild  ()const {return !m_apMember.empty() &&  HAS_FLAG(m_iStatus, ENEMY_STATUS_CHILD);}
    inline IEnemy*  GetParent()const {ASSERT(this->IsChild()) return m_apMember.front();}

    //
    void ChangeToBottom();
    void ChangeToTop   ();
    void ChangeToNormal();
    
    inline coreUintW GetOutlineStyle()const {return HAS_FLAG(m_iStatus, ENEMY_STATUS_LIGHT) ? OUTLINE_STYLE_LIGHT : (HAS_FLAG(m_iStatus, ENEMY_STATUS_FLAT) ? OUTLINE_STYLE_FLAT_FULL : OUTLINE_STYLE_FULL);}

    // 
    CPlayer*    LastAttacker        ()const;
    coreUintW   LastAttackerIndex   ()const;
    CPlayer*    NearestPlayerSide   ()const;
    CPlayer*    NearestPlayerSideRev()const;
    CPlayer*    NearestPlayerDual   (const coreUintW iIndex)const;
    coreVector2 AimAtPlayerSide     ()const;
    coreVector2 AimAtPlayerSideRev  ()const;
    coreVector2 AimAtPlayerDual     (const coreUintW iIndex)const;

    // get object properties
    inline  const coreFloat& GetLifeTime      ()const {return m_fLifeTime;}
    inline  const coreFloat& GetLifeTimeBefore()const {return m_fLifeTimeBefore;}
    virtual ESoundEffect     GetExplosionSound()const {return SOUND_ENEMY_EXPLOSION_09;}
    virtual coreFloat        GetExplosionPitch()const {return 1.0f;}

    // enemy configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "object_ship_blink_inst_program";}
    static constexpr coreUintW       ConfigReserve             () {return 2u;}


protected:
    // 
    void _SetParent(IEnemy* pParent);


private:
    // own routines for derived classes (render functions executed by manager)
    virtual void __ResurrectOwn   ()                         {}
    virtual void __KillOwn        (const coreBool bAnimated) {}
    virtual void __RenderOwnBottom()                         {}
    virtual void __RenderOwnUnder ()                         {}
    virtual void __RenderOwnOver  ()                         {}
    virtual void __RenderOwnTop   ()                         {}
    virtual void __MoveOwn        ()                         {}
};


// ****************************************************************
// enemy manager class
class CEnemyManager final
{
private:
    // enemy set structure
    struct INTERFACE SEnemySetGen
    {
        coreBatchList oEnemyActive;   // list with active enemies
        coreUintW     iTopEnemy;      // 

        SEnemySetGen()noexcept;
        virtual ~SEnemySetGen() = default;
    };
    template <typename T> struct SEnemySet final : public SEnemySetGen
    {
        coreMemoryPool oMemoryPool;   // 
        coreList<T*>   apEnemyPool;   // semi-dynamic container with all enemies

        SEnemySet()noexcept;
        ~SEnemySet()final;
    };


private:
    SEnemySetGen*    m_apEnemySet[ENEMY_SET_COUNT];   // enemy sets (each for a different inherited enemy class)
    coreSet<IEnemy*> m_apAdditional;                  // pointers to additional enemies


public:
    CEnemyManager()noexcept;
    ~CEnemyManager();

    DISABLE_COPY(CEnemyManager)

    // render and move the enemy manager
    void Render      ();
    void RenderBottom();
    void RenderUnder ();
    void RenderOver  ();
    void RenderTop   ();
    void MoveBefore  ();
    void MoveMiddle  ();
    void MoveAfter   ();

    // add and remove enemies
    template <typename T> RETURN_RESTRICT T* AllocateEnemy();
    void FreeEnemy   (IEnemy** OUTPUT ppEnemy);
    void ClearEnemies(const coreBool bAnimated);

    // 
    IEnemy* FindEnemy   (const coreVector2 vPosition)const;
    IEnemy* FindEnemyRev(const coreVector2 vPosition)const;
    template <typename F> FORCE_INLINE void ForEachEnemy(F&& nFunction)const;   // [](IEnemy* OUTPUT pEnemy) -> void

    // 
    template <typename T> void PrefetchEnemy();
    template <typename T> void ReserveEnemy(const coreUintW iNumEnemies);

    // 
    inline void BindEnemy  (IEnemy* pEnemy) {ASSERT(!m_apAdditional.count(pEnemy)) m_apAdditional.insert(pEnemy);}
    inline void UnbindEnemy(IEnemy* pEnemy) {ASSERT( m_apAdditional.count(pEnemy)) m_apAdditional.erase (pEnemy);}

    // 
    inline coreUintW GetNumEnemiesAlive()const {coreUintW iNum = 0u; this->ForEachEnemy([&](void*) {++iNum;}); return iNum;}
};


// ****************************************************************
// enemy squad class
class CEnemySquad final
{
private:
    coreList<IEnemy*> m_apEnemy;   // 


public:
    CEnemySquad() = default;
    ~CEnemySquad();

    FRIEND_CLASS(CEnemyManager)
    ENABLE_COPY (CEnemySquad)

    // 
    template <typename T> void AllocateEnemies(const coreUint8 iNumEnemies);
    void FreeEnemies();
    void ClearEnemies(const coreBool bAnimated)const;

    // 
    IEnemy* FindEnemy   (const coreVector2 vPosition)const;
    IEnemy* FindEnemyRev(const coreVector2 vPosition)const;
    template <typename F> FORCE_INLINE void ForEachEnemy   (F&& nFunction)const;   // [](IEnemy* OUTPUT pEnemy, const coreUintW i) -> void
    template <typename F> FORCE_INLINE void ForEachEnemyAll(F&& nFunction)const;   // [](IEnemy* OUTPUT pEnemy, const coreUintW i) -> void

    // 
    inline IEnemy*   GetEnemy(const coreUintW iIndex)const {ASSERT(iIndex < m_apEnemy.size()) return m_apEnemy[iIndex];}
    inline coreUintW GetIndex(const IEnemy*   pEnemy)const {const coreUintW iIndex = m_apEnemy.index_first(c_cast<IEnemy*>(pEnemy)); ASSERT(iIndex < m_apEnemy.size()) return iIndex;}

    // 
    inline coreUintW GetNumEnemies        ()const {return m_apEnemy.size();}
    inline coreUintW GetNumEnemiesAlive   ()const {return std::count_if(m_apEnemy.begin(), m_apEnemy.end(), [](const IEnemy* pEnemy) {return !pEnemy->HasStatus(ENEMY_STATUS_DEAD);});}
    inline coreFloat GetNumEnemiesAlivePct()const {return I_TO_F(this->GetNumEnemiesAlive()) / I_TO_F(this->GetNumEnemies());}
    inline coreBool  IsFinished           ()const {return std::none_of (m_apEnemy.begin(), m_apEnemy.end(), [](const IEnemy* pEnemy) {return !pEnemy->HasStatus(ENEMY_STATUS_DEAD);});}


private:
    // 
    static CEnemyManager* __GetDefaultEnemyManager();
};


// ****************************************************************
// dummy enemy class
class CDummyEnemy final : public IEnemy
{
public:
    CDummyEnemy()noexcept;

    ENABLE_COPY(CDummyEnemy)
    ASSIGN_ID(0, "Dummy")
};


// ****************************************************************
// scout enemy class
class CScoutEnemy final : public IEnemy
{
public:
    CScoutEnemy()noexcept;

    ENABLE_COPY(CScoutEnemy)
    ASSIGN_ID(1, "Scout")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_09;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 32u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
};


// ****************************************************************
// warrior enemy class
class CWarriorEnemy final : public IEnemy
{
public:
    CWarriorEnemy()noexcept;

    ENABLE_COPY(CWarriorEnemy)
    ASSIGN_ID(2, "Warrior")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_02;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 16u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
};


// ****************************************************************
// star enemy class
class CStarEnemy final : public IEnemy
{
private:
    coreFlow m_fAngle;   // rotation angle


public:
    CStarEnemy()noexcept;

    ENABLE_COPY(CStarEnemy)
    ASSIGN_ID(3, "Star")

    // 
    void ResetProperties() {IEnemy::ResetProperties(); m_fAngle = 0.0f;}

    // 
    inline void SetAngle(const coreFloat fAngle) {m_fAngle = fAngle;}

    // get object properties
    inline const coreFloat& GetAngle         ()const       {return m_fAngle;}
    inline ESoundEffect     GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_10;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 32u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
    void __MoveOwn     ()final;
};


// ****************************************************************
// arrow enemy class
class CArrowEnemy final : public IEnemy
{
private:
    coreFlow m_fAngle;   // rotation angle


public:
    CArrowEnemy()noexcept;

    ENABLE_COPY(CArrowEnemy)
    ASSIGN_ID(4, "Arrow")

    // 
    void ResetProperties() {IEnemy::ResetProperties(); m_fAngle = 0.0f;}

    // 
    inline void SetAngle(const coreFloat fAngle) {m_fAngle = fAngle;}

    // get object properties
    inline const coreFloat& GetAngle         ()const       {return m_fAngle;}
    inline ESoundEffect     GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_04;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 32u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
    void __MoveOwn     ()final;
};


// ****************************************************************
// miner enemy class
class CMinerEnemy final : public IEnemy
{
public:
    CMinerEnemy()noexcept;

    ENABLE_COPY(CMinerEnemy)
    ASSIGN_ID(5, "Miner")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_04;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 16u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
};


// ****************************************************************
// freezer enemy class
class CFreezerEnemy final : public IEnemy
{
private:
    coreFlow m_fAngle;   // rotation angle


public:
    CFreezerEnemy()noexcept;

    ENABLE_COPY(CFreezerEnemy)
    ASSIGN_ID(6, "Freezer")

    // 
    void ResetProperties() {IEnemy::ResetProperties(); m_fAngle = 0.0f;}

    // 
    inline void SetAngle(const coreFloat fAngle) {m_fAngle = fAngle;}

    // get object properties
    inline const coreFloat& GetAngle         ()const       {return m_fAngle;}
    inline ESoundEffect     GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_02;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 16u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
    void __MoveOwn     ()final;
};


// ****************************************************************
// cinder enemy class
class CCinderEnemy final : public IEnemy
{
private:
    coreFlow m_fAngle;   // rotation angle


public:
    CCinderEnemy()noexcept;

    ENABLE_COPY(CCinderEnemy)
    ASSIGN_ID(7, "Cinder")

    // 
    void ResetProperties() {IEnemy::ResetProperties(); m_fAngle = 0.0f;}

    // 
    inline void SetAngle(const coreFloat fAngle) {m_fAngle = fAngle;}

    // get object properties
    inline const coreFloat& GetAngle         ()const       {return m_fAngle;}
    inline ESoundEffect     GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_07;}

    // enemy configuration values
    static constexpr coreUintW ConfigReserve() {return 32u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
    void __MoveOwn     ()final;
};


// ****************************************************************
// meteor enemy class
class CMeteorEnemy final : public IEnemy
{
public:
    CMeteorEnemy()noexcept;

    ENABLE_COPY(CMeteorEnemy)
    ASSIGN_ID(8, "Meteor")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_07;}
    inline coreFloat    GetExplosionPitch()const final {return 0.5f + 0.5f * (4.5f / this->GetSize().x);}

    // enemy configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "object_meteor_blink_inst_program";}
    static constexpr coreUintW       ConfigReserve()              {return 32u;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
};


// ****************************************************************
// UFO enemy class
class CUfoEnemy final : public IEnemy
{
public:
    CUfoEnemy()noexcept;

    ENABLE_COPY(CUfoEnemy)
    ASSIGN_ID(9, "UFO")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_06;}


private:
    // execute own routines
    void __ResurrectOwn()final;
    void __KillOwn     (const coreBool bAnimated)final;
};


// ****************************************************************
// core enemy class
class CCoreEnemy final : public IEnemy
{
public:
    CCoreEnemy()noexcept;

    ENABLE_COPY(CCoreEnemy)
    ASSIGN_ID(10, "Core")

    // get object properties
    inline ESoundEffect GetExplosionSound()const final {return SOUND_ENEMY_EXPLOSION_06;}
};


// ****************************************************************
// custom enemy class
class CCustomEnemy final : public IEnemy
{
public:
    CCustomEnemy()noexcept;
    ~CCustomEnemy()final;

    ENABLE_COPY(CCustomEnemy)
    ASSIGN_ID(666, "Custom")

    // 
    inline void SetParent(IEnemy* pParent) {this->_SetParent(pParent);}
};


// ****************************************************************
// repair enemy class
class CRepairEnemy final : public IEnemy
{
private:
    CPlayer* m_pPlayer;         // 

    coreVector2 m_vDirection;   // 
    coreFlow    m_fAnimation;   // 

    coreObject3D m_Bubble;      // 
    CLodObject   m_Ship;        // 


public:
    CRepairEnemy()noexcept;
    ~CRepairEnemy()final;

    ENABLE_COPY(CRepairEnemy)
    ASSIGN_ID(1337, "Repair")

    // 
    void AssignPlayer(CPlayer* pPlayer);

    // 
    inline CPlayer* GetPlayer()const {return m_pPlayer;}


private:
    // execute own routines
    void __ResurrectOwn ()final;
    void __KillOwn      (const coreBool bAnimated)final;
    void __RenderOwnOver()final;
    void __MoveOwn      ()final;
};


// ****************************************************************
// constructor
template <typename T> CEnemyManager::SEnemySet<T>::SEnemySet()noexcept
{
    STATIC_ASSERT(T::ID != CCustomEnemy::ID)

    // set shader-program
    oEnemyActive.DefineProgram(T::ConfigProgramInstancedName());

    // 
    oEnemyActive.CreateCustom(sizeof(coreFloat), [](coreVertexBuffer* OUTPUT pBuffer)
    {
        pBuffer->DefineAttribute(SHIP_SHADER_ATTRIBUTE_BLINK_NUM, CORE_VERTEX_SPEC_FLOAT_1X32, 0u, 0u);
    },
    [](coreByte* OUTPUT pData, const coreObject3D* pEnemy)
    {
        (*r_cast<coreFloat*>(pData)) = d_cast<const IEnemy*>(pEnemy)->GetBlink();
    },
    [](const coreProgramPtr& pProgram, const coreObject3D* pEnemy)
    {
        d_cast<const IEnemy*>(pEnemy)->_EnableBlink(pProgram);
    });

    // add enemy set to global shadow and outline
    CShadow::GetGlobalContainer()->BindList(&oEnemyActive);
    g_pOutline->GetStyle(OUTLINE_STYLE_FULL)->BindList(&oEnemyActive);

    // 
    oMemoryPool.Configure(sizeof(T), T::ConfigReserve());

    // init list and pool size
    oEnemyActive.Reallocate(T::ConfigReserve());
    apEnemyPool .resize    (T::ConfigReserve());
    apEnemyPool[0] = POOLED_NEW(oMemoryPool, T);   // already request resources
}


// ****************************************************************
// destructor
template <typename T> CEnemyManager::SEnemySet<T>::SEnemySet::~SEnemySet()
{
    // 
    oMemoryPool.Shutdown();
    FOR_EACH(it, apEnemyPool) POOLED_DELETE(oMemoryPool, *it)

    // remove enemy set from global shadow and outline
    CShadow::GetGlobalContainer()->UnbindList(&oEnemyActive);
    g_pOutline->GetStyle(OUTLINE_STYLE_FULL)->UnbindList(&oEnemyActive);

    // clear memory
    apEnemyPool.clear();
}


// ****************************************************************
// add enemy to the game
template <typename T> RETURN_RESTRICT T* CEnemyManager::AllocateEnemy()
{
    // get requested enemy set
    this->PrefetchEnemy<T>();
    SEnemySet<T>* pSet = d_cast<SEnemySet<T>*>(m_apEnemySet[T::ID]);

    // save current pool size
    const coreUintW iSize = pSet->apEnemyPool.size();
    ASSERT(iSize)

    // loop through all enemies
    while(pSet->iTopEnemy < iSize)
    {
        // check current enemy status
        T*& pEnemy = pSet->apEnemyPool[pSet->iTopEnemy++];
        if(!pEnemy) pEnemy = POOLED_NEW(pSet->oMemoryPool, T);
        if(!pEnemy->HasStatus(ENEMY_STATUS_ASSIGNED))
        {
            // prepare enemy and add to active list
            pEnemy->ResetProperties();
            pEnemy->AddStatus(ENEMY_STATUS_ASSIGNED);
            pSet->oEnemyActive.BindObject(pEnemy);

            return pEnemy;
        }
    }

    // increase list and pool size by 100%
    pSet->oEnemyActive.Reallocate(iSize * 2u);
    pSet->apEnemyPool .resize    (iSize * 2u);

    // execute again with first new enemy
    return this->AllocateEnemy<T>();
}


// ****************************************************************
// 
template <typename F> FORCE_INLINE void CEnemyManager::ForEachEnemy(F&& nFunction)const
{
    // 
    const coreList<coreObject3D*>& apEnemyList = Core::Manager::Object->GetObjectList(TYPE_ENEMY);
    FOR_EACH(it, apEnemyList)
    {
        IEnemy* pEnemy = d_cast<IEnemy*>(*it);
        if(!pEnemy || pEnemy->IsChild()) continue;

        // 
        nFunction(pEnemy);
    }
}


// ****************************************************************
// 
template <typename T> void CEnemyManager::PrefetchEnemy()
{
    STATIC_ASSERT(T::ID < ENEMY_SET_COUNT)

    if(!m_apEnemySet[T::ID])
    {
        // create new enemy set
        m_apEnemySet[T::ID] = new SEnemySet<T>();

        Core::Log->Info("Enemy Set (%s) created", T::Name);
    }
}


// ****************************************************************
// 
template <typename T> void CEnemyManager::ReserveEnemy(const coreUintW iNumEnemies)
{
    // get requested enemy set
    this->PrefetchEnemy<T>();
    SEnemySet<T>* pSet = d_cast<SEnemySet<T>*>(m_apEnemySet[T::ID]);

    if(pSet->apEnemyPool.size() < pSet->iTopEnemy + iNumEnemies)
    {
        const coreUintW iNumPot = coreMath::CeilPot(pSet->iTopEnemy + iNumEnemies);

        // increase list and pool size by power of two
        pSet->oEnemyActive.Reallocate(iNumPot);
        pSet->apEnemyPool .resize    (iNumPot);
    }
}


// ****************************************************************
// 
template <typename T> void CEnemySquad::AllocateEnemies(const coreUint8 iNumEnemies)
{
    ASSERT(iNumEnemies)

    // 
    ASSERT(m_apEnemy.empty())
    m_apEnemy.reserve(iNumEnemies);

    // 
    CEnemySquad::__GetDefaultEnemyManager()->ReserveEnemy<T>(iNumEnemies);

    // 
    for(coreUintW i = iNumEnemies; i--; )
    {
        T* pEnemy = CEnemySquad::__GetDefaultEnemyManager()->AllocateEnemy<T>();
        m_apEnemy.push_back_unsafe(pEnemy);
    }
}


// ****************************************************************
// 
template <typename F> FORCE_INLINE void CEnemySquad::ForEachEnemy(F&& nFunction)const
{
    const std::span apEnemySpan = m_apEnemy;

    // 
    for(coreUintW i = 0u, ie = apEnemySpan.size(); i < ie; ++i)
    {
        IEnemy* pEnemy = apEnemySpan[i];
        if(pEnemy->HasStatus(ENEMY_STATUS_DEAD) && !pEnemy->ReachedDeath()) continue;    // # for scripting

        // 
        nFunction(pEnemy, i);
        ASSERT(m_apEnemy.is_valid(apEnemySpan))
    }
}

template <typename F> FORCE_INLINE void CEnemySquad::ForEachEnemyAll(F&& nFunction)const
{
    const std::span apEnemySpan = m_apEnemy;

    // 
    for(coreUintW i = 0u, ie = apEnemySpan.size(); i < ie; ++i)
    {
        // 
        nFunction(apEnemySpan[i], i);
        ASSERT(m_apEnemy.is_valid(apEnemySpan))
    }
}


#endif // _P1_GUARD_ENEMY_H_