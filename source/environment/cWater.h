///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_WATER_H_
#define _P1_GUARD_WATER_H_

// TODO 5: reduce reflection-framebuffer without reflection enabled
// TODO 3: water-surface clipping for refraction (what did I mean here?)
// TODO 5: flying should create strong/fast water ripples
// TODO 3: specular contribution should be reduced by shadow (object shadow and environment darkening)
// TODO 3: remove sqrt/coreUnpackNormalMap in rainy shader (pre-processing like in outdoor)
// TODO 3: do not load default water shader and texture if not required (maybe create water-interface, NormalWater, Clean, Fresh)
// TODO 3: rain resolution is not affected by environment-scale-factor (check dynamically, textures might shift)
// TODO 2: rain-water animation becomes slower on skipped frames because calculations are in the update routine


// ****************************************************************
// water definitions
#define WATER_HEIGHT       (-20.0f)         // default water-surface z-position
#define WATER_SIZE         (200.0f)         // absolute size of the water-surface
#define WATER_SKY_SIZE     (3.0f)           // texture size of the sky-plane
#define WATER_SCALE_FACTOR (SCALE_FACTOR)   // frame buffer resolution factor (reflection and depth)

#define RAIN_DROPS         (20u)            // 
#define RAIN_DROP_SPEED    (1.15f)          // 
#define RAIN_DROP_WIDTH    (0.2f)           // 
#define RAIN_SCALE_FACTOR  (SCALE_FACTOR)   // frame buffer resolution factor


// ****************************************************************
// water-surface class
class CWater : public coreObject3D
{
protected:
    coreFlow  m_fAnimation;             // water animation value
    coreFloat m_fFlyOffset;             // current fly offset

    coreFrameBuffer m_Reflection;       // reflection frame buffer (reduced resolution)
    coreFrameBuffer m_Refraction;       // refraction frame buffer
    coreFrameBuffer m_Depth;            // depth frame buffer (reduced resolution)

    coreFullscreen m_Sky;               // sky-plane as reflection background
    coreProgramPtr m_apSkyProgram[2];   // 


public:
    explicit CWater(const coreHashString& sSkyTexture)noexcept;
    virtual ~CWater()override;

    DISABLE_COPY(CWater)

    // render and move the water-surface
    void Render(coreFrameBuffer* pBackground);
    void Move()final;

    // update water reflection and depth
    void UpdateReflection();
    void UpdateDepth(COutdoor* pOutdoor, const coreList<coreBatchList*>& apObjectList);

    // set object properties
    inline void SetFlyOffset(const coreFloat fFlyOffset) {m_fFlyOffset = fFlyOffset;}

    // get object properties
    inline const coreFloat& GetFlyOffset ()const {return m_fFlyOffset;}
    inline coreFrameBuffer* GetReflection()      {return &m_Reflection;}
    inline coreFrameBuffer* GetRefraction()      {return &m_Refraction;}
    inline coreFrameBuffer* GetDepth     ()      {return &m_Depth;}
    
    virtual void Reshape();


private:
    // own routines for derived classes
    virtual void __RenderOwn() {}
    virtual void __MoveOwn  () {}
    virtual void __UpdateOwn() {}

    // hide default functions (virtual)
    inline void Render(const coreProgramPtr& pProgram)final {UNREACHABLE}
    inline void Render()final                               {UNREACHABLE}
};


// ****************************************************************
// underwater-surface class
class CUnderWater final : public CWater
{
public:
    CUnderWater()noexcept;

    DISABLE_COPY(CUnderWater)
};


// ****************************************************************
// ice-surface class
class CIceWater final : public CWater
{
private:
    coreObject3D m_Ice;   // 


public:
    explicit CIceWater(const coreHashString& sSkyTexture)noexcept;

    DISABLE_COPY(CIceWater)


private:
    // 
    void __RenderOwn()final;
    void __MoveOwn  ()final;
};


// ****************************************************************
// rain-surface class
class CRainWater final : public CWater
{
private:
    coreFrameBuffer m_WaveMap;           // 
    coreFullscreen  m_WaveInjection;     // 

    coreObject3D  m_aDrop[RAIN_DROPS];   // 
    coreBatchList m_DropList;            // 
    coreUintW     m_iCurDrop;            // 

    coreFlow m_fFallDelay;               // 


public:
    explicit CRainWater(const coreHashString& sSkyTexture)noexcept;
    ~CRainWater()final;

    DISABLE_COPY(CRainWater)

    void Reshape()final;


private:
    // 
    void __UpdateOwn()final;
};


// ****************************************************************
// lava-surface class
class CLava final : public coreObject3D
{
private:
    coreFlow  m_fAnimation;   // lava animation value
    coreFloat m_fFlyOffset;   // current fly offset


public:
    CLava()noexcept;

    DISABLE_COPY(CLava)

    // render and move the lava-surface
    void Render()final;
    void Move  ()final;

    // set object properties
    inline void SetFlyOffset(const coreFloat fFlyOffset) {m_fFlyOffset = fFlyOffset;}

    // get object properties
    inline const coreFloat& GetFlyOffset()const {return m_fFlyOffset;}
};


#endif // _P1_GUARD_WATER_H_