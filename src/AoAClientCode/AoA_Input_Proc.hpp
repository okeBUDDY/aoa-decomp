// The flight controls: what the keys do while the scene shows the arena
// (AoA_Input_Proc.cpp).
#ifndef AOA_INPUT_PROC_HPP
#define AOA_INPUT_PROC_HPP

#include "KeyNotify.hpp"

// What the joystick does (g_iJoyMode)
#define JOYMODE_TURN 0  // turns the ship
#define JOYMODE_SKEW 1  // moves it aside, while ACTION_JOYSTICK_SKEW is held

// VTABLE: AOA_2_8_0 0x5953FC
class CInputProc : public IKeyNotify {
 public:
  CInputProc();                               // 0x444080
  virtual void OnKeyDown(CKeyInfo* pcKey);    // 0x444D40
  virtual void OnKeyUp(CKeyInfo* pcKey);      // 0x444A00
  void AddKeys(class CKeyMgr* pcKeyMgr);      // 0x4440A0 the default keys
  void SetNotifies(class CKeyMgr* pcKeyMgr);  // 0x444690
  void SetMenuShown(bool bShown) { m_bMenuShown = bShown; }

  int m_iUnused;      // -1
  bool m_bMenuShown;  // +0x08 the options menu covers the view (set each frame)
  BYTE m_abPad09[3];
  // the round parts of the radar's picture (CRadarDisplay)
  short m_sFrontRadius;  // +0x0C
  short m_sRingWidth;
  short m_sSideRadius;  // +0x10
  short m_sFrontX;      // +0x12
  short m_sFrontY;      // +0x14
  short m_sSideX;       // +0x16
  short m_sSideY;       // +0x18
};

#if AOA_VERSION >= AOA_2_9_2
void SetTargetDisposition(int iDisposition);
#endif

#endif
