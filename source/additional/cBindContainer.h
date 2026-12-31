///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#pragma once
#ifndef _P1_GUARD_BINDCONTAINER_H_
#define _P1_GUARD_BINDCONTAINER_H_


// ****************************************************************
// bind container interface
class INTERFACE IBindContainer
{
private:
    coreSet<coreObject3D*>  m_apObject;   // bound objects
    coreSet<coreBatchList*> m_apList;     // bound lists with objects


protected:
    IBindContainer() = default;
    inline ~IBindContainer();


public:
    ENABLE_COPY(IBindContainer)

    // manage objects
    inline void BindObject  (coreObject3D* pObject) {ASSERT(!m_apObject.count(pObject)) m_apObject.insert(pObject);}
    inline void UnbindObject(coreObject3D* pObject) {ASSERT( m_apObject.count(pObject)) m_apObject.erase (pObject);}
    inline void ClearObjects()                      {m_apObject.clear();}

    // manage lists with objects
    inline void BindList  (coreBatchList* pList) {ASSERT(!m_apList.count(pList)) m_apList.insert(pList);}
    inline void UnbindList(coreBatchList* pList) {ASSERT( m_apList.count(pList)) m_apList.erase (pList);}
    inline void ClearLists()                     {m_apList.clear();}

    // 
    inline coreBool IsEmpty()const {return (m_apObject.empty() && m_apList.empty());}

    // get bound objects and lists
    inline const coreSet<coreObject3D*>&  GetObjectSet()const {return m_apObject;}
    inline const coreSet<coreBatchList*>& GetListSet  ()const {return m_apList;}
};


// ****************************************************************
// stand-alone bind container class
class CBindContainer final : public IBindContainer
{
public:
    CBindContainer() {}   // = default;

    ENABLE_COPY(CBindContainer)
};


// ****************************************************************
// destructor
inline IBindContainer::~IBindContainer()
{
    ASSERT(this->IsEmpty())

    // remove all remaining objects and lists
    this->ClearObjects();
    this->ClearLists();
}


#endif // _P1_GUARD_BINDCONTAINER_H_