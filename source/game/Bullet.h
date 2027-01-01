///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_BULLET_H_
#define _P1_GUARD_BULLET_H_

// TODO 3: add memory pool for bullets, instead of always reallocating
// TODO 3: remove tons of template instantiations (also enemies ? other templates ?) (CreateBullet and AllocateEnemy create tons of symbols)
// TODO 3: sort bullet classes (color, enemy<>player, normal<>special), improve array indexing and caching
// TODO 2: lots of bullets with direction-outlines can create holes in outlines by nearly-invisible backsides (can this even be fixed ?)
// TODO 3: reorder bullets either yellow->green or green->yellow, so they are overlapping consistently (in default order)
// TODO 4: surge-bullets to wave-weapon, rename one of it (probably wave-weapon to surge-weapon, code-only anyway)
// TODO 4: ID 0 is not used
// TODO 4: check if ForEachBullet or ForEachBulletTypes is faster, and adjust all use-cases accordingly (also FindBullet* and GetNumBullets*)
// TODO 4: grow bullet code could be moved out of NevoMission to a GlobalMove function
// TODO 3: implement reserve-function, called before large bullet-requests >=100 (same for enemies, for every squad?)
// TODO 3: player bullets in the air (when jumping) overlap each other strangely (transparency of old bullets cover new bullets) and own outlines are sometimes rendered above


// ****************************************************************
// bullet definitions
#define BULLET_SET_COUNT        (20u)     // 
#define BULLET_SPEED_FACTOR     (30.0f)   // 
#define BULLET_DEPTH_FACTOR     (0.8f)    // 
#define BULLET_COLLISION_FACTOR (0.6f)    // (for enemy bullets) 

#define BULLET_SHADER_ATTRIBUTE_DEPTH     "a_v1Depth"
#define BULLET_SHADER_ATTRIBUTE_DEPTH_NUM (CORE_SHADER_ATTRIBUTE_USER_NUM + 0u)

enum EBulletStatus : coreUint8
{
    BULLET_STATUS_READY     = 0x01u,   // bullet is ready to be created
    BULLET_STATUS_ACTIVE    = 0x02u,   // bullet is currently flying around, doing stuff (no checking required, is managed)
    BULLET_STATUS_REFLECTED = 0x04u,   // 
    BULLET_STATUS_PENETRATE = 0x08u,   // TODO 1: remove    
    BULLET_STATUS_IMMORTAL  = 0x10u,   // 
    BULLET_STATUS_GHOST     = 0x20u,   // 
    BULLET_STATUS_FRESH     = 0x40u    // 
};


// ****************************************************************
// bullet interface
class INTERFACE IBullet : public coreObject3D
{
protected:
    coreInt32 m_iDamage;             // damage value
    coreFloat m_fSpeed;              // 
    IShip*    m_pOwner;              // associated owner of the bullet

    coreFloat m_fDepth;              // 
    coreFlow  m_fAnimation;          // animation value
    coreFlow  m_fFade;               // 

    coreUint8 m_iElement;            // 

    coreFlow    m_fFlyTime;          // 
    coreVector2 m_vFlyDir;           // 

    coreFloat m_fAnimSpeed;          // 

    static CRotaCache s_RotaCache;   // 


public:
    IBullet()noexcept;
    virtual ~IBullet()override = default;

    FRIEND_CLASS(CBulletManager)
    ENABLE_COPY (IBullet)
    ENABLE_ID

    // move the bullet
    void Move()final;

    // control status
    void Activate  (const coreInt32 iDamage, const coreFloat fSpeed, IShip* pOwner, const coreVector2 vPosition, const coreVector2 vDirection, const coreInt32 iType);
    void Deactivate(const coreBool bAnimated, const coreVector2 vImpact, const coreVector2 vForce);
    void Deactivate(const coreBool bAnimated, const coreVector2 vImpact);
    void Deactivate(const coreBool bAnimated);

    // 
    void Reflect(const coreObject3D* pObject, const coreVector2 vIntersection, const coreVector2 vForceNormal = coreVector2(0.0f,0.0f));

    // 
    void Ignore();

    // 
    inline IBullet* ChangeHeight           (const coreFloat   fValue)  {this->SetPosition         (coreVector3(this->GetPosition().xy(), fValue)); return this;}   // not related to tilting
    inline IBullet* ChangeSize             (const coreFloat   fFactor) {this->SetSize             (this->GetSize   () * fFactor);                  return this;}
    inline IBullet* ChangeTexSize          (const coreFloat   fFactor) {this->SetTexSize          (this->GetTexSize() * fFactor);                  return this;}
    inline IBullet* ChangeCollisionModifier(const coreVector3 vValue)  {this->SetCollisionModifier(vValue);                                        return this;}   // # unhandled/absolute change

    // set object properties
    inline void SetDamage (const coreInt32   iDamage)  {m_iDamage  = iDamage;}
    inline void SetSpeed  (const coreFloat   fSpeed)   {m_fSpeed   = fSpeed * BULLET_SPEED_FACTOR;}
    inline void SetFade   (const coreFloat   fFade)    {m_fFade    = fFade;}
    inline void SetFlyTime(const coreFloat   fFlyTime) {m_fFlyTime = fFlyTime;}
    inline void SetFlyDir (const coreVector2 vFlyDir)  {m_vFlyDir  = vFlyDir;}
    
