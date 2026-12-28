// What an AI script does and when: actions, and the events that hold them
// (original directory: ..\..\Src\AoAAICode). The class names CActionEmit,
// CActionGuessTargetPosition, CActionIntercept, CActionAcquireHostile and
// CTimeEvent come from log texts.
#ifndef AIACTIONS_HPP
#define AIACTIONS_HPP

#include "ObjectAI.hpp"

// One action of an event (0x59E67C).
// VTABLE: AOA_2_8_0 0x59E67C
class CAIAction {
 public:
  CAIAction();  // 0x4E0D70
  virtual void DoAction(CObjectAI* pcObjAI) = 0;
  virtual ~CAIAction();  // 0x4E0DA0

  CAIAction* m_pcNext;  // +0x04
};

// Says something to other players (0x59E664).
// VTABLE: AOA_2_8_0 0x59E664
class CActionEmit : public CAIAction {
 public:
  // who hears it
  enum {
    EMIT_HOSTILE = 0x01,
    EMIT_FRIEND = 0x02,
    EMIT_UNFRIENDLY = 0x04,
    EMIT_ALLIED = 0x08,
    EMIT_NEUTRAL = 0x10,
    EMIT_TEAM = 0x20,
    EMIT_NOT_TEAM = 0x40,
    EMIT_ARENA = 0x80,
    EMIT_LAST_ATTACKED = 0x81,
  };

  CActionEmit();                              // 0x4E0580
  virtual void DoAction(CObjectAI* pcObjAI);  // 0x4E06B0
  virtual ~CActionEmit();                     // 0x4E05C0

  void SetStringToEmit(const char* pcStr);  // 0x4E0630

  char* m_pcString;  // +0x08
  int m_iEmitType;   // +0x0C
};

// Moves the aim off the target (0x59E66C).
// VTABLE: AOA_2_8_0 0x59E66C
class CActionGuessTargetPosition : public CAIAction {
 public:
  // what decides how far off the guess is: how well the target shows on the
  // scanner, or chance alone
  enum { MISS_BY_ECM = 0, MISS_BY_RANDOM = 1 };

  CActionGuessTargetPosition();               // 0x4E09C0
  virtual void DoAction(CObjectAI* pcObjAI);  // 0x4E09F0

  int m_iUnusedAccuracy;  // +0x08 percent, from the script
  int m_iMissBy;          // +0x0C MISS_BY_..
  float m_fLastAccuracy;  // +0x10 the AI's own at the last guess
};

// Flies to a point or to a named object (0x59E674).
// VTABLE: AOA_2_8_0 0x59E674
class CActionIntercept : public CAIAction {
 public:
  CActionIntercept();                         // 0x4E0C60
  virtual void DoAction(CObjectAI* pcObjAI);  // 0x4E0D00

  void SetWaypoint(const SAIWaypoint& rsWaypoint) { m_sWaypoint = rsWaypoint; }

  void SetTimes(float fSpeed, float fDelay, float fInterceptUnused) {
    m_fSpeed = fSpeed;
    // divided, although m_dwDelay is in ms: the original's mistake
    m_dwDelay = (DWORD)(fDelay / MS_PER_SECOND_F);
    m_fInterceptUnused = fInterceptUnused;
  }

  float m_fSpeed;            // +0x08
  DWORD m_dwDelay;           // +0x0C ms to wait there
  float m_fInterceptUnused;  // +0x10
  SAIWaypoint m_sWaypoint;   // +0x14
};

// Targets the nearest ship of another team (0x59E6B0).
// VTABLE: AOA_2_8_0 0x59E6B0
class CActionAcquireHostile : public CAIAction {
 public:
  CActionAcquireHostile() {}
  virtual void DoAction(CObjectAI* pcObjAI);  // 0x4E0300

  float m_fRangeSq;  // +0x08 compared with squares of distances
};

// Something that can happen, with what to do then (0x59E684).
// VTABLE: AOA_2_8_0 0x59E684
class CAIEvent {
 public:
  CAIEvent(int iType);  // 0x4E0DB0
  // true once it is over
  virtual bool PerformActions(struct SAIEvent* psEvent, CObjectAI* pcObjAI) {
    return true;
  }  // 0x4E0DD0
  virtual ~CAIEvent();  // 0x4E0E30

  void AddAction(CAIAction* pcAction);  // 0x4E0E70

  CAIEvent* m_pcNext;      // +0x04
  CAIAction* m_pcActions;  // +0x08
  int m_iType;             // +0x0C
};

// Happens at a time, once or every so often (0x59E6BC).
// VTABLE: AOA_2_8_0 0x59E6BC
class CTimeEvent : public CAIEvent {
 public:
  CTimeEvent();  // 0x4E3C60
  virtual bool PerformActions(struct SAIEvent* psEvent,
                              CObjectAI* pcObjAI);  // 0x4E3D20
  virtual ~CTimeEvent();                            // 0x4E3CB0

  void SetTime(int iHours, int iMinutes, int iSeconds,
               bool bMission);  // 0x4E3CC0

  DWORD m_dwTime;    // +0x10
  DWORD m_dwRepeat;  // +0x14 0: once
  bool m_bMission;   // +0x18 counted from the mission's start
  bool m_bDone;      // +0x19
};

#endif
