// CScenarioHdlr (original: ScenarioHdlr.cpp, guessed from its log messages).
#include "AoAGame.h"
#include "AoA_Notify.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define MISSION_ROOM 0x100000u  // bytes for a mission that is written
#define MISSION_NAMES_LEN 0x400u

// FUNCTION: AOA_2_8_0 0x4C34C0
// ??0CScenarioHdlr@@QAE@XZ
CScenarioHdlr::CScenarioHdlr() {
  m_pcDataHdlr = NULL;
  m_dwUnused = 0u;
  m_pcNameList = NULL;
}

// FUNCTION: AOA_2_8_0 0x4C34D0
// ??1CScenarioHdlr@@QAE@XZ
CScenarioHdlr::~CScenarioHdlr() {
  SAFE_DELETE(m_pcDataHdlr);
  SAFE_DELETE_ARRAY(m_pcNameList);
}

// FUNCTION: AOA_2_8_0 0x4C3510
// ?Init@CScenarioHdlr@@QAEXPBDK@Z
void CScenarioHdlr::Init(const char* pcFile, DWORD dwUnused) {
  m_pcDataHdlr = new CDataHandler(pcFile, false);
  if (!m_pcDataHdlr->m_bOpen) {
    g_cLog.Printf("WARNING CScenarioHdlr::Init [%s] not valid", pcFile);
    SAFE_DELETE(m_pcDataHdlr);
  }
  if (dwUnused) m_dwUnused = dwUnused;
}

// FUNCTION: AOA_2_8_0 0x4C35C0
// ?GetScenario@CScenarioHdlr@@QAE_NPBDPAVCMission@@@Z
bool CScenarioHdlr::GetScenario(const char* pcName, CMission* pcMissionData) {
  if (!pcMissionData) {
    g_cLog.Printf("WARNING CScenarioHdlr::GetScenario null pcMissionData");
    return false;
  }
  if (!m_pcDataHdlr || !m_pcDataHdlr->m_bOpen) return false;
  unsigned int uSize;
  char* pcData = m_pcDataHdlr->GetEntry(pcName, &uSize);
  if (!pcData) return false;

  CDataStream cStream;
  cStream.SetBuffer(pcData, uSize);
  // always true, so VC6 drops the test; its table of clean-up states keeps the
  // two of the second way out
  if (cStream.m_szDataBuf) {
    pcMissionData->Read(cStream);
    cStream.Free();
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4C3770
// ?SetScenario@CScenarioHdlr@@QAEXPBDPAVCMission@@@Z
void CScenarioHdlr::SetScenario(const char* pcName, CMission* pcMission) {
  if (!m_pcDataHdlr) return;
  CDataStream cStream(MISSION_ROOM);
  pcMission->Write(cStream);
  m_pcDataHdlr->PutData(pcName, cStream.GetBuffer(), 1, cStream.GetWritten(),
                        DATA_CIPHER_FILE_KEY, DATA_COMPRESS);
}

// FUNCTION: AOA_2_8_0 0x4C38D0
// ?GetNameList@CScenarioHdlr@@QAEPBDXZ
const char* CScenarioHdlr::GetNameList() {
  if (!m_pcNameList) m_pcNameList = new char[MISSION_NAMES_LEN];
  strcpy(m_pcNameList, "Available Missions: ");
  if (m_pcDataHdlr && m_pcDataHdlr->m_bOpen) {
    for (WORD i = 0u; i < m_pcDataHdlr->m_wEntries; i++) {
      SDataEntry sEntry;
      if (m_pcDataHdlr->GetEntryInfo(i, &sEntry)) {
        strcat(m_pcNameList, " \"");
        strcat(m_pcNameList, sEntry.m_acName);
        strcat(m_pcNameList, "\"");
      }
    }
  } else
    strcat(m_pcNameList, "none.");
  return m_pcNameList;
}
