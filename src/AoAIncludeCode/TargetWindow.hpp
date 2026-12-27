// What a target window shows of its ship: the ship's systems that pass the
// window's filters (0x4c8780-0x4c9937). The log texts call a window a channel.
// The class names are placeholders.
#ifndef TARGETWINDOW_HPP
#define TARGETWINDOW_HPP

#include "LinkList.hpp"
#include "LifeLinker.hpp"
#include "AoA_ShipSystem.hpp"

// One system type a filter lets through.
struct SSystemTypeMask
{
    SSystemTypeMask()
    {
        m_usType = 0;
        m_usMask = 0;
    }

    unsigned short m_usType;                    // +0x00 SHIPSYS_TYPE_*
    unsigned short m_usMask;                    // +0x02
};

// A set of system types (0x18 bytes).
class CSystemFilter
{
public:
    CSystemFilter();                            // 0x4c8780
    void AddType(unsigned short usType, unsigned short usMask); // 0x4c87b0
    // whether the type is in the set (iBit: 0, or a bit its mask must have)
    bool HasType(unsigned short usType, int iBit)
    {
        for (unsigned int i = 0; i < m_cTypes.GetCount(); i++)
        {
            if (m_cTypes[i].m_usType == usType && (iBit == 0 || (m_cTypes[i].m_usMask & (1 << iBit))))
                return true;
        }
        return false;
    }

    static unsigned int s_uNextId;              // 0x5da060
    unsigned int               m_uId;           // +0x00
    CVarArray<SSystemTypeMask> m_cTypes;        // +0x04
};

typedef CLinkIDNode<CSystemFilter, unsigned int> CSystemFilterNode;

// The filters of a window.
// VTABLE: AOA_2_8_0 0x59df10
class CSystemFilters
{
public:
    CSystemFilters()
        : m_cSelected(true)
    {
        m_iChannel = 0;
        m_cSelected.SetSize(5);
        m_cSelected.Fill(0);
    }
    virtual ~CSystemFilters();                // 0x4c8830
    // the filter that lets a type through, or NULL
    CSystemFilter* FindFilter(int iType, int iBit); // 0x4c8930

    int                        m_iChannel;      // +0x04
    CVarArray<DWORD>           m_cSelected;     // +0x08 the systems selected last, newest first
    CLinkIDList<CSystemFilter> m_cFilters;      // +0x1c
};

// Vtables 0x59df14 and 0x59df18.
// VTABLE: AOA_2_8_0 0x59df14 CSystemFilters
// VTABLE: AOA_2_8_0 0x59df18 CLifeLinker
class CTargetWindow : public CSystemFilters, public CLifeLinker
{
public:
    CTargetWindow();                            // 0x4c89a0
    virtual ~CTargetWindow();                   // 0x4c8ab0
    // the shown systems changed (1: cleared, 2: updated)
    virtual void OnNotify(unsigned long dwOwnerId, unsigned long dwArg1, unsigned long dwArg2);  // 0x4c8d50
    // they went away
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);   // 0x4c8ce0
    void SetSystems(CObjectSystems* pcSystems);     // 0x4c8f00
    void ListSystems(CObjectSystems* pcSystems);  // inline in TargetWindow.cpp
    CShipSystem* GetSystem();                   // 0x4c97c0 the first of m_cSystems
    // select the next system and move it to the front of the list
    CShipSystem* SelectNext(bool bUnused);      // 0x4c9320
    // the same for a system of the list; false if it isn't there (placeholder name)
    bool Select(CShipSystem* pcSystem);         // 0x4c9580

    CObjectSystems*           m_pcSystems;      // +0x4c
    CPtrDataList<CShipSystem> m_cSystems;       // +0x50 the ones that pass the filters
};

#endif
