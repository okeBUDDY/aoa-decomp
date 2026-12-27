// One AI script (0x4E1520-0x4E191F, original directory
// D:\dv\aoa\src\AoAAICode). The handler's functions sit in another file:
// they call even the smallest of these without expanding them.
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "AIScript.hpp"

void StrUpper(char* pcStr);  // 0x56D610

// FUNCTION: AOA_2_8_0 0x4E1520
// ??0CAIScript@@QAE@XZ
CAIScript::CAIScript() {
  m_pcEvents = NULL;
  m_psElements = NULL;
  m_psWaypoints = NULL;
  m_pcAI = NULL;
  strcpy(m_szTerrain, "~");
}

// FUNCTION: AOA_2_8_0 0x4E1560
// ??1CAIScript@@QAE@XZ
CAIScript::~CAIScript() {
  while (m_pcEvents) {
    CAIEvent* pcNext = m_pcEvents->m_pcNext;
    SAFE_DELETE(m_pcEvents);
    m_pcEvents = pcNext;
  }
  while (m_psElements) {
    SScriptElement* psNext = m_psElements->m_psNext;
    delete m_psElements;
    m_psElements = psNext;
  }
  while (m_psWaypoints) {
    SScriptWaypoint* psNext = m_psWaypoints->m_psNext;
    delete m_psWaypoints;
    m_psWaypoints = psNext;
  }
}

// FUNCTION: AOA_2_8_0 0x4E15F0
// ?ProcessEvent@CAIScript@@QAE_NPAUSAIEvent@@@Z
bool CAIScript::ProcessEvent(SAIEvent* psEvent) {
  bool bDone = true;
  for (CAIEvent* pcEvent = m_pcEvents; pcEvent; pcEvent = pcEvent->m_pcNext) {
    if (!pcEvent->PerformActions(psEvent, m_pcAI)) bDone = false;
  }
  return bDone;
}

// FUNCTION: AOA_2_8_0 0x4E1630
// ?SetTerrain@CAIScript@@QAEXPBD@Z
void CAIScript::SetTerrain(const char* pcName) { strcpy(m_szTerrain, pcName); }

// FUNCTION: AOA_2_8_0 0x4E1660
// ?AddTimeEvent@CAIScript@@QAEPAVCTimeEvent@@XZ
CTimeEvent* CAIScript::AddTimeEvent() {
  CTimeEvent* pcEvent = new CTimeEvent;
  pcEvent->m_pcNext = m_pcEvents;
  m_pcEvents = pcEvent;
  return pcEvent;
}

// FUNCTION: AOA_2_8_0 0x4E16C0
// ?AddElement@CAIScript@@QAEPAUSScriptElement@@XZ
SScriptElement* CAIScript::AddElement() {
  g_cLog.Printf("Adding subelement");
  SScriptElement* psElement = new SScriptElement;
  psElement->m_psNext = m_psElements;
  m_psElements = psElement;
  return psElement;
}

// FUNCTION: AOA_2_8_0 0x4E1730
// ?AddWaypoint@CAIScript@@QAEPAUSScriptWaypoint@@XZ
SScriptWaypoint* CAIScript::AddWaypoint() {
  SScriptWaypoint* psWaypoint = new SScriptWaypoint;
  psWaypoint->m_psNext = m_psWaypoints;
  m_psWaypoints = psWaypoint;
  return psWaypoint;
}

// FUNCTION: AOA_2_8_0 0x4E1770
// ?FindWaypoint@CAIScript@@QAEPAUSScriptWaypoint@@PBD@Z
SScriptWaypoint* CAIScript::FindWaypoint(const char* pcName) {
  for (SScriptWaypoint* psWaypoint = m_psWaypoints; psWaypoint;
       psWaypoint = psWaypoint->m_psNext) {
    if (psWaypoint->m_cName.Compare(pcName, false)) return psWaypoint;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4E17B0
// ?FindElement@CAIScript@@QAEPAUSScriptElement@@PBD@Z
SScriptElement* CAIScript::FindElement(const char* pcName) {
  char szName[OBJECT_NAME_LEN];
  char szElement[OBJECT_NAME_LEN];

  strcpy(szName, pcName);
  StrUpper(szName);
  for (SScriptElement* psElement = m_psElements; psElement;
       psElement = psElement->m_psNext) {
    strcpy(szElement, psElement->m_szName);
    StrUpper(szElement);
    if (strcmp(szName, szElement) == 0) return psElement;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4E1890
// ?Subscribe@CAIScript@@QAEXPAVCAIScriptHdlr@@PAVCObjectAI@@@Z
void CAIScript::Subscribe(CAIScriptHdlr* pcHdlr, CObjectAI* pcAI) {
  for (CAIEvent* pcEvent = m_pcEvents; pcEvent; pcEvent = pcEvent->m_pcNext)
    pcHdlr->Subscribe(pcAI, pcEvent->m_iType);
}

// FUNCTION: AOA_2_8_0 0x4E18C0
// ?RemoveEvent@CAIScript@@QAEXPAVCAIEvent@@@Z
void CAIScript::RemoveEvent(CAIEvent* pcEvent) {
  if (!pcEvent) return;
  CAIEvent* pcPrev = NULL;
  CAIEvent* pcCur = m_pcEvents;
  while (pcCur) {
    if (pcCur == pcEvent) {
      if (pcPrev)
        pcPrev->m_pcNext = pcCur->m_pcNext;
      else
        m_pcEvents = pcCur->m_pcNext;
      delete pcCur;
      return;
    }
    pcPrev = pcCur;
    pcCur = pcCur->m_pcNext;
  }
}

// Inline, since the linker joined it with another inline destructor, and
// written here, since the exe has it behind the file's own functions.
// FUNCTION: AOA_2_8_0 0x4E1910
// ??1SScriptWaypoint@@QAE@XZ
inline SScriptWaypoint::~SScriptWaypoint() {}
