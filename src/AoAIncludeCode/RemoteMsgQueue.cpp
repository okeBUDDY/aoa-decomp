// Original: D:\dv\aoa\src\AoAIncludeCode\RemoteMsgQueue.cpp (name guessed from
// its log messages and its place in the exe)

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "ClientComm.h"

// Drops all messages; how many there will be is not known then.
inline void CRemoteMsgQueue::Clear() {
  g_cLog.Printf("CRemoteMsgQueue::Clear");
  m_cMessages.RemoveAll();
  m_dwTotal = (DWORD)-1;
}

// FUNCTION: AOA_2_8_0 0x4C2F10
// ??0CRemoteMsgQueue@@QAE@XZ
CRemoteMsgQueue::CRemoteMsgQueue() { Clear(); }

// FUNCTION: AOA_2_8_0 0x4C2FB0
// ??1CRemoteMsgQueue@@QAE@XZ
CRemoteMsgQueue::~CRemoteMsgQueue() { Clear(); }

// FUNCTION: AOA_2_8_0 0x4C3070
// ?GetMessageA@CRemoteMsgQueue@@QAE?AVCStr@@H@Z
CStr CRemoteMsgQueue::GetMessage(int iIndex) {
  CStr cText;
  if (iIndex < (int)m_cMessages.m_uCount) {
    cText = m_cMessages.m_pacList[iIndex];
    g_cLog.Printf("CRemoteMsgQueue::GetMessage Getting %d:[%s]", iIndex,
                  cText.Str());
  } else {
    cText.Format("CRemoteMsgQueue::GetMessage [%d] was out of range[%d]",
                 iIndex, m_cMessages.m_uCount);
    g_cLog.Printf(cText.Str());
  }
  return cText;
}

// FUNCTION: AOA_2_8_0 0x4C3170
// ?SetMessageHasArrived@CRemoteMsgQueue@@QAEXVCStr@@@Z
void CRemoteMsgQueue::SetMessageHasArrived(CStr cText) {
  g_cLog.Printf("CRemoteMsgQueue::SetMessageHasArrived adding[%s]",
                cText.Str());
  m_cMessages.Add(1u, &cText);
}
