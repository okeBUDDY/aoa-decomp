#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
// AoAClientCode\AoA_TgtWinMgr.cpp: keeps the target windows and the brackets
// around their targets up to date.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoA_TgtWinMgr.hpp"
#include "Dx7Api.hpp"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "TgtBracketKinds.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x41DFF0
// ??0CAoATgtWinMgr@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x41E130
// ??_GCAoATgtWinMgr@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x41E150
// ??_GCTgtBracketRing@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x41E170
// ??1CTgtBracketRing@@UAE@XZ
CAoATgtWinMgr::CAoATgtWinMgr() {
  m_pcGfx = NULL;
  m_pcSelfRef = NULL;
  m_pcWorld = NULL;
  m_pcTgtInfoRef = NULL;
  m_cTgtWinArray.SetGrowBy(1u);
  m_cTgtBktArray.SetGrowBy(1u);
  m_cTgtBktArray.SetSize(ceNumBrackets);
  m_cTgtBktArray[0u] = new CTgtBracketRing;
  m_cTgtBktArray[1u] = new CTgtBracketSquare;
  m_cTgtBktArray[2u] = new CTgtBracketArrow;
}

// FUNCTION: AOA_2_8_0 0x41E180
// ??1CAoATgtWinMgr@@UAE@XZ
CAoATgtWinMgr::~CAoATgtWinMgr() {
  for (unsigned int i = 0u; i < m_cTgtBktArray.GetCount(); i++) {
    SAFE_DELETE(m_cTgtBktArray[i]);
  }
  DeleteWins();
}

// FUNCTION: AOA_2_8_0 0x41E260
// ?Init@CAoATgtWinMgr@@QAEXIPAVCAOAWorld@@PAVCAOATarget@@@Z
void CAoATgtWinMgr::Init(unsigned int uCount, CAOAWorld* pcWorld,
                         CAOATarget* pcTgtInfo) {
#line 45
  AOA_ASSERT(pcWorld);
  m_pcWorld = pcWorld;
  m_pcSelfRef = m_pcWorld->GetSelf();
  AOA_ASSERT(m_pcSelfRef);
  AOA_ASSERT(pcTgtInfo);
  SetTargets(pcWorld->m_pcTargets);
  for (unsigned int j = 0u; j < m_cTgtWinArray.GetCount(); j++) {
    SAFE_DELETE(m_cTgtWinArray[j]);
  }
#line 58
  AOA_ASSERT(uCount == m_cTgtBktArray.GetCount());
  m_cTgtWinArray.SetSize(uCount);
  CStr cName((unsigned int)NAME_LEN);
  for (unsigned int i = 0u; i < uCount; i++) {
    cName.Format("TgtWin%d", i);
    m_cTgtWinArray[i] = new CAoATgtWin;
    m_cTgtWinArray[i]->SetText(cName);
    m_cTgtWinArray[i]->SetIndex(i);
    Add(m_cTgtWinArray[i], true);
    m_cTgtBktArray[i]->SetSelf(m_pcSelfRef->GetGfxObj());
  }
}

// FUNCTION: AOA_2_8_0 0x41E480
// ?SetGfxEngine@CAoATgtWinMgr@@UAEXPAX@Z
void CAoATgtWinMgr::SetGfxEngine(void* pcGfxEngine) {
  CAOAGfx* pcGfx = (CAOAGfx*)pcGfxEngine;
#line 76
  AOA_ASSERT(pcGfx);
  AOA_ASSERT(pcGfx->IsActive());
  if (pcGfx != m_pcGfx) {
    m_pcGfx = pcGfx;
    CGfxWinMgr::SetGfxEngine(pcGfx);
    for (unsigned int i = 0u; i < m_cTgtBktArray.GetCount(); i++)
      m_cTgtBktArray[i]->SetGfx(pcGfx);
  }
}

// FUNCTION: AOA_2_8_0 0x41E520
// ?Draw@CAoATgtWinMgr@@UAEXK@Z
void CAoATgtWinMgr::Draw(unsigned long pcSurface) {
  int iCount = m_cTgtBktArray.GetCount();
  for (int i = 0; i < iCount; i++) {
    CGameShip* pcTarget = m_cTgtWinArray[i]->m_pcTarget;
    if (pcTarget) {
      DWORD dwNetId = pcTarget->m_dwNetId;
      int iIndex = (char)m_pcTgtInfoRef->FindWindow(dwNetId);
      m_cTgtWinArray[i]->SetBracket(m_cTgtBktArray[iIndex]);
    } else
      m_cTgtWinArray[i]->SetBracket(NULL);
  }
  m_pcTgtInfoRef->GetFocusShip();
#line 120
  AOA_ASSERT(pcSurface);
  CGfxWinMgr::Draw(pcSurface);
}

