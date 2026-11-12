// Original: D:\dv\aoa\src\AoAIncludeCode\AoA_Notify.cpp
// Station notify records and the comm object's list of them (CSquadMgr).
#include <windows.h>
#include <stdlib.h>
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/DataStream.hpp"
#include "AoA_Notify.hpp"

// FUNCTION: 0x4a0560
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

// FUNCTION: 0x4a0590
SNotifyKey::SNotifyKey()
{
    m_dwType = 0;
    m_dwId = 0;
}

// FUNCTION: 0x4a08e0
CSquadMgr::CSquadMgr()
{
    m_pFirst = NULL;
    m_pcDataHdlr = NULL;
    m_pcNotify = NULL;
    m_iFillIndex = -1;
    m_dwUnk14 = 0;
}

// FUNCTION: 0x4a0910
CSquadMgr::~CSquadMgr()
{
    if (m_pcNotify)
        m_pcNotify->ClearPlayers();
    ClearRecords();
    if (m_pcNotify)
    {
        for (CLinkIDNode<SSquadItem, unsigned int>* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            m_pcNotify->RemoveItem(pcNode->m_pcItem);
    }
    m_dwUnk14 = 0;
    m_cItems.RemoveAll();
    if (m_pcDataHdlr)
    {
        delete m_pcDataHdlr;
        m_pcDataHdlr = NULL;
    }
}

// FUNCTION: 0x4a0b20
void CSquadMgr::SetNotify(ISquadNotify* pcNotify)
{
#line 122
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
}

// FUNCTION: 0x4a0b60
void CSquadMgr::RemoveListener(ISquadNotify* pcNotify)
{
    if (m_pcNotify)
    {
#line 133
        AOA_ASSERT(m_pcNotify == pcNotify);
        m_pcNotify = NULL;
    }
}

// 0x4a0ba0 is the out-of-line copy of the inline CSquadMgr::Find, kept from another obj (0x4365e0 calls it).

// FUNCTION: 0x4a0bc0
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

// FUNCTION: 0x4a11b0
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

// FUNCTION: 0x4a1280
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
    cStream.Attach(szBuf, uSize);
    pcFillRecord->Read(cStream);
    return true;
}