    inline void SetAnimation(const coreFloat fAnimation) {m_fAnimation = fAnimation;}
    inline void SetAnimSpeed(const coreFloat fAnimSpeed) {m_fAnimSpeed = fAnimSpeed;}

    // get object properties
    inline const coreInt32&   GetDamage ()const {return m_iDamage;}
    inline       coreFloat    GetSpeed  ()const {return m_fSpeed * (1.0f / BULLET_SPEED_FACTOR);}
    inline       IShip*       GetOwner  ()const {return m_pOwner;}
    inline const coreUint8&   GetElement()const {return m_iElement;}
    inline const coreFloat&   GetFlyTime()const {return m_fFlyTime;}
    inline const coreVector2& GetFlyDir ()const {return m_vFlyDir;}
    inline       coreVector2  GetFlyMove()const {return m_vFlyDir * (m_fSpeed * TIME);}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() = delete;
    static constexpr coreUintW       ConfigOutlineStyle        () = delete;
    static constexpr coreBool        ConfigShadow              () = delete;
    static constexpr coreBool        ConfigGlow                () = delete;
    static constexpr coreUintW       ConfigReserve             () = delete;

    // 
    static void GlobalInit() {}
    static void GlobalExit() {}


protected:
    // change default color
    inline void _MakeWhite  (const coreFloat fFactor) {m_iElement = ELEMENT_WHITE;   this->__SetColorRand(COLOR_ENERGY_WHITE   * fFactor);}
    inline void _MakeYellow (const coreFloat fFactor) {m_iElement = ELEMENT_YELLOW;  this->__SetColorRand(COLOR_ENERGY_YELLOW  * fFactor);}
    inline void _MakeOrange (const coreFloat fFactor) {m_iElement = ELEMENT_ORANGE;  this->__SetColorRand(COLOR_ENERGY_ORANGE  * fFactor);}
    inline void _MakeRed    (const coreFloat fFactor) {m_iElement = ELEMENT_RED;     this->__SetColorRand(COLOR_ENERGY_RED     * fFactor);}
    inline void _MakeMagenta(const coreFloat fFactor) {m_iElement = ELEMENT_MAGENTA; this->__SetColorRand(COLOR_ENERGY_MAGENTA * fFactor);}
    inline void _MakePurple (const coreFloat fFactor) {m_iElement = ELEMENT_PURPLE;  this->__SetColorRand(COLOR_ENERGY_PURPLE  * fFactor);}
    inline void _MakeBlue   (const coreFloat fFactor) {m_iElement = ELEMENT_BLUE;    this->__SetColorRand(COLOR_ENERGY_BLUE    * fFactor);}
    inline void _MakeCyan   (const coreFloat fFactor) {m_iElement = ELEMENT_CYAN;    this->__SetColorRand(COLOR_ENERGY_CYAN    * fFactor);}
    inline void _MakeGreen  (const coreFloat fFactor) {m_iElement = ELEMENT_GREEN;   this->__SetColorRand(COLOR_ENERGY_GREEN   * fFactor);}

    // 
    void _EnableDepth(const coreProgramPtr& pProgram)const;
    void _EnableDepth()const;


private:
    // own routines for derived classes (render functions executed by manager)
    virtual void __ImpactOwn      (const coreVector2 vImpact, const coreVector2 vForce) {}
    virtual void __ReflectOwn     ()                                                    {}
    virtual void __RenderOwnBefore()                                                    {}
    virtual void __RenderOwnAfter ()                                                    {}
    virtual void __MoveOwn        ()                                                    {}

    // 
    inline void __SetColorRand(const coreVector3 vColor) {this->SetColor3(vColor * Core::Rand->Float(0.8f, 1.0f));}
};


// ****************************************************************
// bullet manager class
class CBulletManager final
{
private:
    // bullet set structure
    struct INTERFACE SBulletSetGen
    {
        coreBatchList oBulletActive;   // list with active bullets
        coreUintW     iCurBullet;      // current bullet (next one to check in pool)
        coreUintW     iOutlineStyle;   // 

        SBulletSetGen()noexcept;
        virtual ~SBulletSetGen() = default;
    };
    template <typename T> struct SBulletSet final : public SBulletSetGen
    {
        coreList<T> aBulletPool;   // semi-dynamic container with all bullets

        explicit SBulletSet(COutline* pOutline)noexcept;
        ~SBulletSet()final;
    };


private:
    SBulletSetGen* m_apBulletSet[BULLET_SET_COUNT];   // bullet sets (each for a different inherited bullet class)

    COutline  m_Outline;                              // 
    coreInt32 m_iType;                                // 

    coreUint8 m_aiOrder[BULLET_SET_COUNT];            // 


public:
    explicit CBulletManager(const coreInt32 iType)noexcept;
    ~CBulletManager();

    DISABLE_COPY(CBulletManager)

    // render and move the bullet manager
    void Render();
    void RenderAfter();
    void Move();

