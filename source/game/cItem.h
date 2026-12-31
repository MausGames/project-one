///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_ITEM_H_
#define _P1_GUARD_ITEM_H_

// TODO 4: lifetime should be handled in base class


// ****************************************************************
// item definitions
enum EItemStatus : coreUint8
{
    ITEM_STATUS_ACTIVE    = 0x01u,   // 
    ITEM_STATUS_COLLECTED = 0x02u,   // 
    ITEM_STATUS_LOST      = 0x04u,   // 
    ITEM_STATUS_FINISHED  = 0x08u    // 
};


// ****************************************************************
// item interface
class INTERFACE IItem : public coreObject3D
{
protected:
    coreFlow m_fLifeTime;    // 


public:
    IItem()noexcept;
    virtual ~IItem()override = default;

    FRIEND_CLASS(CItemManager)
    DISABLE_COPY(IItem)
    ENABLE_ID

    // 
    void Collect(CPlayer* OUTPUT pPlayer);
    void Lose   ();
    void Destroy(const coreBool bAnimated);

    // 
    inline const coreFloat& GetLifeTime()const {return m_fLifeTime;}


private:
    // own routines for derived classes
    virtual void __CollectOwn(CPlayer* OUTPUT pPlayer)  {}
    virtual void __LoseOwn   ()                         {}
    virtual void __DestroyOwn(const coreBool bAnimated) {}
};


// ****************************************************************
// item manager class
class CItemManager final
{
private:
    coreList<IItem*> m_apItemList;   // 


public:
    CItemManager() = default;
    ~CItemManager();

    DISABLE_COPY(CItemManager)

    // render and move the item manager
    void Render();
    void Move();

    // add and remove items
    template <typename T, typename... A> RETURN_RESTRICT T* AddItem(const coreVector2 vPosition, A&&... vArgs);
    template <typename T, typename... A> RETURN_RESTRICT T* AddItem(const coreVector3 vPosition, A&&... vArgs);
    void ClearItems(const coreBool bAnimated);

    // 
    void LoseItems();

    // 
    inline IItem* GetItem(const coreUintW iIndex)const {ASSERT(iIndex < m_apItemList.size()) return m_apItemList[iIndex];}

    // 
    inline coreUintW GetNumItems      ()const {return m_apItemList.size();}
    inline coreUintW GetNumItemsActive()const {coreUintW iNum = 0u; FOR_EACH(it, m_apItemList) if(!(*it)->HasStatus(ITEM_STATUS_FINISHED)) ++iNum; return iNum;}


private:
    // 
    static coreVector2 __Project3D(const coreVector3 vPosition);
};


// ****************************************************************
// fragment item class
class CFragmentItem final : public IItem
{
private:
    coreObject3D m_aHull[2];           // 
    coreObject3D m_aaElectron[3][2];   // 

    CPlayer*  m_pTarget;               // 

    coreUint8 m_iType;                 // TODO 1: The class 'cFragmentItem' defines member variable with name 'm_iType' also defined in its parent class 'coreObject3D'.   
    coreUint8 m_iMissionIndex;         // 
    coreUint8 m_iBossIndex;            // 

    coreFlow m_fAnimation;             // animation value
    coreFlow m_fChange;                // 


public:
    CFragmentItem(const coreUint8 iType, const coreUint8 iMissionIndex, const coreUint8 iBossIndex)noexcept;

    DISABLE_COPY(CFragmentItem)
    ASSIGN_ID(1, "Fragment")

    // 
    void Render()final;
    void Move  ()final;


private:
    // execute own routines
    void __CollectOwn(CPlayer* OUTPUT pPlayer)final;
    void __LoseOwn   ()final;
    void __DestroyOwn(const coreBool bAnimated)final;
};


// ****************************************************************
// 
template <typename T, typename... A> RETURN_RESTRICT T* CItemManager::AddItem(const coreVector2 vPosition, A&&... vArgs)
{
    // 
    const coreVector2 vClampPos = coreVector2(CLAMP(vPosition.x, -FOREGROUND_AREA.x, FOREGROUND_AREA.x),
                                              CLAMP(vPosition.y, -FOREGROUND_AREA.y, FOREGROUND_AREA.y));

    // 
    T* pNewItem = new T(std::forward<A>(vArgs)...);
    pNewItem->SetPosition(coreVector3(vClampPos, 0.0f));
    pNewItem->ChangeType (TYPE_ITEM);

    // 
    const auto it = std::find_if(m_apItemList.begin(), m_apItemList.end(), [](const IItem* pItem) {return (pItem->GetID() == T::ID);});
    const auto et = std::find_if(it,                   m_apItemList.end(), [](const IItem* pItem) {return (pItem->GetID() != T::ID);});
    m_apItemList.insert(et, pNewItem);

    return pNewItem;
}

template <typename T, typename... A> RETURN_RESTRICT T* CItemManager::AddItem(const coreVector3 vPosition, A&&... vArgs)
{
    // 
    return this->AddItem<T, A...>(CItemManager::__Project3D(vPosition), std::forward<A>(vArgs)...);
}


#endif // _P1_GUARD_ITEM_H_