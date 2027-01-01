///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_GUIOBJECT_H_
#define _P1_GUARD_GUIOBJECT_H_


// ****************************************************************
// generic GUI object class
template <typename T> class CGuiObjectGen : public T
{
public:
    CGuiObjectGen()noexcept;
    virtual ~CGuiObjectGen()override = default;

    DISABLE_COPY(CGuiObjectGen)
};


// ****************************************************************
// 
template <typename T> CGuiObjectGen<T>::CGuiObjectGen()noexcept
{
    // 
    this->SetStyle(CORE_OBJECT2D_STYLE_VIEWDIR | CORE_OBJECT2D_STYLE_ALTCENTER);
}


// ****************************************************************
// 
using UGuiObject    = CGuiObjectGen<coreObject2D>;
using UGuiLabel     = CGuiObjectGen<coreLabel>;
using UGuiButton    = CGuiObjectGen<coreButton>;
using UGuiCheckBox  = CGuiObjectGen<coreCheckBox>;
using UGuiTextBox   = CGuiObjectGen<coreTextBox>;
using UGuiSwitchBox = CGuiObjectGen<coreSwitchBoxU8>;


#endif // _P1_GUARD_GUIOBJECT_H_