    // add and remove bullets
    template <typename T> RETURN_RESTRICT T* AddBullet        (const coreInt32 iDamage, const coreFloat fSpeed, IShip* pOwner, const coreVector2 vPosition, const coreVector2 vDirection);
    void                                     ClearBullets     (const coreBool bAnimated);
    template <typename T> void               ClearBulletsTyped(const coreBool bAnimated);

    // 
    inline IBullet*          FindBullet     (const coreVector2 vPosition)const;
    template <typename T> T* FindBulletTyped(const coreVector2 vPosition)const;
    template <typename F>             FORCE_INLINE void ForEachBullet     (F&& nFunction)const;   // [](IBullet* OUTPUT pBullet) -> void
    template <typename T, typename F> FORCE_INLINE void ForEachBulletTyped(F&& nFunction)const;   // [](T*       OUTPUT pBullet) -> void

    // 
    template <typename T> void PrefetchBullet();
    template <typename T> void ReserveBullet(const coreUintW iNumBullets);

    // 
    void OverrideOrder(const coreUint8* piNewOrder, const coreUintW iSize);
    void ResetOrder();

    // 
    inline coreUintW                       GetNumBullets        ()const {coreUintW iNum = 0u; this->ForEachBullet        ([&](void*) {++iNum;}); return iNum;}
    template <typename T> inline coreUintW GetNumBulletsTyped   ()const {coreUintW iNum = 0u; this->ForEachBulletTyped<T>([&](void*) {++iNum;}); return iNum;}
    inline coreUintW                       GetNumBulletsEst     ()const {return Core::Manager::Object->GetObjectList(m_iType).size();}   // can spike on bullet-reallocation
    template <typename T> inline coreUintW GetNumBulletsTypedEst()const {return m_apBulletSet[T::ID] ? m_apBulletSet[T::ID]->oBulletActive.GetSize() : 0u;}
};


// ****************************************************************
// ray bullet class
// TODO 1: split up ray-bullet for normal and gravity
class CRayBullet final : public IBullet
{
private:
    coreFloat m_fScale;   // 


public:
    CRayBullet()noexcept;

    ENABLE_COPY(CRayBullet)
    ASSIGN_ID(1, "Ray")

    // reset base properties
    inline void ResetProperties() {this->MakeYellow(); this->SetSize(coreVector3(0.0f,0.0f,0.0f)); this->SetTexSize(coreVector2(0.4f,0.2f) * 0.7f); m_fAnimation = 0.09f; m_fFade = 0.0f; m_fScale = 1.0f;}

    // 
    inline CRayBullet* ChangeScale(const coreFloat fScale) {m_fScale = fScale; return this;}

