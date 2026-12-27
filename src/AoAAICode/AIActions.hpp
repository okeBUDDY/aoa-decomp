// What an AI script does and when: actions, and the events that hold them
// (original directory: ..\..\Src\AoAAICode). The class names CActionEmit,
// CActionGuessTargetPosition, CActionIntercept, CActionAcquireHostile and
// CTimeEvent come from log texts; the rest are placeholders.
#ifndef AIACTIONS_HPP
#define AIACTIONS_HPP

#include "ObjectAI.hpp"

// One action of an event (0x59e67c).
// VTABLE: AOA_2_8_0 0x59e67c
class CAIAction
{
public:
    CAIAction();                            // 0x4e0d70
    virtual void DoAction(CObjectAI* pcObjAI) = 0;
    virtual ~CAIAction();                   // 0x4e0da0

    CAIAction* m_pcNext;                    // +0x04
};

// Says something to other players (0x59e664).
// VTABLE: AOA_2_8_0 0x59e664
class CActionEmit : public CAIAction
{
public:
    // who hears it
    enum
    {
        EMIT_HOSTILE       = 0x01,
        EMIT_FRIEND        = 0x02,
        EMIT_UNFRIENDLY    = 0x04,
        EMIT_ALLIED        = 0x08,
        EMIT_NEUTRAL       = 0x10,
        EMIT_TEAM          = 0x20,
        EMIT_NOT_TEAM      = 0x40,
        EMIT_ARENA         = 0x80,
        EMIT_LAST_ATTACKED = 0x81,
    };

    CActionEmit();                          // 0x4e0580
    virtual void DoAction(CObjectAI* pcObjAI);  // 0x4e06b0
    virtual ~CActionEmit();                 // 0x4e05c0

    void SetStringToEmit(const char* pcStr);    // 0x4e0630

    char* m_pcString;                       // +0x08
    int   m_iEmitType;                      // +0x0c
};

// Moves the aim off the target (0x59e66c).
// VTABLE: AOA_2_8_0 0x59e66c
class CActionGuessTargetPosition : public CAIAction
{
public:
    enum { ACCURACY_ECM = 0, ACCURACY_RANDOM = 1 };

    CActionGuessTargetPosition();           // 0x4e09c0
    virtual void DoAction(CObjectAI* pcObjAI);  // 0x4e09f0

    int   m_iTarget;                        // +0x08
    int   m_iAccuracy;                      // +0x0c
    float m_fLastAccuracy;                  // +0x10 the AI's own at the last guess
};

// Flies to a point or to a named object (0x59e674).
// VTABLE: AOA_2_8_0 0x59e674
class CActionIntercept : public CAIAction
{
public:
    CActionIntercept();                     // 0x4e0c60
    virtual void DoAction(CObjectAI* pcObjAI);  // 0x4e0d00

    void SetWaypoint(const SAIWaypoint& rsWaypoint) { m_sWaypoint = rsWaypoint; }

    void SetTimes(float fSpeed, float fDelay, float fUnk10)
    {
        m_fSpeed = fSpeed;
        m_dwDelay = (DWORD)(fDelay / 1000.0f);
        m_fUnk10 = fUnk10;
    }

    float       m_fSpeed;                   // +0x08
    DWORD       m_dwDelay;                  // +0x0c
    float       m_fUnk10;                   // +0x10
    SAIWaypoint m_sWaypoint;                // +0x14
};

// Targets the nearest ship of another team (0x59e6b0).
// VTABLE: AOA_2_8_0 0x59e6b0
class CActionAcquireHostile : public CAIAction
{
public:
    CActionAcquireHostile() {}
    virtual void DoAction(CObjectAI* pcObjAI);  // 0x4e0300

    float m_fRange2;                        // +0x08 squared
};

// Something that can happen, with what to do then (0x59e684).
// VTABLE: AOA_2_8_0 0x59e684
class CAIEvent
{
public:
    CAIEvent(int iType);                    // 0x4e0db0
    // true once it is over
    virtual bool PerformActions(struct SAlliesTick* psEvent, CObjectAI* pcObjAI) { return true; }   // 0x4e0dd0
    virtual ~CAIEvent();                    // 0x4e0e30

    void AddAction(CAIAction* pcAction);    // 0x4e0e70

    CAIEvent*  m_pcNext;                    // +0x04
    CAIAction* m_pcActions;                 // +0x08
    int        m_iType;                     // +0x0c
};

// Happens at a time, once or every so often (0x59e6bc).
// VTABLE: AOA_2_8_0 0x59e6bc
class CTimeEvent : public CAIEvent
{
public:
    CTimeEvent();                           // 0x4e3c60
    virtual bool PerformActions(struct SAlliesTick* psEvent, CObjectAI* pcObjAI);   // 0x4e3d20
    virtual ~CTimeEvent();                  // 0x4e3cb0

    void SetTime(int iHours, int iMinutes, int iSeconds, bool bMission);    // 0x4e3cc0

    DWORD m_dwTime;                         // +0x10
    DWORD m_dwRepeat;                       // +0x14 0: once
    bool  m_bMission;                       // +0x18 counted from the mission's start
    bool  m_bDone;                          // +0x19
};

#endif
