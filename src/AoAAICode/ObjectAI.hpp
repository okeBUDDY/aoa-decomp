// What flies a ship, a missile or a turret by a script
// (original directory: ..\..\Src\AoAAICode). The class names CObjectAI and
// CMissileAI come from log texts, which also call the first CPlayerAI.
#ifndef OBJECTAI_HPP
#define OBJECTAI_HPP

#include "../AoAClientCode/AoAGame.h"
#include "../UtilCode/LifeLinker.hpp"
#include "../AoADBaseCode/AoA_ShipSystem.hpp"
#include "AutoPilot.hpp"

class CAIScript;
class CShotPredictor;
class CGfxItemBase;
struct SAlliesTick;

// The PARAMS block of a script (0x48 bytes). Member names after the
// keywords; placeholder struct name.
struct SAIParams
{
    SAIParams() { Clear(); }
    void Clear()
    {
        m_cInitialMode = 0;
        m_fMaxAcquireRange2 = 15000.0f * 15000.0f;
        m_iAttackThreat = 76;
        m_fPredictorHighThreat = 0.02f;
        m_fPredictorOpenFire = 0.2f;
        m_iMsToDodge = 3000;
        m_iMsToNextJink = 750;
        m_iMsToReturnFire = 3000;
        m_iDodgeProximity = 3000;
        m_iMsToReacquire = 1000;
        m_fWaypointSpeed = 4000.0f;
        m_fTargetSpeed = 1000.0f;
        memset(m_adwUnk30, 0, sizeof(m_adwUnk30));
    }
    void Reset();                       // 0x4e5260 the same out of line

    char  m_cInitialMode;               // +0x00 INITIALMODE
    float m_fMaxAcquireRange2;          // +0x04 MAXAQUIRERANGE (squared)
    int   m_iAttackThreat;              // +0x08 ATTACKIFTHREATLEVELISLESSTHAN
    float m_fPredictorHighThreat;       // +0x0c PREDICTORSITEDISTTOHIGHTHREAT
    float m_fPredictorOpenFire;         // +0x10 PREDICTORSITEDISTANCETOOPENFIRE
    int   m_iMsToDodge;                 // +0x14 MILLISECONDSTODODGE
    int   m_iMsToNextJink;              // +0x18 MILLISECONDSTONEXTJINK
    int   m_iMsToReturnFire;            // +0x1c MILLISECONDSTORETURNFIRE
    int   m_iDodgeProximity;            // +0x20 PROXIMITYTOTARGETBEFOREDODGING
    int   m_iMsToReacquire;             // +0x24 MILLISECONDSTOREAQUIRE
    float m_fWaypointSpeed;             // +0x28 SPEEDTOAPPROACHWAYPOINTS
    float m_fTargetSpeed;               // +0x2c SPEEDTOAPPROACHTARGETS
    DWORD m_adwUnk30[6];                // +0x30
};

// A named point of a script.
struct SAIWaypoint
{
    float     m_fX;                     // +0x00
    float     m_fY;
    float     m_fZ;
    CStr      m_cName;                  // +0x0c
};

// A point that moves.
struct SAimPoint
{
    D3DVECTOR m_vPos;                   // +0x00
    D3DVECTOR m_vVelocity;              // +0x0c
};

// Picks targets (TargetingAI.cpp, 0x174 bytes). Placeholder.
class CTargetingAI : public CLifeLinker
{
public:
    CTargetingAI();                             // 0x4e7210
    virtual ~CTargetingAI();                    // 0x4e7680

    void SetGfxObj(CGameShipLabel* pcGfx);      // 0x4e7860 links the ship's graphics object (placeholder name)
    void SetUnk4e7a60(DWORD dwArg);             // 0x4e7a60
    void AddTeam(DWORD dwTeam);                 // 0x4e7a70 (placeholder name)
    void RemoveTeam(DWORD dwTeam);              // 0x4e7ba0 (placeholder name)
    void Update(DWORD dwNow);                   // 0x4e7ea0 (placeholder name)

