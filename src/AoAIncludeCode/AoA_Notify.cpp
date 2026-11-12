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
