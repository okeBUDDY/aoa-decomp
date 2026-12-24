// Steers a ship or missile towards another one or a point (0x4e3de0-0x4e4d34),
// and the turning arithmetic it uses (0x4e0e80-0x4e1520). Placeholder names;
// the original file names are unknown (directory ..\..\Src\AoAAICode).
#ifndef AUTOPILOT_HPP
#define AUTOPILOT_HPP

#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/GfxMatrix.hpp"

class CGameShip;
class CGameShipLabel;
class CModelFrame;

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
    void TurnFrame(CGameShipLabel* pcGfx, const float* pfMaxRates, const D3DVECTOR* pvDir,
                   float fX, float fY, float fZ);                   // 0x4e11a0

    float m_fAngle;                     // +0x00 still to turn, in radians
};

class CAutoPilot
{
public:
    CAutoPilot();                       // 0x4e3e90

    void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
    // the point to fly to, off the target (in its own axes)
    void SetOffset(float fX, float fY, float fZ)
    {
        m_fUnk40 = fX;
        m_fUnk44 = fY;
        m_fUnk48 = fZ;
    }
    void SetUnk08(bool bOn) { m_bUnk08 = bOn; }
    void SetUnk04(float fArg);                      // 0x4e3f70
    void SetTarget(CGameShip* pcTarget);            // 0x4e3f80
    // turn the pilot on or off for pcShip
    void SetActive(bool bOn, CGameShip* pcShip);    // 0x4e3fd0
    void SetPos(float fX, float fY, float fZ);      // 0x4e4050 fly to a point
    bool HasArrived(float fRange);                  // 0x4e4100
    void Steer(float fSpeed, CGameShipLabel* pcGfx, CGameShipLabel* pcTargetGfx);   // 0x4e4140
    void Update(CGameShip* pcShip);                 // 0x4e4bb0

    CGameShip*          m_pTarget;      // +0x00
    float               m_fUnk04;       // +0x04
    bool                m_bUnk08;       // +0x08
    float               m_fUnk0c;       // +0x0c
    float               m_fUnk10;       // +0x10
    float               m_fUnk14;       // +0x14
    float               m_fUnk18;       // +0x18
    bool                m_bUnk1c;       // +0x1c
    bool                m_bUnk1d;       // +0x1d
    bool                m_bUnk1e;       // +0x1e
    D3DVECTOR           m_vUnk20;       // +0x20
    float               m_fUnk2c;       // +0x2c
    D3DVECTOR           m_vDir;         // +0x30 to turn to
    bool                m_bUnk3c;       // +0x3c
    float               m_fUnk40;       // +0x40
    float               m_fUnk44;       // +0x44
    float               m_fUnk48;       // +0x48
    bool                m_bUnk4c;       // +0x4c
    D3DVECTOR           m_vGoal;        // +0x50
    float               m_fTargetSize;  // +0x5c
    bool                m_bUnk60;       // +0x60 on
    float               m_fUnk64;       // +0x64
    D3DVECTOR           m_vUnk68;       // +0x68 velocity to match
    float               m_fUnk74;       // +0x74
    float               m_fUnk78;       // +0x78
    float               m_fUnk7c;       // +0x7c
    float               m_fUnk80;       // +0x80
    CVarArray<CVector>  m_cGoals;       // +0x84
    int                 m_iGoal;        // +0x98
    float               m_fUnk9c;       // +0x9c
    CTurnMath           m_cTurn;        // +0xa0
    DWORD               m_dwUnka4;      // +0xa4
    DWORD               m_dwUnka8;      // +0xa8
    float               m_fSpeed;       // +0xac
};

#endif