    BYTE m_abUnk01c[0x174 - sizeof(CLifeLinker)];
};

// The graphics object that shows a system (the name is from log texts).
inline CGameShipLabel* GetGfxLink(CShipSystem* pcSystem)
{
    return (CGameShipLabel*)pcSystem->GetLinkByData(0x51870005);
}

class CObjectAI                                 // 0x2b8 bytes, 0x59e714
{
public:
    // m_sParams.m_cInitialMode, what DoTick does
    enum { MODE_IDLE = 0, MODE_WAYPOINT = 4, MODE_INTERCEPT = 6, MODE_WAIT = 7 };

    CObjectAI();                                // 0x4e52c0
    virtual ~CObjectAI();                       // slot 0, 0x4e5520
    virtual void DoTick();                      // slot 1, 0x4e5600
    virtual int GetKind() { return 0; }         // slot 2, 2 for a missile
    virtual void SetObject(CGameShip* pcShip);  // slot 3, 0x4e59e0
    virtual void SetTarget(CGameShip* pcTarget) { m_pcTarget = pcTarget; }  // slot 4
    virtual bool ProcessEvent(SAlliesTick* psEvent);    // slot 5, 0x4e6060
    // one for each mode (placeholder names)
    virtual void TickMode1() {}                 // slot 6
    virtual void TickMode3() {}                 // slot 7
    virtual void TickIdle() {}                  // slot 8
    virtual void TickMode2() {}                 // slot 9
    virtual void TickMode5() {}                 // slot 10
    virtual void TickWaypoint();                // slot 11, 0x4e6080
    virtual void TickIntercept();               // slot 12, 0x4e61a0
    virtual void TickWait();                    // slot 13, 0x4e6220
    virtual bool UpdateTeam();                  // slot 14, 0x4e59f0

    void InitInterceptAI(CGameShip* pcTarget);  // 0x4e57b0
    // log text: "CObjectAI::InitInterceptAI"
    void InitInterceptAI(float fSpeed, DWORD dwDelay, float fUnk298, const SAIWaypoint* psWaypoint);    // 0x4e5830
    CTargetingAI* Start();                      // 0x4e5950
    void SetGuess(float fX, float fY, float fZ);    // 0x4e5a40
    void SetName(const char* pcName);           // 0x4e5a70
    // -100 to 100: how much pcShip is a danger (placeholder name)
    int GetThreat(CGameShip* pcShip);           // 0x4e5aa0
    void TurnTo(const SAimPoint* psPoint, float fRate, float fSpeed);  // 0x4e5b60 (placeholder name)
    // log text: "::AquireHostileTarget"
    CGameShip* AquireHostileTarget();           // 0x4e5e40
    float GetPredictorAngleCos(CGameShip* pcShip);  // 0x4e6280
    // log text: "CObjectAI::GetPredictorAngleCos"
    float GetPredictorAngleCos(CGfxItemBase* pcSelf, CGfxItemBase* pcTgt);  // 0x4e62d0

    // how straight pcShip aims at this one
    float GetAimAtMeCos(CGameShip* pcShip)
    {
        if (!m_pcShip->m_pLabel)
            return 0.0f;
        if (!pcShip->m_pLabel)
            return 0.0f;
        return GetPredictorAngleCos((CGfxItemBase*)pcShip->m_pLabel, (CGfxItemBase*)m_pcShip->m_pLabel);
    }
    void DeletePilot()
    {
        if (m_pcPilot)
        {
            delete m_pcPilot;
            m_pcPilot = NULL;
        }
    }

    float GetAccuracy() const { return m_fAccuracy; }