    // change default color
    inline CRayBullet* MakeWhite  () {this->_MakeWhite  (0.8f); return this;}
    inline CRayBullet* MakeYellow () {this->_MakeYellow (1.0f); return this;}
    inline CRayBullet* MakeOrange () {this->_MakeOrange (1.0f); return this;}
    inline CRayBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CRayBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CRayBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CRayBullet* MakeBlue   () {this->_MakeBlue   (1.0f); return this;}
    inline CRayBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CRayBullet* MakeGreen  () {this->_MakeGreen  (1.0f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 32u;}
    static constexpr coreFloat       ConfigSpeed               () {return 8.0f;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// pulse bullet class
class CPulseBullet final : public IBullet
{
private:
    coreFloat m_fScale;   // 


public:
    CPulseBullet()noexcept;

    ENABLE_COPY(CPulseBullet)
    ASSIGN_ID(2, "Pulse")

    // reset base properties
    inline void ResetProperties() {this->MakePurple(); this->SetSize(coreVector3(0.0f,0.0f,0.0f)); this->SetTexSize(coreVector2(0.1f,0.1f)); m_fAnimation = 0.0f; m_fFade = 0.0f; m_fScale = 1.0f;}

    // 
    inline CPulseBullet* ChangeScale(const coreFloat fScale) {m_fScale = fScale; return this;}

    // change default color
    inline CPulseBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CPulseBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CPulseBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CPulseBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CPulseBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CPulseBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CPulseBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CPulseBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CPulseBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 32u;}
    static constexpr coreFloat       ConfigSpeed               () {return 6.0f;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// surge bullet class
class CSurgeBullet final : public IBullet
{
private:
    coreFloat m_fScale;   // 


public:
    CSurgeBullet()noexcept;

    ENABLE_COPY(CSurgeBullet)
    ASSIGN_ID(3, "Surge")

    // reset base properties
    inline void ResetProperties() {this->MakeGreen(); this->SetSize(coreVector3(0.0f,0.0f,0.0f)); this->SetTexSize(coreVector2(1.1f,0.25f) * 0.2f); this->SetCollisionModifier(coreVector3(0.8f,1.0f,2.0f)); m_fAnimation = 0.2f; m_fFade = 0.0f; m_fScale = 1.0f;}

    // 
    inline CSurgeBullet* ChangeScale(const coreFloat fScale) {m_fScale = fScale; return this;}

    // change default color
    inline CSurgeBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CSurgeBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CSurgeBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CSurgeBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CSurgeBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CSurgeBullet* MakePurple () {UNREACHABLE               return this;}
    inline CSurgeBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CSurgeBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CSurgeBullet* MakeGreen  () {this->_MakeGreen  (1.1f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 32u;}
    static constexpr coreFloat       ConfigSpeed               () {return 6.0f;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// tesla bullet class
class CTeslaBullet final : public IBullet
{
private:
    coreFloat m_fScale;          // 

    coreFlow m_fLightningTime;   // 
    coreBool m_bLightningSide;   // 


public:
    CTeslaBullet()noexcept;

    ENABLE_COPY(CTeslaBullet)
    ASSIGN_ID(4, "Tesla")

    // reset base properties
    inline void ResetProperties() {this->MakeBlue(); this->SetSize(coreVector3(0.0f,0.0f,0.0f)); this->SetTexSize(coreVector2(0.14f,0.14f)); m_fAnimation = 0.09f; m_fFade = 0.0f; m_fScale = 1.0f; m_fLightningTime = 1.0f;}

    // 
    inline CTeslaBullet* ChangeScale(const coreFloat fScale) {m_fScale = fScale; return this;}

    // change default color
    inline CTeslaBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CTeslaBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CTeslaBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CTeslaBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CTeslaBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CTeslaBullet* MakePurple () {UNREACHABLE               return this;}
    inline CTeslaBullet* MakeBlue   () {this->_MakeBlue   (0.9f); return this;}
    inline CTeslaBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CTeslaBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_spheric_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 32u;}
    static constexpr coreFloat       ConfigSpeed               () {return 4.0f;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// final bullet class
class CFinalBullet final : public IBullet
{
private:
    coreFloat   m_fScale;      // 
    coreVector3 m_vFlyDir3D;   // 


public:
    CFinalBullet()noexcept;

    ENABLE_COPY(CFinalBullet)
    ASSIGN_ID(19, "Final")

    // reset base properties
    inline void ResetProperties() {this->SetSize(coreVector3(0.0f,0.0f,0.0f)); this->SetTexSize(coreVector2(0.5f,0.5f) * 0.3f); m_fAnimation = 0.09f; m_fFade = 0.0f; m_fScale = 1.0f;}

    // 
    inline CFinalBullet* SetTiltProperties(const coreVector3 vPosition, const coreVector3 vDirection) {this->SetPosition(vPosition); m_vFlyDir3D = vDirection; return this;}

    // 
    inline CFinalBullet* ChangeScale(const coreFloat fScale) {m_fScale = fScale; return this;}

    // change default color
    inline CFinalBullet* MakeWhite() {this->_MakeWhite(0.8f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return false;}
    static constexpr coreUintW       ConfigReserve             () {return 32u;}
    static constexpr coreFloat       ConfigSpeed               () {return 16.0f;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// orb bullet class
class COrbBullet final : public IBullet
{
public:
    COrbBullet()noexcept;

    ENABLE_COPY(COrbBullet)
    ASSIGN_ID(5, "Orb")

    // reset base properties
    inline void ResetProperties() {this->MakeBlue(); this->SetSize(coreVector3(1.6f,1.6f,1.6f) * 1.1f); this->SetTexSize(coreVector2(0.12f,0.12f)); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline COrbBullet* MakeWhite  () {this->_MakeWhite  (0.6f); return this;}
    inline COrbBullet* MakeYellow () {UNREACHABLE               return this;}
    inline COrbBullet* MakeOrange () {this->_MakeOrange (0.9f); return this;}
    inline COrbBullet* MakeRed    () {this->_MakeRed    (0.9f); return this;}
    inline COrbBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline COrbBullet* MakePurple () {this->_MakePurple (0.9f); return this;}
    inline COrbBullet* MakeBlue   () {this->_MakeBlue   (1.0f); return this;}
    inline COrbBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline COrbBullet* MakeGreen  () {this->_MakeGreen  (0.8f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// cone bullet class
class CConeBullet final : public IBullet
{
public:
    CConeBullet()noexcept;

    ENABLE_COPY(CConeBullet)
    ASSIGN_ID(6, "Cone")

    // reset base properties
    inline void ResetProperties() {this->MakeOrange(); this->SetSize(coreVector3(1.35f,1.55f,1.35f) * 1.05f); this->SetTexSize(coreVector2(0.5f,0.2f) * 1.3f); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.3f; m_fFade = 0.0f;}

    // change default color
    inline CConeBullet* MakeWhite  () {this->_MakeWhite  (0.6f); return this;}
    inline CConeBullet* MakeYellow () {this->_MakeYellow (0.8f); return this;}
    inline CConeBullet* MakeOrange () {this->_MakeOrange (1.0f); return this;}
    inline CConeBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CConeBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CConeBullet* MakePurple () {UNREACHABLE               return this;}
    inline CConeBullet* MakeBlue   () {this->_MakeBlue   (1.0f); return this;}
    inline CConeBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CConeBullet* MakeGreen  () {this->_MakeGreen  (1.0f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// wave bullet class
class CWaveBullet final : public IBullet
{
public:
    CWaveBullet()noexcept;

    ENABLE_COPY(CWaveBullet)
    ASSIGN_ID(7, "Wave")

    // reset base properties
    inline void ResetProperties() {this->MakeGreen(); this->SetSize(coreVector3(1.5f,1.5f,1.5f) * 1.3f); this->SetTexSize(coreVector2(1.1f,0.25f) * 0.2f); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.2f; m_fFade = 0.0f;}

    // change default color
    inline CWaveBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CWaveBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CWaveBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CWaveBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CWaveBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CWaveBullet* MakePurple () {UNREACHABLE               return this;}
    inline CWaveBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CWaveBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CWaveBullet* MakeGreen  () {this->_MakeGreen  (1.0f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// spear bullet class
class CSpearBullet final : public IBullet
{
public:
    CSpearBullet()noexcept;

    ENABLE_COPY(CSpearBullet)
    ASSIGN_ID(8, "Spear")

    // reset base properties
    inline void ResetProperties() {this->MakeYellow(); this->SetSize(coreVector3(1.45f,1.55f,1.45f) * 2.1f); this->SetTexSize(coreVector2(0.5f,0.2f) * 0.8f); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.15f; m_fFade = 0.0f;}

    // change default color
    inline CSpearBullet* MakeWhite  () {this->_MakeWhite  (0.8f); return this;}
    inline CSpearBullet* MakeYellow () {this->_MakeYellow (0.9f); return this;}
    inline CSpearBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CSpearBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CSpearBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CSpearBullet* MakePurple () {UNREACHABLE               return this;}
    inline CSpearBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CSpearBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CSpearBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// triangle bullet class
class CTriangleBullet final : public IBullet
{
public:
    CTriangleBullet()noexcept;

    ENABLE_COPY(CTriangleBullet)
    ASSIGN_ID(9, "Triangle")

    // reset base properties
    inline void ResetProperties() {this->MakeRed(); this->SetSize(coreVector3(1.5f,1.5f,1.5f)); this->SetTexSize(coreVector2(0.5f,0.2f)); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CTriangleBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CTriangleBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CTriangleBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CTriangleBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CTriangleBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CTriangleBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CTriangleBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CTriangleBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CTriangleBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// flip bullet class
class CFlipBullet final : public IBullet
{
public:
    CFlipBullet()noexcept;

    ENABLE_COPY(CFlipBullet)
    ASSIGN_ID(10, "Flip")

    // reset base properties
    inline void ResetProperties() {this->MakePurple(); this->SetSize(coreVector3(2.6f,2.0f,2.6f)); this->SetTexSize(coreVector2(0.4f,0.2f)); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CFlipBullet* MakeWhite  () {this->_MakeWhite  (0.6f); return this;}
    inline CFlipBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CFlipBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CFlipBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CFlipBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CFlipBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CFlipBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CFlipBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CFlipBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// quad bullet class
class CQuadBullet final : public IBullet
{
public:
    CQuadBullet()noexcept;

    ENABLE_COPY(CQuadBullet)
    ASSIGN_ID(11, "Quad")

    // reset base properties
    inline void ResetProperties() {this->MakeCyan(); this->SetSize(coreVector3(1.5f,1.5f,1.5f)); this->SetTexSize(coreVector2(0.5f,0.2f)); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CQuadBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CQuadBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CQuadBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CQuadBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CQuadBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CQuadBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CQuadBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CQuadBullet* MakeCyan   () {this->_MakeCyan   (0.9f); return this;}
    inline CQuadBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// view bullet class
class CViewBullet final : public IBullet
{
public:
    CViewBullet()noexcept;

    ENABLE_COPY(CViewBullet)
    ASSIGN_ID(12, "View")

    // reset base properties
    inline void ResetProperties() {this->MakeMagenta(); this->SetSize(coreVector3(1.0f,3.0f,1.0f)); this->SetTexSize(coreVector2(0.2f,0.2f)); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * BULLET_COLLISION_FACTOR); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CViewBullet* MakeWhite  () {this->_MakeWhite  (0.7f); return this;}
    inline CViewBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CViewBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CViewBullet* MakeRed    () {UNREACHABLE               return this;}
    inline CViewBullet* MakeMagenta() {this->_MakeMagenta(1.0f); return this;}
    inline CViewBullet* MakePurple () {UNREACHABLE               return this;}
    inline CViewBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CViewBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CViewBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_direct_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_DIRECT;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// card bullet class
class CCardBullet final : public IBullet
{
public:
    CCardBullet()noexcept;

    ENABLE_COPY(CCardBullet)
    ASSIGN_ID(13, "Card")

    // reset base properties
    inline void ResetProperties() {this->MakeWhite(); this->SetSize(coreVector3(1.5f,1.5f,1.5f)); this->SetTexSize(coreVector2(0.5f,0.2f)); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CCardBullet* MakeWhite  () {this->_MakeWhite  (0.5f); return this;}
    inline CCardBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CCardBullet* MakeOrange () {UNREACHABLE               return this;}
    inline CCardBullet* MakeRed    () {this->_MakeRed    (1.0f); return this;}
    inline CCardBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CCardBullet* MakePurple () {this->_MakePurple (1.0f); return this;}
    inline CCardBullet* MakeBlue   () {UNREACHABLE               return this;}
    inline CCardBullet* MakeCyan   () {this->_MakeCyan   (0.9f); return this;}
    inline CCardBullet* MakeGreen  () {this->_MakeGreen  (0.8f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_invert_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 8u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// debris bullet class
class CDebrisBullet final : public IBullet
{
private:
    static coreObject3D s_Wave;   // 


public:
    CDebrisBullet()noexcept;

    ENABLE_COPY(CDebrisBullet)
    ASSIGN_ID(14, "Debris")

    // reset base properties
    inline void ResetProperties() {this->SetSize(coreVector3(2.4f,2.4f,2.4f)); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "object_meteor_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_FULL;}
    static constexpr coreBool        ConfigShadow              () {return true;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 8u;}

    // 
    static void GlobalInit();
    static void GlobalExit();


private:
    // execute own routines
    void __ImpactOwn      (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __RenderOwnBefore()final;
    void __MoveOwn        ()final;
};


// ****************************************************************
// mine bullet class
class CMineBullet final : public IBullet
{
private:
    static coreObject3D s_Wave;   // 


public:
    CMineBullet()noexcept;

    ENABLE_COPY(CMineBullet)
    ASSIGN_ID(15, "Mine")

    // reset base properties
    inline void ResetProperties() {this->SetSize(coreVector3(2.4f,2.4f,2.4f)); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "object_ship_glow_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_FULL;}
    static constexpr coreBool        ConfigShadow              () {return true;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 16u;}

    // 
    static void GlobalInit();
    static void GlobalExit();


private:
    // execute own routines
    void __ImpactOwn      (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __RenderOwnBefore()final;
    void __MoveOwn        ()final;
};


// ****************************************************************
// rocket bullet class
class CRocketBullet final : public IBullet
{
private:
    const IShip* m_pTarget;   // 


public:
    CRocketBullet()noexcept;

    ENABLE_COPY(CRocketBullet)
    ASSIGN_ID(16, "Rocket")

    // reset base properties
    inline void ResetProperties() {this->SetSize(coreVector3(1.8f,1.8f,1.8f)); m_fAnimation = 0.0f; m_fFade = 0.0f; m_pTarget = NULL;}

    // 
    inline CRocketBullet* SetTarget(const IShip* pTarget) {m_pTarget = pTarget; return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "object_ship_glow_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_FULL;}
    static constexpr coreBool        ConfigShadow              () {return true;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 16u;}


private:
    // execute own routines
    void __ImpactOwn (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __ReflectOwn()final;
    void __MoveOwn   ()final;
};


// ****************************************************************
// grow bullet class
class CGrowBullet final : public IBullet
{
public:
    CGrowBullet()noexcept;

    ENABLE_COPY(CGrowBullet)
    ASSIGN_ID(17, "Grow")

    // reset base properties
    inline void ResetProperties() {this->MakeBlue(); this->SetSize(coreVector3(1.6f,1.6f,1.6f) * 1.1f); this->SetTexSize(coreVector2(0.12f,0.12f) * 3.0f); this->SetCollisionModifier(coreVector3(1.0f,1.0f,1.0f) * 0.95f); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // change default color
    inline CGrowBullet* MakeWhite  () {UNREACHABLE               return this;}
    inline CGrowBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CGrowBullet* MakeOrange () {this->_MakeOrange (0.9f); return this;}
    inline CGrowBullet* MakeRed    () {this->_MakeRed    (0.9f); return this;}
    inline CGrowBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CGrowBullet* MakePurple () {UNREACHABLE               return this;}
    inline CGrowBullet* MakeBlue   () {this->_MakeBlue   (1.0f); return this;}
    inline CGrowBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CGrowBullet* MakeGreen  () {UNREACHABLE               return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_spheric_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_BULLET_FULL;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return true;}
    static constexpr coreUintW       ConfigReserve             () {return 64u;}


private:
    // execute own routines
    void __ImpactOwn(const coreVector2 vImpact, const coreVector2 vForce)final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// tilt bullet class
class CTiltBullet final : public IBullet
{
private:
    coreVector3 m_vFlyDir3D;   // 


public:
    CTiltBullet()noexcept;

    ENABLE_COPY(CTiltBullet)
    ASSIGN_ID(18, "Tilt")

    // reset base properties
    inline void ResetProperties() {this->MakeWhite(); this->SetSize(coreVector3(1.6f,1.6f,1.6f) * 1.1f); this->SetTexSize(coreVector2(0.12f,0.12f)); m_fAnimation = 0.0f; m_fFade = 0.0f;}

    // 
    inline CTiltBullet* SetTiltProperties(const coreVector3 vPosition, const coreVector3 vDirection) {this->SetPosition(vPosition); m_vFlyDir3D = vDirection; return this;}

    // 
    inline void SetFlyDir3D(const coreVector3 vFlyDir3D) {m_vFlyDir3D = vFlyDir3D;}

    // 
    inline const coreVector3& GetFlyDir3D()const {return m_vFlyDir3D;}

    // change default color
    inline CTiltBullet* MakeWhite  () {this->_MakeWhite  (0.1f); return this;}
    inline CTiltBullet* MakeYellow () {UNREACHABLE               return this;}
    inline CTiltBullet* MakeOrange () {this->_MakeOrange (0.9f); return this;}
    inline CTiltBullet* MakeRed    () {this->_MakeRed    (0.9f); return this;}
    inline CTiltBullet* MakeMagenta() {UNREACHABLE               return this;}
    inline CTiltBullet* MakePurple () {this->_MakePurple (0.9f); return this;}
    inline CTiltBullet* MakeBlue   () {this->_MakeBlue   (1.0f); return this;}
    inline CTiltBullet* MakeCyan   () {UNREACHABLE               return this;}
    inline CTiltBullet* MakeGreen  () {this->_MakeGreen  (0.8f); return this;}

    // bullet configuration values
    static constexpr const coreChar* ConfigProgramInstancedName() {return "effect_energy_bullet_inst_program";}
    static constexpr coreUintW       ConfigOutlineStyle        () {return OUTLINE_STYLE_LIGHT_BULLET_THICK;}
    static constexpr coreBool        ConfigShadow              () {return false;}
    static constexpr coreBool        ConfigGlow                () {return false;}
    static constexpr coreUintW       ConfigReserve             () {return 256u;}


private:
    // execute own routines
    void __ImpactOwn     (const coreVector2 vImpact, const coreVector2 vForce)final;
    void __RenderOwnAfter()final;
    void __MoveOwn       ()final;
};


// ****************************************************************
// constructor
template <typename T> CBulletManager::SBulletSet<T>::SBulletSet(COutline* pOutline)noexcept
{
    // set shader-program
    oBulletActive.DefineProgram(T::ConfigProgramInstancedName());

    // 
    oBulletActive.CreateCustom(sizeof(coreFloat), [](coreVertexBuffer* OUTPUT pBuffer)
    {
        pBuffer->DefineAttribute(BULLET_SHADER_ATTRIBUTE_DEPTH_NUM, CORE_VERTEX_SPEC_FLOAT_1X32, 0u, 0u);
    },
    [](coreByte* OUTPUT pData, const coreObject3D* pBullet)
    {
        (*r_cast<coreFloat*>(pData)) = d_cast<const IBullet*>(pBullet)->m_fDepth;
    },
    [](const coreProgramPtr& pProgram, const coreObject3D* pBullet)
    {
        d_cast<const IBullet*>(pBullet)->_EnableDepth(pProgram);
    });

    // 
    T::GlobalInit();

    // add bullet set to global shadow and glow
    if(T::ConfigShadow()) CShadow::GetGlobalContainer()->BindList(&oBulletActive);
    if(T::ConfigGlow  ()) g_pGlow->BindList(&oBulletActive);

    // add bullet set to outline (will be cleared entirely)
    pOutline->GetStyle(T::ConfigOutlineStyle())->BindList(&oBulletActive);
    iOutlineStyle = T::ConfigOutlineStyle();

    // init list and pool size
    oBulletActive.Reallocate(T::ConfigReserve());
    aBulletPool  .resize    (T::ConfigReserve());
}


// ****************************************************************
// destructor
template <typename T> CBulletManager::SBulletSet<T>::SBulletSet::~SBulletSet()
{
    // 
    T::GlobalExit();

    // remove bullet set from global shadow and glow
    if(T::ConfigShadow()) CShadow::GetGlobalContainer()->UnbindList(&oBulletActive);
    if(T::ConfigGlow  ()) g_pGlow->UnbindList(&oBulletActive);

    // clear memory
    aBulletPool.clear();
}


// ****************************************************************
// add bullet to the game
template <typename T> RETURN_RESTRICT T* CBulletManager::AddBullet(const coreInt32 iDamage, const coreFloat fSpeed, IShip* pOwner, const coreVector2 vPosition, const coreVector2 vDirection)
{
    // get requested bullet set
    this->PrefetchBullet<T>();
    SBulletSet<T>* pSet = d_cast<SBulletSet<T>*>(m_apBulletSet[T::ID]);

    // save current pool size
    const coreUintW iSize = pSet->aBulletPool.size();
    ASSERT(iSize)

    // 
    if(pSet->oBulletActive.GetSize() < iSize)
    {
        // loop through all bullets
        for(coreUintW i = iSize; i--; )
        {
            if(++pSet->iCurBullet >= iSize) pSet->iCurBullet = 0u;

            // check current bullet status
            T* pBullet = &pSet->aBulletPool[pSet->iCurBullet];
            if(pBullet->HasStatus(BULLET_STATUS_READY))
            {
                // prepare bullet and add to active list
                pBullet->Activate(iDamage, fSpeed, pOwner, vPosition, vDirection, m_iType);
                pBullet->ResetProperties();
                pSet->oBulletActive.BindObject(pBullet);
                
                if(T::ID == CTiltBullet::ID)
                {
                    coreSet<coreObject3D*>* pList = pSet->oBulletActive.List();
                    pList->pop_back();
                    pList->insert_unsafe(pList->begin(), pBullet);   // push_front
                }

                return pBullet;
            }
        }
    }

    const coreUintW iBefore = P_TO_UI(pSet->aBulletPool.data());

    // 
    FOR_EACH(it, *pSet->oBulletActive.List())
    {
        (*it)->ChangeType(0);
    }

    // increase list and pool size by 100%
    pSet->oBulletActive.Reallocate(iSize * 2u);
    pSet->aBulletPool  .resize    (iSize * 2u);

    const coreUintW iAfter = P_TO_UI(pSet->aBulletPool.data());

    // fix addresses for all active bullets
    FOR_EACH(it, *pSet->oBulletActive.List())
    {
        (*it) = s_cast<coreObject3D*>(I_TO_P(P_TO_UI(*it) - iBefore + iAfter));

        if((*it)->HasStatus(BULLET_STATUS_ACTIVE)) (*it)->ChangeType(m_iType);
    }

    // execute again with first new bullet
    pSet->iCurBullet = iSize - 1u;
    return this->AddBullet<T>(iDamage, fSpeed, pOwner, vPosition, vDirection);
}


// ****************************************************************
// 
template <typename T> void CBulletManager::ClearBulletsTyped(const coreBool bAnimated)
{
    STATIC_ASSERT(T::ID < BULLET_SET_COUNT)

    if(m_apBulletSet[T::ID])
    {
        // 
        const coreBatchList& oBulletActive = m_apBulletSet[T::ID]->oBulletActive;

        // deactivate all active bullets
        FOR_EACH(it, *oBulletActive.List())
        {
            IBullet* pBullet = d_cast<IBullet*>(*it);

            const coreVector2 vImpact = pBullet->GetPosition().xy();
            const coreVector2 vForce  = vImpact.IsNull() ? coreVector2(0.0f,1.0f) : vImpact.Normalized();

            pBullet->Deactivate(bAnimated, vImpact, vForce);
        }
    }
}


// ****************************************************************
// 
inline IBullet* CBulletManager::FindBullet(const coreVector2 vPosition)const
{
    // 
    IBullet*  pBullet = NULL;
    coreFloat fLenSq  = FLT_MAX;

    // 
    this->ForEachBullet([&](IBullet* OUTPUT pCurBullet)
    {
        // 
        const coreFloat fCurLenSq = (pCurBullet->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq < fLenSq)
        {
            // 
            pBullet = pCurBullet;
            fLenSq  = fCurLenSq;
        }
    });

    return pBullet;
}


// ****************************************************************
// 
template <typename T> T* CBulletManager::FindBulletTyped(const coreVector2 vPosition)const
{
    // 
    T*        pBullet = NULL;
    coreFloat fLenSq  = FLT_MAX;

    // 
    this->ForEachBulletTyped<T>([&](T* OUTPUT pCurBullet)
    {
        // 
        const coreFloat fCurLenSq = (pCurBullet->GetPosition().xy() - vPosition).LengthSq();
        if(fCurLenSq < fLenSq)
        {
            // 
            pBullet = pCurBullet;
            fLenSq  = fCurLenSq;
        }
    });

    return pBullet;
}


// ****************************************************************
// 
template <typename F> FORCE_INLINE void CBulletManager::ForEachBullet(F&& nFunction)const
{
    // 
    const coreList<coreObject3D*>& apBulletList = Core::Manager::Object->GetObjectList(m_iType);   // TODO 1: is shared between normal and top player
    FOR_EACH(it, apBulletList)
    {
        IBullet* pBullet = d_cast<IBullet*>(*it);
        if(!pBullet) continue;

        // 
        nFunction(pBullet);
    }
}


// ****************************************************************
// 
template <typename T, typename F> FORCE_INLINE void CBulletManager::ForEachBulletTyped(F&& nFunction)const
{
    STATIC_ASSERT(T::ID < BULLET_SET_COUNT)

    if(m_apBulletSet[T::ID])
    {
        // 
        const coreBatchList& oBulletActive = m_apBulletSet[T::ID]->oBulletActive;
        FOR_EACH(it, *oBulletActive.List())
        {
            T* pBullet = d_cast<T*>(*it);
            if(!pBullet->HasStatus(BULLET_STATUS_ACTIVE)) continue;

            // 
            nFunction(pBullet);
        }
    }
}


// ****************************************************************
// 
template <typename T> void CBulletManager::PrefetchBullet()
{
    STATIC_ASSERT(T::ID < BULLET_SET_COUNT)

    if(!m_apBulletSet[T::ID])
    {
        // create new bullet set
        m_apBulletSet[T::ID] = new SBulletSet<T>(&m_Outline);

        Core::Log->Info("Bullet Set (%s) created", T::Name);
    }
}


// ****************************************************************
// 
template <typename T> void CBulletManager::ReserveBullet(const coreUintW iNumBullets)
{
    /*
    // get requested bullet set
    this->PrefetchBullet<T>();
    SBulletSet<T>* pSet = d_cast<SBulletSet<T>*>(m_apBulletSet[T::ID]);

    if(pSet->apEnemyPool.size() < iNumBullets) not correct for bullets
    {
        const coreUintW iNumPot = coreMath::CeilPot(iNumBullets);

        const coreUintW iBefore = P_TO_UI(pSet->aBulletPool.data());

        // increase list and pool size by 100%
        pSet->oBulletActive.Reallocate(iNumPot);
        pSet->aBulletPool  .resize    (iNumPot);

        const coreUintW iAfter = P_TO_UI(pSet->aBulletPool.data());

        // fix addresses for all active bullets
        FOR_EACH(it, *pSet->oBulletActive.List())
        {
            (*it) = s_cast<coreObject3D*>(I_TO_P(P_TO_UI(*it) - iBefore + iAfter));
        }
    }
     */
}


#endif // _P1_GUARD_BULLET_H_