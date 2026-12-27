// CScenarioHdlr (original: ScenarioHdlr.cpp, guessed from its log messages).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "DataStream.hpp"
#include "AoA_Notify.hpp"

// FUNCTION: AOA_2_8_0 0x4c34c0
// ??0CScenarioHdlr@@QAE@XZ
CScenarioHdlr::CScenarioHdlr()
{
    m_pcDataHdlr = NULL;
    m_dwUnk04 = 0;
    m_pcNameList = NULL;
}

// FUNCTION: AOA_2_8_0 0x4c34d0
// ??1CScenarioHdlr@@QAE@XZ
CScenarioHdlr::~CScenarioHdlr()
{
    if (m_pcDataHdlr)
    {
        delete m_pcDataHdlr;
        m_pcDataHdlr = NULL;
    }
    if (m_pcNameList)
    {
        delete [] m_pcNameList;
        m_pcNameList = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4c3510
// ?Init@CScenarioHdlr@@QAEXPBDK@Z
void CScenarioHdlr::Init(const char* pcFile, DWORD dwArg)
{
    m_pcDataHdlr = new CDataHandler(pcFile, 0);
    if (!m_pcDataHdlr->m_bOpen)
    {
        g_cLog.Printf("WARNING CScenarioHdlr::Init [%s] not valid", pcFile);
        if (m_pcDataHdlr)
        {
            delete m_pcDataHdlr;
            m_pcDataHdlr = NULL;
        }
    }
    if (dwArg)
        m_dwUnk04 = dwArg;
}

// FUNCTION: AOA_2_8_0 0x4c35c0
// ?GetScenario@CScenarioHdlr@@QAE_NPBDPAVCMission@@@Z
bool CScenarioHdlr::GetScenario(const char* pcName, CMission* pcMissionData)
{
    if (!pcMissionData)
    {
        g_cLog.Printf("WARNING CScenarioHdlr::GetScenario null pcMissionData");
        return false;
    }
    if (!m_pcDataHdlr || !m_pcDataHdlr->m_bOpen)
        return false;
    unsigned int uSize;
    char* pcData = m_pcDataHdlr->GetEntry(pcName, &uSize);
    if (!pcData)
        return false;

    CDataStream cStream;
    cStream.SetBuffer(pcData, uSize);
    pcMissionData->Read(cStream);
    cStream.Free();
    return true;
}

// FUNCTION: AOA_2_8_0 0x4c3770
// ?SetScenario@CScenarioHdlr@@QAEXPBDPAVCMission@@@Z
void CScenarioHdlr::SetScenario(const char* pcName, CMission* pcMission)
{
    if (!m_pcDataHdlr)
        return;
    CDataStream cStream(0x100000);
    pcMission->Write(cStream);
    m_pcDataHdlr->WriteRecord(pcName, cStream.GetBuffer(), 1, cStream.GetWritten(), 1, 0);
}

// FUNCTION: AOA_2_8_0 0x4c38d0
// ?GetNameList@CScenarioHdlr@@QAEPBDXZ
const char* CScenarioHdlr::GetNameList()
{
    if (!m_pcNameList)
        m_pcNameList = new char[0x400];
    strcpy(m_pcNameList, "Available Missions: ");
    if (m_pcDataHdlr && m_pcDataHdlr->m_bOpen)
    {
        for (WORD i = 0; i < m_pcDataHdlr->m_usEntries; i++)
        {
            SDataEntry sEntry;
            if (m_pcDataHdlr->GetEntryInfo(i, &sEntry))
            {
                strcat(m_pcNameList, " \"");
                strcat(m_pcNameList, sEntry.m_acName);
                strcat(m_pcNameList, "\"");
            }
        }
    }
    else
        strcat(m_pcNameList, "none.");
    return m_pcNameList;
}
