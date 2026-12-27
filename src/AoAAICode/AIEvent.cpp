// The bases of the script's actions and events (0x4E0D70-0x4E0E7F, original
// directory D:\dv\aoa\src\AoAAICode). A file of its own: the derived classes
// call these constructors and destructors without expanding them.
#include "AIActions.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4E0D70
// ??0CAIAction@@QAE@XZ
CAIAction::CAIAction() { m_pcNext = NULL; }

// FUNCTION: AOA_2_8_0 0x4E0DA0
// ??1CAIAction@@UAE@XZ
CAIAction::~CAIAction() {}

// FUNCTION: AOA_2_8_0 0x4E0DB0
// ??0CAIEvent@@QAE@H@Z
CAIEvent::CAIEvent(int iType) {
  m_pcActions = NULL;
  m_pcNext = NULL;
  m_iType = iType;
}

// FUNCTION: AOA_2_8_0 0x4E0DD0
// ?PerformActions@CAIEvent@@UAE_NPAUSAIEvent@@PAVCObjectAI@@@Z
// FUNCTION: AOA_2_8_0 0x4E0E30
// ??1CAIEvent@@UAE@XZ
CAIEvent::~CAIEvent() {
  while (m_pcActions) {
    CAIAction* pcNext = m_pcActions->m_pcNext;
    SAFE_DELETE(m_pcActions);
    m_pcActions = pcNext;
  }
}

// FUNCTION: AOA_2_8_0 0x4E0E70
// ?AddAction@CAIEvent@@QAEXPAVCAIAction@@@Z
void CAIEvent::AddAction(CAIAction* pcAction) {
  pcAction->m_pcNext = m_pcActions;
  m_pcActions = pcAction;
}

// Compiled from the headers.
// SYNTHETIC: AOA_2_8_0 0x4E0D80
// ??_GCAIAction@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4E0DE0
// ??_GCAIEvent@@UAEPAXI@Z