// FUNCTION: AOA_2_8_0 0x41E5B0
// ?GetFocusedWin@CAoATgtWinMgr@@QAEIXZ
unsigned int CAoATgtWinMgr::GetFocusedWin() {
  for (unsigned int i = 0u; i < m_cTgtWinArray.GetCount(); i++)
    if (m_cTgtWinArray[i]->m_bFocused) return i;
  if (m_cTgtWinArray[0u]->m_bVisible) m_cTgtWinArray[0u]->Focus();
  return 0u;
}

// FUNCTION: AOA_2_8_0 0x41E5F0
// ?Refresh@CAoATgtWinMgr@@QAEXPAVCGameShip@@@Z
void CAoATgtWinMgr::Refresh(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cTgtWinArray.GetCount(); i++)
    if (m_cTgtWinArray[i]->m_pcTarget == pcShip)
      m_cTgtWinArray[i]->SetTarget(pcShip, m_cTgtWinArray[i]->m_bFocused);
}

// FUNCTION: AOA_2_8_0 0x41E630
// ?Drop@CAoATgtWinMgr@@QAEXPAVCGameShip@@@Z
void CAoATgtWinMgr::Drop(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cTgtWinArray.GetCount(); i++)
    if (m_cTgtWinArray[i]->m_pcTarget == pcShip)
      m_cTgtWinArray[i]->SetTarget(NULL, false);
}

// FUNCTION: AOA_2_8_0 0x41E670
// ?ToggleWindows@CAoATgtWinMgr@@QAEXXZ
void CAoATgtWinMgr::ToggleWindows() {
  bool bShown = false;
  for (unsigned int i = 0u; i < m_cTgtWinArray.GetCount(); i++)
    if (m_cTgtWinArray[i]->m_bVisible) bShown = true;
  if (bShown) {
    SaveState();
    HideAll();
  } else
    RestoreState();
}

// Gives each target window its ship and lock and its bracket the ship's object,
// color and name. Of windows with the same target only one keeps its bracket.
// FUNCTION: AOA_2_8_0 0x41E6B0
// ?Update@CAoATgtWinMgr@@QAEXXZ
void CAoATgtWinMgr::Update() {
  if (!m_pcGfx || !m_pcGfx->IsActive()) return;
#line 194
  AOA_ASSERT(m_pcTgtInfoRef);
  AOA_ASSERT(m_pcSelfRef);
  BYTE ucWindow;
  int i;
  for (ucWindow = 0u, i = 0; ucWindow < ceNumBrackets; ucWindow++, i++) {
    m_cTgtBktArray[i]->SetSelf(m_pcSelfRef->GetGfxObj());
    CGameShip* pcShip =
        m_pcWorld->FindShipByNetId(m_pcTgtInfoRef->m_pdwWindowTarget[i]);
    bool bShared = false;  // another window's bracket is on the target
    bool bCurrent = (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
    if (bCurrent && !m_cTgtWinArray[i]->m_bVisible && m_pcFocus)
      m_pcFocus->Unfocus(true);
    m_cTgtWinArray[i]->SetTarget(pcShip, bCurrent);
    m_cTgtWinArray[i]->SetLockPercent((int)m_pcTgtInfoRef->GetPercentLock(i));
    if (pcShip) {
      if (pcShip->m_bActive) {
        CGfxObj* pcGfxObj = pcShip->GetGfxObj();
        for (int j = 0; j < ceNumBrackets; j++)
          if (j != i && pcGfxObj == m_cTgtBktArray[j]->m_pcTarget)
            bShared = true;
        if (!bShared) {
          m_cTgtBktArray[i]->SetTarget(pcGfxObj);
          m_cTgtBktArray[i]->SetTeamColor(
              &g_cDispMgr.m_cInfos[pcShip->m_iDisposition]
                   .m_asColors[DISPCOLOR_PLAIN]
                   .m_sColor);
          m_cTgtBktArray[i]->SetName(pcShip->m_szName);
          m_cTgtBktArray[i]->m_bSelected =
              (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
          UINT uSpeed = m_pcSelfRef->GetSceneObj()->UpdateMuzzleSpeed();
          m_cTgtBktArray[i]->m_fMuzzleSpeed = (float)uSpeed;
          DWORD dwAttacker = pcShip->m_dwLastAttacker;
          if (dwAttacker) {
            bool bSelf = dwAttacker == m_pcSelfRef->m_dwNetId;
            CGfxTgtBracket* pcBracket = m_cTgtBktArray[i];
            pcBracket->m_bAttacker = true;
            pcBracket->m_bAttackerSelf = pcBracket->m_bAttackerSelf || bSelf;
          }
        }
      }
    }
    if (!pcShip || bShared) {
      m_cTgtBktArray[i]->SetTarget(NULL);
      m_cTgtBktArray[i]->m_bSelected =
          (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
    }
  }
}