    CObjectAI*      m_pcNext;                   // +0x004
    int             m_iUnk08;                   // +0x008
    bool            m_bOnTarget;                // +0x00c (placeholder name)
    CAIScript*      m_pcScript;                 // +0x010
    SAIParams       m_sParams;                  // +0x014
    CGameShip*      m_pcShip;                   // +0x05c
    CShipSystem*    m_pcSystem;                 // +0x060 the system it controls, NULL for the ship
    float           m_fUnk64;                   // +0x064
    int             m_iTargetDist;              // +0x068
    DWORD           m_dwUnk6c;                  // +0x06c
    DWORD           m_dwUnk70;                  // +0x070
    DWORD           m_dwUnk74;                  // +0x074
    CTargetingAI*   m_pcTargeting;              // +0x078
    CAutoPilot*     m_pcPilot;                  // +0x07c
    CGameShip*      m_pcTarget;                 // +0x080
    float           m_fECMRatio;                // +0x084 (placeholder name)
    float           m_fAccuracy;                // +0x088 0 to m_fMaxAccuracy (placeholder name)
    float           m_fUnk8c;                   // +0x08c
    float           m_fMaxAccuracy;             // +0x090 for a missile: from the server's message
    DWORD           m_dwUnk94;                  // +0x094
    float           m_fScanWeight;              // +0x098 (placeholder name)
    float           m_fFastSpeed;               // +0x09c (placeholder name)
    float           m_fFastFactor;              // +0x0a0 (placeholder name)
    D3DVECTOR       m_vUnka4;                   // +0x0a4
    float           m_fUnkb0;                   // +0x0b0
    D3DVECTOR       m_vWaypoint;                // +0x0b4
    float           m_fUnkc0;                   // +0x0c0
    float           m_fWaypointRange;           // +0x0c4 DISTANCETOWAYPOINTENGINEHAPPY
    D3DVECTOR       m_vGuess;                   // +0x0c8 off the target's position
    DWORD           m_dwUnkd4;                  // +0x0d4
    DWORD           m_dwUnkd8;                  // +0x0d8
    bool            m_bRemove;                  // +0x0dc
    bool            m_bUnkdd;                   // +0x0dd
    SShipState      m_sState;                   // +0x0e0
    char            m_szName[0x40];             // +0x248
    bool            m_bUnk288;                  // +0x288
    bool            m_bUnk289;                  // +0x289
    CShotPredictor* m_pcPredictor;              // +0x28c
    DWORD           m_dwWaitTime;               // +0x290
    DWORD           m_dwWait;                   // +0x294 ms
    float           m_fUnk298;                  // +0x298
    SAIWaypoint     m_sIntercept;               // +0x29c
    DWORD           m_dwTeam;                   // +0x2b4
};

// Flies a missile that keeps going straight; its constructor is 0x568560. Placeholder.
class CDumbMissileAI : public CObjectAI         // 0x2c8 bytes
{
public:
    CDumbMissileAI();                           // 0x568560
    void Launch(CGameShip* pcMissile, CGameShip* pcTarget);     // 0x5685e0

    BYTE m_abUnk2b8[0x10];
};

// Flies a missile after its target (0x59e6d0; D:\dv\aoa\Src\AoAAICode\Missile_AI.cpp).
class CMissileAI : public CObjectAI             // 0x37c bytes
{
public:
    CMissileAI();                               // 0x4e4d40
    virtual ~CMissileAI();                      // 0x4e4e40
    virtual void DoTick();                      // 0x4e4eb0
    virtual int GetKind() { return 2; }         // 0x4e4de0

    void Launch(DWORD dwSystemId);              // 0x4e5110 (placeholder name)

    float      m_fThrottleRate;                 // +0x2b8 the missile's own rates when it was new, -1: not yet known
    float      m_fTurnUnk;                      // +0x2bc
    float      m_fTurnRate;                     // +0x2c0
    DWORD      m_dwSystemId;                    // +0x2c4 the system of the target that it flies to
    int        m_iGfxItemId;                    // +0x2c8 of the object that shows it
    CAutoPilot m_cPilot;                        // +0x2cc
};

class CTurretAI : public CObjectAI              // 0x2e8 bytes
{
public:
    CTurretAI();                                // 0x4e9410

    BYTE m_abUnk2b8[0x30];
};

#endif
