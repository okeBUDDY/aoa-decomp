// Original: D:\dv\aoa\src\AoAIncludeCode\AoA_Notify.cpp
// Station notify records and the comm object's list of them (CSquadMgr).
#include <windows.h>
#include <stdlib.h>
#include "LogFile.hpp"
#include "WinTypes.hpp"
#include "DataStream.hpp"
#pragma hdrstop
#include "AoA_Notify.hpp"
#line 11 "D:\\dv\\aoa\\src\\AoAIncludeCode\\AoA_Notify.cpp"

enum { NOTIFY_DATAID = 0x806761d1, NOTIFY_VERSION = 0x10002, NOTIFY_VERSION_OLD = 0x10001 };

// FUNCTION: AOA_2_8_0 0x4a0560
// ??0SNotifyRecord@@QAE@XZ
SNotifyRecord::SNotifyRecord()
{
    m_dwType = 0;
    m_dwId = 0;
    m_iUnk18 = -1;
    m_iUnk1c = 0;
    m_bUnk20 = 0;
    m_usUnk22 = 0;
    m_pNext = NULL;
    m_dwUnk24 = 0;
}

// FUNCTION: AOA_2_8_0 0x4a0590
// ??0SNotifyKey@@QAE@XZ
SNotifyKey::SNotifyKey()
{
    m_dwType = 0;
    m_dwId = 0;
}

// FUNCTION: AOA_2_8_0 0x4a05b0
// ?Read@SNotifyRecord@@QAE_NAAVCDataStream@@@Z
bool SNotifyRecord::Read(CDataStream& rcStream)
{
    uint32 uId;
    rcStream.Read(uId);
    if (uId != NOTIFY_DATAID)
    {
        rcStream.Rewind(sizeof(uId));
        return false;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    switch (uVersion)
    {
    case NOTIFY_VERSION_OLD:
        rcStream.Read((uint32&)m_dwId);
        rcStream.Read(m_cName);
        rcStream.ReadData(&m_dwType, sizeof(m_dwType));
        m_bRank = 0;
        return true;
    case NOTIFY_VERSION:
        rcStream.Read((uint32&)m_dwId);
        rcStream.Read(m_cName);
        rcStream.ReadData(&m_dwType, sizeof(m_dwType));
        rcStream.ReadByte(m_bRank);
        return true;
    default:
        rcStream.Rewind(sizeof(uVersion));
        return false;
    }
}

void SNotifyKey::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)NOTIFY_DATAID);
    rcStream.Write((uint32)NOTIFY_VERSION);
    rcStream.Write((uint32)m_dwId);
    rcStream.Write(m_cName);
    rcStream.WriteData(&m_dwType, sizeof(m_dwType));
    rcStream.WriteByte(m_bRank);
}

// FUNCTION: AOA_2_8_0 0x4a08e0
// ??0CSquadMgr@@QAE@XZ
CSquadMgr::CSquadMgr()
{
    m_pFirst = NULL;
    m_pcDataHdlr = NULL;
    m_pcNotify = NULL;
    m_iFillIndex = -1;
    m_pcItem = 0;
}

