///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_NEWINDICATOR_H_
#define _P1_GUARD_NEWINDICATOR_H_


// ****************************************************************
// 
class CNewIndicator final : public UGuiObject
{
private:
    UGuiLabel m_Text;      // 

    coreFlow  m_fFade;     // 
    coreBool  m_bLocked;   // 
    coreUint8 m_iIndex;    // 


public:
    CNewIndicator()noexcept;

    DISABLE_COPY(CNewIndicator)

    // 
    void Render()final;
    void Move  ()final;

    // 
    void Resolve();

    // 
    void Acquire();
    void Release();

    // 
    inline void SetIndex(const coreUint8 iIndex) {m_iIndex = iIndex;}
};


#endif // _P1_GUARD_NEWINDICATOR_H_