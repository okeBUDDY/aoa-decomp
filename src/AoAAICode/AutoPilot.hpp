// Steers a ship or missile towards another one or a point (0x4e3de0-0x4e4d34),
// and the turning arithmetic it uses (0x4e0e80-0x4e1520). Placeholder names;
// the original file names are unknown (directory ..\..\Src\AoAAICode).
#ifndef AUTOPILOT_HPP
#define AUTOPILOT_HPP

#include "VarArray.hpp"
#include "GfxVector.hpp"

class CGameShip;
class CGfxObj;
class CGfxTxtWin;

// How fast to turn to face a direction.
class CTurnMath
{
public:
    CTurnMath();                        // 0x4c49d0 (folded)

    // The turn rate, in radians, about the axis whose right angle is pvSide.
    float GetTurnRate(const D3DVECTOR* pvDir, const D3DVECTOR* pvAhead, const D3DVECTOR* pvSide,
                      float fRate, float fAccel, float fMaxRate);   // 0x4e0e80
    // Turns pcShip towards pvDir.
    void TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir);       // 0x4e1030
    // Turns a frame of a model (a turret) towards pvDir.
    void TurnFrame(CGfxObj* pcGfx, const CVector& rvMaxRates, const D3DVECTOR* pvDir,
                   CVector vVelocity);                              // 0x4e11a0

    float m_fAngle;                     // +0x00 still to turn, in radians
};

class CAutoPilot
{
public:
    CAutoPilot();                       // 0x4e3e90

    float GetDist() const { return m_fDist; }
    void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
    // the point to fly to, off the target (in its own axes)
    void SetOffset(float fX, float fY, float fZ)
    {
        m_vOffset.x = fX;
        m_vOffset.y = fY;
        m_vOffset.z = fZ;
    }
    void SetFromEdge(bool bOn) { m_bFromEdge = bOn; }
    void SetRange(float fRange);                      // 0x4e3f70
    void SetTarget(CGameShip* pcTarget);            // 0x4e3f80
    // turn the pilot on or off for pcShip
    void SetActive(bool bOn, CGameShip* pcShip);    // 0x4e3fd0
    void SetPos(float fX, float fY, float fZ);      // 0x4e4050 fly to a point
    bool HasArrived(float fRange);                  // 0x4e4100
    void Steer(CGfxObj* pcGfx, float fAccel, CGfxObj* pcTargetGfx);   // 0x4e4140
    void Update(CGameShip* pcShip);                 // 0x4e4bb0

    CGameShip*          m_pTarget;      // +0x00
    float               m_fRange;       // +0x04
    bool                m_bFromEdge;    // +0x08
    float               m_fDist;        // +0x0c
    float               m_fClosing;     // +0x10
    float               m_fEta;         // +0x14
    float               m_fStopTime;    // +0x18
    bool                m_bClosing;     // +0x1c
    bool                m_bAccelerate;  // +0x1d
    bool                m_bMatch;       // +0x1e
    CVector             m_vWay;         // +0x20
    float               m_fWantSpeed;   // +0x2c
    CVector             m_vDir;         // +0x30 to turn to
    bool                m_bBrake;       // +0x3c
    CVector             m_vOffset;      // +0x40
    bool                m_bMeet;        // +0x4c
    CVector             m_vGoal;        // +0x50
    float               m_fTargetSize;  // +0x5c
    bool                m_bOn;          // +0x60 on
    float               m_fDistLeft;    // +0x64
    CVector             m_vMatch;       // +0x68 velocity to match
    DWORD               m_dwTime;       // +0x74 when m_vVelocity was taken
    CVector             m_vVelocity;    // +0x78 the pilot's own
    CVarArray<CVector>  m_cGoals;       // +0x84
    int                 m_iGoal;        // +0x98
    float               m_fLastTargetSpeed; // +0x9c
    CTurnMath           m_cTurn;        // +0xa0
    CGfxTxtWin*         m_pcWindow;     // +0xa4 shows what the pilot works out
    unsigned int        m_uFirstRow;    // +0xa8 of m_pcWindow
    float               m_fSpeed;       // +0xac
};

#endif
