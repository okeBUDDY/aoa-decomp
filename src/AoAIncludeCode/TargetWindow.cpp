// What a target window shows of its ship (0x4c8780-0x4c9937).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"
#include "ResMgr.hpp"
#include "TargetWindow.hpp"

// GLOBAL: AOA_2_8_0 0x5da060
unsigned int CSystemFilter::s_uNextId = 1;

// FUNCTION: AOA_2_8_0 0x4c8780
CSystemFilter::CSystemFilter()
    : m_uId(s_uNextId++), m_cTypes(true)
{
}

// FUNCTION: AOA_2_8_0 0x4c87b0
void CSystemFilter::AddType(unsigned short usType, unsigned short usMask)
{
    for (unsigned int i = 0; i < m_cTypes.GetCount(); i++)
    {
        if (m_cTypes[i].m_usType == usType && (usMask == 0 || m_cTypes[i].m_usMask == usMask))
            return;
    }
    SSystemTypeMask sType;
    sType.m_usType = usType;
    sType.m_usMask = usMask;
    m_cTypes.Add(sType);
}

// Always expanded; its place shows in the exe, as ??_G and the destructor follow it.
CSystemFilters::CSystemFilters()
    : m_cSelected(true)
{
    m_iChannel = 0;
    m_cSelected.SetSize(5);
    m_cSelected.Fill(0);
}

// Compiled from the headers.
// SYNTHETIC: AOA_2_8_0 0x4c8810
// ??_GCSystemFilters@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4c8830
// ??1CSystemFilters@@UAE@XZ
CSystemFilters::~CSystemFilters()
{
}

// FUNCTION: AOA_2_8_0 0x4c8930
CSystemFilter* CSystemFilters::FindFilter(int iType, int iBit)
{
    for (CSystemFilterNode* pcNode = m_cFilters.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->HasType((unsigned short)iType, iBit))
            return pcNode->m_pcItem;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4c89a0
CTargetWindow::CTargetWindow()
{
    m_pcSystems = NULL;
}

// FUNCTION: AOA_2_8_0 0x4c8ab0
// ??1CTargetWindow@@UAE@XZ
CTargetWindow::~CTargetWindow()
{
}

// Refill the list from pcSystems with what the filters let through (placeholder name;
// always inlined).
inline void CTargetWindow::ListSystems(CSceneObj* pcSystems)
{
    m_cSystems.RemoveAll();
    for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        int iType = pcNode->m_pcItem->m_iType;
        if (FindFilter(iType, 0))
            m_cSystems.AddItem(pcNode->m_pcItem, false);
    }
}

// FUNCTION: AOA_2_8_0 0x4c8ce0
void CTargetWindow::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    if (!m_pcSystems || m_pcSystems->m_dwOwnerId != dwOwnerId)
    {
        g_cLog.Printf("Channel(%d): Remove systems link(%d)", m_iChannel, dwOwnerId);
        m_pcSystems = NULL;
        CAOATarget* pcArena = g_pcWorld->m_pcArena;
        CGameShip* pcShip = pcArena->GetEntry(m_iChannel);
        SetSystems(pcShip ? pcShip->m_pcSceneObj : NULL);
    }
}

// FUNCTION: AOA_2_8_0 0x4c8d50
void CTargetWindow::OnNotify(unsigned long dwOwnerId, unsigned long dwArg1, unsigned long dwArg2)
{
    if (m_pcSystems && dwOwnerId == m_pcSystems->m_dwOwnerId)
    {
        switch (dwArg1)
        {
        case 2:
        {
            g_cLog.Printf("Channel(%d): update systems list(%d)", m_iChannel, dwOwnerId);
            m_cSelected.Fill(0);
            ListSystems(m_pcSystems);
            break;
        }
        case 1:
            g_cLog.Printf("Channel(%d): empty systems list(%d)", m_iChannel, dwOwnerId);
            SetSystems(NULL);
            break;
        }
    }
}

// pcSystems if it is a vessel's, else NULL (placeholder name)
inline CSceneObj* AsVessel(CSceneObj* pcSystems)
{
    if (pcSystems)
        return pcSystems->m_iObjClass >= OBJCLASS_UNK5001 && pcSystems->m_iObjClass <= OBJCLASS_UNK5002 ? pcSystems : NULL;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4c8f00
void CTargetWindow::SetSystems(CSceneObj* pcArg)
{
    CSceneObj* pcSystems = AsVessel(pcArg);
    if (m_pcSystems != pcSystems)
    {
        if (m_pcSystems)
            m_pcSystems->Unlink(this, true);
        m_pcSystems = pcSystems;
        m_cSelected.Fill(0);
        if (pcSystems)
        {
            pcSystems->Link(this, 0, true);
            g_cLog.Printf("Channel(%d): add new systems link(%d)", m_iChannel, pcSystems->m_dwOwnerId);
            ListSystems(pcSystems);
            SelectNext(true);
        }
        else
        {
            m_cSystems.RemoveAll();
            g_cLog.Printf("Channel(%d): NULL systems link", m_iChannel);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4c9320
// ?SelectNext@CTargetWindow@@QAEPAVCShipSystem@@_N@Z
CShipSystem* CTargetWindow::SelectNext(bool bUnused)
{
    if (m_pcSystems)
    {
        CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode;
        if (m_cSelected[0])
            pcNode = pcNode->m_pcNext;
        CShipSystem* pcSystem = NULL;
        if (pcNode)
        {
            pcSystem = pcNode->m_pcItem;
            m_cSelected.MoveItem(m_cSelected.GetCount(), 0);
            m_cSelected[0] = pcSystem->m_dwSystemId;
            CPtrDNode<CShipSystem>* pcPrev = pcNode->m_pcPrev;
            while (pcPrev)
            {
                CPtrDNode<CShipSystem>* pcMove = pcPrev;
                pcPrev = pcPrev->m_pcPrev;
                pcMove->MoveAfter(m_cSystems.m_pcLastNode);
            }
        }
        return pcSystem;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4c9580
bool CTargetWindow::Select(CShipSystem* pcSystem)
{
    if (m_pcSystems)
    {
        CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNode(pcSystem);
        if (pcNode)
        {
            if (pcNode->m_pcPrev)       // to the front
                pcNode->MoveBefore(m_cSystems.m_pcFirstNode);
            m_cSelected.MoveItem(m_cSelected.GetCount(), 0);
            m_cSelected[0] = pcSystem->m_dwSystemId;
            return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c97c0
CShipSystem* CTargetWindow::GetSystem()
{
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode;
    return pcNode ? pcNode->m_pcItem : NULL;
}

// SYNTHETIC: AOA_2_8_0 0x4c8a90
// ??_GCTargetWindow@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4c9250
// ?Link@CLifeLinker@@QAEXPAV1@K_N@Z
// TEMPLATE: AOA_2_8_0 0x4c97d0
// ?AddItem@?$CPtrDataList@VCShipSystem@@@@QAEPAVCShipSystem@@PAV2@_N@Z
// TEMPLATE: AOA_2_8_0 0x4c97f0
// ?Add@?$CVarArray@USSystemTypeMask@@@@QAEIIPBUSSystemTypeMask@@@Z

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x4c9930
// ??_ECTargetWindow@@WCM@AEPAXI@Z
