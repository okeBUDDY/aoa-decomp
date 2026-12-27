// Original: D:\dv\aoa\src\AoAIncludeCode\AoA_Notify.cpp
// Station notify records and the comm object's list of them (CAOANotify).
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
    m_iArena = -1;
    m_iSquad = 0;
    m_bFlagged = 0;
    m_usMinutesOnline = 0;
    m_pNext = NULL;
    m_dwRank = 0;
}

// FUNCTION: AOA_2_8_0 0x4a0590
// ??0SNotifyKey@@QAE@XZ
SNotifyKey::SNotifyKey()
{
    m_dwType = 0;
    m_dwId = 0;
}

// FUNCTION: AOA_2_8_0 0x4a05b0
// ?Read@SNotifyKey@@QAE_NAAVCDataStream@@@Z
bool SNotifyKey::Read(CDataStream& rcStream)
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
// ??0CAOANotify@@QAE@XZ
CAOANotify::CAOANotify()
{
    m_pFirst = NULL;
    m_pcDataHdlr = NULL;
    m_pcNotify = NULL;
    m_iFillIndex = -1;
    m_pcNextArena = 0;
}

// FUNCTION: AOA_2_8_0 0x4a0910
// ??1CAOANotify@@QAE@XZ
CAOANotify::~CAOANotify()
{
    if (m_pcNotify)
        m_pcNotify->ClearPlayers();
    ClearRecords();
    if (m_pcNotify)
    {
        for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            m_pcNotify->RemoveArena(pcNode->GetItem());
    }
    m_pcNextArena = 0;
    m_cArenas.RemoveAll();
    if (m_pcDataHdlr)
    {
        delete m_pcDataHdlr;
        m_pcDataHdlr = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a0b20
// ?SetNotify@CAOANotify@@QAEXPAVINotifyListener@@@Z
void CAOANotify::SetNotify(INotifyListener* pcNotify)
{
#line 122
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x4a0b60
// ?RemoveListener@CAOANotify@@QAEXPAVINotifyListener@@@Z
void CAOANotify::RemoveListener(INotifyListener* pcNotify)
{
    if (m_pcNotify)
    {
#line 133
        AOA_ASSERT(m_pcNotify == pcNotify);
        m_pcNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a0ba0
// ?Find@CAOANotify@@QAEPAUSNotifyRecord@@H@Z
SNotifyRecord* CAOANotify::Find(int iId)
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        if (p->m_dwId == (DWORD)iId)
            return p;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4a0bc0
// ?Init@CAOANotify@@QAEXPBD@Z
void CAOANotify::Init(const char* pcFile)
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
    m_pcDataHdlr = new CDataHandler(pcFile, 0);
#line 163
    AOA_ASSERT(m_pcDataHdlr);
    if (!m_pcDataHdlr->m_bOpen)
        m_pcDataHdlr->ReadIn(pcFile, 1);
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
// ?GetFileRecord@CAOANotify@@QAE_NPAUSNotifyKey@@H@Z
bool CAOANotify::GetFileRecord(SNotifyKey* pcFillInfo, int iId)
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
// ?FindPlayer@CAOANotify@@QAE_NPAUSNotifyKey@@PBD@Z
bool CAOANotify::FindPlayer(SNotifyKey* pcKey, const char* pcName)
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
            pcKey->Read(*pcStream);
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
// ?GetRecord@CAOANotify@@QAE_NPAUSNotifyRecord@@H@Z
bool CAOANotify::GetRecord(SNotifyRecord* pcFillInfo, int iId)
{
#line 265
    AOA_ASSERT(pcFillInfo);
    SNotifyRecord* p = Find(iId);
    if (p)
    {
        *pcFillInfo = *p;
        return true;
    }
    if (!GetFileRecord(pcFillInfo, iId))
        return false;
    pcFillInfo->ClearState();
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a1280
// ?FillNext@CAOANotify@@QAE_NPAUSNotifyRecord@@_N@Z
bool CAOANotify::FillNext(SNotifyRecord* pcFillRecord, bool bRestart)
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
// ?NextArena@CAOANotify@@QAEPAUSArenaInfo@@_N@Z
SArenaInfo* CAOANotify::NextArena(bool bRestart)
{
    m_pcNextArena = NULL;
    if (bRestart)
        m_pcNextArena = m_cArenas.m_pcFirstNode;
    return m_pcNextArena ? m_pcNextArena->m_pcItem : NULL;
}

// FUNCTION: AOA_2_8_0 0x4a1470
// ?FindArena@CAOANotify@@QAEPAUSArenaInfo@@H@Z
SArenaInfo* CAOANotify::FindArena(int iId)
{
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_dwId == (DWORD)iId)
            return pcNode->m_pcItem;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4a14a0
// ?GetTotalPlayers@CAOANotify@@QAEHXZ
int CAOANotify::GetTotalPlayers()
{
    int iPlayers = 0;
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SArenaInfo* psArena = pcNode->m_pcItem;
        if (psArena->m_dwId != (DWORD)-1 && psArena->m_dwId != 0)
            iPlayers += psArena->m_iPlayers;
    }
    return iPlayers;
}

// FUNCTION: AOA_2_8_0 0x4a14d0
// ?AddNotificationEntry@CAOANotify@@QAEPAUSNotifyRecord@@PAUSNotifyKey@@@Z
SNotifyRecord* CAOANotify::AddNotificationEntry(SNotifyKey* pcRecord)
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
    pcEntry->m_bFlagged = 0;
    pcEntry->m_pNext = m_pFirst;
    m_pFirst = pcEntry;
    if (m_pcNotify)
        m_pcNotify->AddPlayer(pcEntry, 0);
    return pcEntry;
}

// FUNCTION: AOA_2_8_0 0x4a15b0
// ?FlagArenas@CAOANotify@@QAEXXZ
void CAOANotify::FlagArenas()
{
    if (m_pcNotify)
        for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->m_bRemoved = true;
}

// FUNCTION: AOA_2_8_0 0x4a15d0
// ?PurgeFlaggedArenas@CAOANotify@@QAEXXZ
void CAOANotify::PurgeFlaggedArenas()
{
    if (!m_pcNotify)
        return;
    CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode;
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
            for (pcFound = m_cArenas.m_pcFirstNode; pcFound; pcFound = pcFound->m_pcNext)
                if (pcFound->m_pcItem->m_dwId == dwId)
                    break;
            if (pcFound)
            {
                if (m_pcNotify)
                    m_pcNotify->RemoveArena(pcFound->m_pcItem);
                if (m_pcNextArena == pcFound)
                    m_pcNextArena = 0;
                delete pcFound;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a1650
// ?PurgeFlagged@CAOANotify@@QAEXXZ
void CAOANotify::PurgeFlagged()
{
    bool bFound;
    do
    {
        bFound = false;
        SNotifyRecord* pPrev = NULL;
        for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        {
            if (p->m_bFlagged)
            {
                p->m_iArena = -1;
                p->m_usMinutesOnline = 0;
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
// ?AddFileRecord@CAOANotify@@QAEXPAUSNotifyKey@@H@Z
void CAOANotify::AddFileRecord(SNotifyKey* pcRecord, int iArg)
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
// ?UpdatePlayer@CAOANotify@@QAEXPBDKHH@Z
void CAOANotify::UpdatePlayer(const char* pcName, DWORD dwId, int iRank, int iArg)
{
    SNotifyKey sKey;
    sKey.m_cName.Set(pcName);
    sKey.m_dwId = dwId;
    sKey.m_bRank = iRank;
    AddFileRecord(&sKey, iArg);
}

// FUNCTION: AOA_2_8_0 0x4a1a30
// ?SetPlayerState@CAOANotify@@QAEXKHGHK@Z
void CAOANotify::SetPlayerState(DWORD dwId, int iSquad, unsigned short usMinutes, int iArena, DWORD dwRank)
{
    SNotifyRecord* p = Find(dwId);
    if (p)
    {
        int iChanged = 0;
        p->m_dwRank = dwRank;
        if (p->m_iArena != iArena)
        {
            iChanged = 4;
            p->m_iArena = iArena;
        }
        if (p->m_usMinutesOnline != usMinutes)
        {
            iChanged |= 8;
            p->m_usMinutesOnline = usMinutes;
        }
        if (p->m_iSquad != iSquad)
        {
            iChanged |= 2;
            p->m_iSquad = iSquad;
        }
        if (m_pcNotify && iChanged)
            m_pcNotify->AddPlayer(p, iChanged);
    }
}

// FUNCTION: AOA_2_8_0 0x4a1ab0
// ?SetGameServerInfo@CAOANotify@@QAEXPAUSArenaInfo@@@Z
void CAOANotify::SetGameServerInfo(SArenaInfo* psGameServer)
{
    if (!psGameServer)
    {
        g_cLog.Printf("WARNING -- CAOANotify::SetGameServerInfo psGameServer NULL");
        return;
    }
    CLinkIDNode<SArenaInfo, unsigned int>* pcOld = FindArenaNode(psGameServer->m_dwId);
    CLinkIDNode<SArenaInfo, unsigned int>* pcNode = pcOld ? pcOld : m_cArenas.AddNode();
    SArenaInfo* psItem = pcNode->m_pcItem;
    *psItem = *psGameServer;
    psItem->m_bRemoved = false;
    if (m_pcNotify)
        m_pcNotify->OnArenaUpdate(psItem, pcOld == NULL);
}

// FUNCTION: AOA_2_8_0 0x4a1b90
// ?FlagRecords@CAOANotify@@QAEXXZ
void CAOANotify::FlagRecords()
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
        p->m_bFlagged = 1;
}

// FUNCTION: AOA_2_8_0 0x4a1bb0
// ?UnflagRecord@CAOANotify@@QAE_NK@Z
bool CAOANotify::UnflagRecord(DWORD dwId)
{
    for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
    {
        if (p->m_dwId == dwId)
        {
            p->m_bFlagged = 0;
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
