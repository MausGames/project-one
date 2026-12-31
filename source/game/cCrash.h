///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_CRASH_H_
#define _P1_GUARD_CRASH_H_

// TODO 3: improve fall timing and speed
// TODO 5: add wreckage at impact


// ****************************************************************
// crash definitions
#define CRASH_OBJECTS (16u)   // 


// ****************************************************************
// crash manager class
class CCrashManager final
{
private:
    // 
    struct SStatus final
    {
        coreVector3 vDir;    // 
        coreVector3 vOri;    // 
        coreVector3 vAim;    // 
        coreFlow    fTime;   // 
        void*       pData;   // 
    };


private:
    CLodObject m_aObject[CRASH_OBJECTS];      // 
    SStatus    m_aStatus[CRASH_OBJECTS];      // 

    coreFlow  m_fSmokeTimer;                  // 
    coreUint8 m_iActiveObjects;               // 

    std::function<void(void*)> m_nCallback;   // 


public:
    CCrashManager()noexcept;
    ~CCrashManager();

    DISABLE_COPY(CCrashManager)

    // render and move the crash manager
    void Render();
    void Move();

    // 
    void AddCrash    (const CLodObject& oBase, const coreVector2 vTarget, void* pData);
    void ClearCrashes(const coreBool bAnimated);

    // 
    template <typename F> void SetImpactCallback(F&& nCallback) {m_nCallback = std::forward<F>(nCallback);}   // [](void* pData) -> void

    // 
    inline coreBool IsActive()const {return (m_iActiveObjects > 0u);}


private:
    // 
    static void __EnableObject (CLodObject* OUTPUT pObject);
    static void __DisableObject(CLodObject* OUTPUT pObject, const coreBool bAnimated);
};


#endif // _P1_GUARD_CRASH_H_