// FUNCTION: AOA_2_8_0 0x4a0910
// ??1CSquadMgr@@QAE@XZ
CSquadMgr::~CSquadMgr()
{
    if (m_pcNotify)
        m_pcNotify->ClearPlayers();
    ClearRecords();
    if (m_pcNotify)
    {
        for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            m_pcNotify->RemoveItem(pcNode->GetItem());
    }
    m_pcItem = 0;
    m_cItems.RemoveAll();
    if (m_pcDataHdlr)
    {
        delete m_pcDataHdlr;
        m_pcDataHdlr = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a0b20
// ?SetNotify@CSquadMgr@@QAEXPAVISquadNotify@@@Z
void CSquadMgr::SetNotify(ISquadNotify* pcNotify)
{
#line 122
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x4a0b60
// ?RemoveListener@CSquadMgr@@QAEXPAVISquadNotify@@@Z
void CSquadMgr::RemoveListener(ISquadNotify* pcNotify)
{
    if (m_pcNotify)
    {
#line 133
        AOA_ASSERT(m_pcNotify == pcNotify);
        m_pcNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a0ba0
// ?Find@CSquadMgr@@QAEPAUSNotifyRecord@@H@Z
SNotifyRecord* CSquadMgr::Find(int iId)
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        if (p->m_dwId == (DWORD)iId)
            return p;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4a0bc0
// ?Init@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::Init(const char* pcFile)
{
    if (m_pcNotify)
        m_pcNotify->ClearPlayers();
    ClearRecords();
    if (m_pcDataHdlr)
        g_cLog.Printf("PANIC -- CAOANotify::Init called after SetDataHandler, using new data file(%s) old(%s)",
                      pcFile, m_pcDataHdlr->m_acFile);
    if (m_pcDataHdlr)
    {
        delete m_pcDataHdlr;
        m_pcDataHdlr = NULL;
    }
    m_pcDataHdlr = new CDataHdlr(pcFile, 0);
#line 163
    AOA_ASSERT(m_pcDataHdlr);
    if (!m_pcDataHdlr->m_bOpen)
        m_pcDataHdlr->Create(pcFile, 1);
    if (!m_pcDataHdlr->m_bOpen)
    {
        g_cLog.Printf("PANIC CAOANotify::Init -- unable to open [%s]", pcFile);
        if (m_pcDataHdlr)
        {
            delete m_pcDataHdlr;
            m_pcDataHdlr = NULL;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a0d20
// ?Fetch@CSquadMgr@@QAE_NPAUSNotifyRecord@@H@Z
bool CSquadMgr::Fetch(SNotifyRecord* pcFillInfo, int iId)
{
    if (!m_pcDataHdlr)
    {
        g_cLog.Printf("WARNING CAOANotify::GetFileRecord 2 m_pcDataHdlr null");
        return false;
    }
    char acName[16];
    unsigned int uSize;
    sprintf(acName, "%010ld", iId);
    char* szBuf = m_pcDataHdlr->GetEntry(acName, &uSize);
    if (!szBuf)
        return false;
    CDataStream* pcStream = new CDataStream(0x800);
    pcStream->SetBuffer(szBuf, uSize);
    pcFillInfo->Read(*pcStream);
    delete pcStream;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a0f50
// ?FindPlayer@CSquadMgr@@QAE_NPAUSNotifyKey@@PBD@Z
bool CSquadMgr::FindPlayer(SNotifyKey* pcKey, const char* pcName)
{
    if (!m_pcDataHdlr)
    {
        g_cLog.Printf("WARNING CAOANotify::GetFileRecord 2 m_pcDataHdlr null");
        return false;
    }
    CDataStream* pcStream = new CDataStream(0x400);
    bool bFound = false;
    int i = 0;
    SDataEntry sEntry;
    while (m_pcDataHdlr->GetEntryInfo(i, &sEntry))
    {
#line 235
        AOA_ASSERT(m_pcDataHdlr);
        unsigned int uSize;
        char* szBuf = m_pcDataHdlr->GetEntry(sEntry.m_acName, &uSize);
        if (szBuf)
        {
            pcStream->SetBuffer(szBuf, uSize);
            ((SNotifyRecord*)pcKey)->Read(*pcStream);
            if (pcKey->IsName(pcName))
            {
                bFound = true;
                break;
            }
        }
        i++;
    }
    delete pcStream;
    return bFound;
}

// FUNCTION: AOA_2_8_0 0x4a11b0
// ?GetRecord@CSquadMgr@@QAE_NPAUSNotifyRecord@@H@Z
bool CSquadMgr::GetRecord(SNotifyRecord* pcFillInfo, int iId)
{
#line 265
    AOA_ASSERT(pcFillInfo);
    SNotifyRecord* p = Find(iId);
    if (p)
    {
        *pcFillInfo = *p;
        return true;
    }
    if (!Fetch(pcFillInfo, iId))
        return false;
    pcFillInfo->ClearState();
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a1280
// ?FillNext@CSquadMgr@@QAE_NPAUSNotifyRecord@@_N@Z
bool CSquadMgr::FillNext(SNotifyRecord* pcFillRecord, bool bRestart)
{
#line 327
    AOA_ASSERT(pcFillRecord);
    if (++m_iFillIndex < 0 || bRestart)
        m_iFillIndex = 0;
    unsigned int uSize = 0;
#line 334
    AOA_ASSERT(m_pcDataHdlr);
    char* szBuf = m_pcDataHdlr->GetEntry(m_iFillIndex, &uSize);
    if (szBuf == NULL)
        return false;
    CDataStream cStream;
    cStream.SetBuffer(szBuf, uSize);
    pcFillRecord->Read(cStream);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a1450
// ?NextArena@CSquadMgr@@QAEPAUSArenaInfo@@_N@Z
SArenaInfo* CSquadMgr::NextArena(bool bRestart)
{
    m_pcItem = NULL;
    if (bRestart)
        m_pcItem = m_cItems.m_pcFirstNode;
    return m_pcItem ? m_pcItem->m_pcItem : NULL;
}

// FUNCTION: AOA_2_8_0 0x4a1470
// ?FindArena@CSquadMgr@@QAEPAUSArenaInfo@@H@Z
SArenaInfo* CSquadMgr::FindArena(int iId)
{
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_dwId == (DWORD)iId)
            return pcNode->m_pcItem;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4a14a0
// ?GetTotalPlayers@CSquadMgr@@QAEHXZ
int CSquadMgr::GetTotalPlayers()
{
    int iPlayers = 0;
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SArenaInfo* psArena = pcNode->m_pcItem;
        if (psArena->m_dwId != (DWORD)-1 && psArena->m_dwId != 0)
            iPlayers += psArena->m_iPlayers;
    }
    return iPlayers;
}

// FUNCTION: AOA_2_8_0 0x4a14d0
// ?AddNotificationEntry@CSquadMgr@@QAEPAUSNotifyRecord@@PAUSNotifyKey@@@Z
SNotifyRecord* CSquadMgr::AddNotificationEntry(SNotifyKey* pcRecord)
{
    if (pcRecord == NULL)
    {
        g_cLog.Printf("WARNING CAOANotify::AddNotificationEntry null pcRecord");
        return NULL;
    }
    SNotifyRecord* pcEntry;
    for (pcEntry = m_pFirst; pcEntry; pcEntry = pcEntry->m_pNext)
    {
        if (pcEntry->m_dwId == pcRecord->m_dwId)
        {
            g_cLog.Printf("WARNING CAOANotify::AddNotificationEntry adding duplicate [%d]", pcRecord->m_dwId);
            return pcEntry;
        }
    }
    pcEntry = new SNotifyRecord;
    pcEntry->m_dwType = pcRecord->m_dwType;
    pcEntry->m_dwId = pcRecord->m_dwId;
    pcEntry->m_cName = pcRecord->m_cName;
    pcEntry->m_bRank = pcRecord->m_bRank;
    pcEntry->m_bUnk20 = 0;
    pcEntry->m_pNext = m_pFirst;
    m_pFirst = pcEntry;
    if (m_pcNotify)
        m_pcNotify->AddPlayer(pcEntry, 0);
    return pcEntry;
}

// FUNCTION: AOA_2_8_0 0x4a15b0
// ?FlagItems@CSquadMgr@@QAEXXZ
void CSquadMgr::FlagItems()
{
    if (m_pcNotify)
        for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->m_bRemoved = true;
}

// FUNCTION: AOA_2_8_0 0x4a15d0
// ?PurgeFlaggedItems@CSquadMgr@@QAEXXZ
void CSquadMgr::PurgeFlaggedItems()
{
    if (!m_pcNotify)
        return;
    CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cItems.m_pcFirstNode;
    while (pcNode)
    {
        CLinkIDNode<SArenaInfo, unsigned int>* pcFlagged = NULL;
        if (pcNode->m_pcItem->m_bRemoved)
            pcFlagged = pcNode;
        pcNode = pcNode->m_pcNext;
        if (pcFlagged)
        {
            DWORD dwId = pcFlagged->m_pcItem->m_dwId;
            CLinkIDNode<SArenaInfo, unsigned int>* pcFound;
            for (pcFound = m_cItems.m_pcFirstNode; pcFound; pcFound = pcFound->m_pcNext)
                if (pcFound->m_pcItem->m_dwId == dwId)
                    break;
            if (pcFound)
            {
                if (m_pcNotify)
                    m_pcNotify->RemoveItem(pcFound->m_pcItem);
                if (m_pcItem == pcFound)
                    m_pcItem = 0;
                delete pcFound;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a1650
// ?PurgeFlagged@CSquadMgr@@QAEXXZ
void CSquadMgr::PurgeFlagged()
{
    bool bFound;
    do
    {
        bFound = false;
        SNotifyRecord* pPrev = NULL;
        for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        {
            if (p->m_bUnk20)
            {
                p->m_iUnk18 = -1;
                p->m_usUnk22 = 0;
                if (m_pcNotify)
                    m_pcNotify->RemovePlayer(p->m_dwId);
                if (pPrev)
                    pPrev->m_pNext = p->m_pNext;
                else
                    m_pFirst = p->m_pNext;
                delete p;
                bFound = true;
                break;
            }
            pPrev = p;
        }
    } while (bFound);
}

// FUNCTION: AOA_2_8_0 0x4a16c0
// ?AddFileRecord@CSquadMgr@@QAEXPAUSNotifyKey@@H@Z
void CSquadMgr::AddFileRecord(SNotifyKey* pcRecord, int iArg)
{
    if (!pcRecord)
    {
        g_cLog.Printf("WARNING CAOANotify::AddFileRecord null pcRecord");
        return;
    }
    char acName[16];
    sprintf(acName, "%010ld", pcRecord->GetId());
    CDataStream* pcStream = new CDataStream(0x400);
    pcRecord->Write(*pcStream);
#line 612
    AOA_ASSERT(m_pcDataHdlr);
    if (!m_pcDataHdlr->WriteRecord(acName, pcStream->GetBuffer(), 1, pcStream->GetWritten(), 1, 0))
        g_cLog.Printf("PANIC -- CAOANotify::AddFileRecord %s did NOT write successfully 1", acName);
    if (!m_pcDataHdlr->GetEntrySize(acName, NULL))
        g_cLog.Printf("PANIC -- CAOANotify::AddFileRecord %s did NOT write successfully 2", acName);
    delete pcStream;
}

// FUNCTION: AOA_2_8_0 0x4a1990
// ?UpdatePlayer@CSquadMgr@@QAEXPBDKHH@Z
void CSquadMgr::UpdatePlayer(const char* pcName, DWORD dwId, int iRank, int iArg)
{
    SNotifyKey sKey;
    sKey.m_cName.Set(pcName);
    sKey.m_dwId = dwId;
    sKey.m_bRank = iRank;
    AddFileRecord(&sKey, iArg);
}

// FUNCTION: AOA_2_8_0 0x4a1a30
// ?SetPlayerState@CSquadMgr@@QAEXKHGHK@Z
void CSquadMgr::SetPlayerState(DWORD dwId, int iArg1, unsigned short usArg2, int iArg3, DWORD dwArg4)
{
    SNotifyRecord* p = Find(dwId);
    if (p)
    {
        int iChanged = 0;
        p->m_dwUnk24 = dwArg4;
        if (p->m_iUnk18 != iArg3)
        {
            iChanged = 4;
            p->m_iUnk18 = iArg3;
        }
        if (p->m_usUnk22 != usArg2)
        {
            iChanged |= 8;
            p->m_usUnk22 = usArg2;
        }
        if (p->m_iUnk1c != iArg1)
        {
            iChanged |= 2;
            p->m_iUnk1c = iArg1;
        }
        if (m_pcNotify && iChanged)
            m_pcNotify->AddPlayer(p, iChanged);
    }
}

// FUNCTION: AOA_2_8_0 0x4a1ab0
// ?SetGameServerInfo@CSquadMgr@@QAEXPAUSArenaInfo@@@Z
void CSquadMgr::SetGameServerInfo(SArenaInfo* psGameServer)
{
    if (!psGameServer)
    {
        g_cLog.Printf("WARNING -- CAOANotify::SetGameServerInfo psGameServer NULL");
        return;
    }
    CLinkIDNode<SArenaInfo, unsigned int>* pcOld = FindArenaNode(psGameServer->m_dwId);
    CLinkIDNode<SArenaInfo, unsigned int>* pcNode = pcOld ? pcOld : m_cItems.AddNode();
    SArenaInfo* psItem = pcNode->m_pcItem;
    *psItem = *psGameServer;
    psItem->m_bRemoved = false;
    if (m_pcNotify)
        m_pcNotify->OnArenaUpdate(psItem, pcOld == NULL);
}

// FUNCTION: AOA_2_8_0 0x4a1b90
// ?FlagRecords@CSquadMgr@@QAEXXZ
void CSquadMgr::FlagRecords()
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        p->m_bUnk20 = 1;
}

// FUNCTION: AOA_2_8_0 0x4a1bb0
// ?UnflagRecord@CSquadMgr@@QAE_NK@Z
bool CSquadMgr::UnflagRecord(DWORD dwId)
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
    {
        if (p->m_dwId == dwId)
        {
            p->m_bUnk20 = 0;
            return true;
        }
    }
    return false;
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4a1be0
// ?Rewind@CDataStream@@QAEXJ@Z
// TEMPLATE: AOA_2_8_0 0x4a1c20
// ?AddNode@?$CLinkIDList@USArenaInfo@@I@@QAEPAV?$CLinkIDNode@USArenaInfo@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x4a1d90
// ??_G?$CLinkIDNode@USArenaInfo@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59d3dc
// class CLinkIDNode<SArenaInfo, unsigned int>
// FUNCTION: AOA_2_8_0 0x4a1ec0
// ?WriteByte@CDataStream@@QAEXE@Z
// FUNCTION: AOA_2_8_0 0x4a1f40
// ?ReadByte@CDataStream@@QAEXAAE@Z
