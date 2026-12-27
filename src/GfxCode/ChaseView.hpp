// The chase camera (0xb8 bytes, ctor 0x50d830, vtable 0x59ee18). Placeholder
// names; the original's file name is unknown.
#ifndef CHASEVIEW_HPP
#define CHASEVIEW_HPP

#include "VarArray.hpp"
#include "GfxMatrix.hpp"

// One turn of a scripted camera movement (0x18 bytes).
struct SChaseMove
{
    int   m_iAxis;                      // +0x00 0 up, 1 right, 2 direction
    float m_fLimit;                     // +0x04 radians to turn, 0 for no end
    float m_fSpeed;                     // +0x08 radians a second
    float m_fTurned;                    // +0x0c
    DWORD m_dwWait;                     // +0x10 ms to wait after the turn
    bool  m_bDone;                      // +0x14
};

// VTABLE: AOA_2_8_0 0x59ee18
class CChaseView : public CMatrix
{
public:
    CChaseView();
    virtual void Update(DWORD dwNow);                // 0x50ddd0, slot 0
    void Reset();                                    // 0x50d8f0
    // turn at fSpeed radians a second until fLimit (0 for no end)
    void TurnYaw(float fSpeed, float fLimit);        // 0x50d940
    void TurnPitch(float fSpeed, float fLimit);      // 0x50d9a0
    void TurnRoll(float fSpeed, float fLimit);       // 0x50da00
    void SetEye(float fX, float fY, float fZ);       // 0x50da60 stops following the target
    void SetTarget(const D3DVECTOR& rvTarget) { m_vTarget = rvTarget; }
    void SetDist(float fDist, bool bFollow);         // 0x50da90
    void SetView(const D3DVECTOR* pvDir, const D3DVECTOR* pvUp, const D3DVECTOR* pvRight);   // 0x50db10
    void AddMove(int iAxis, float fSpeed, float fLimit, DWORD dwWait);   // 0x50db60
    bool Step(SChaseMove* psMove, float fTime);      // 0x50dcd0 true once the turn is done
    // puts the eye m_fDist behind the target
    void Follow()
    {
        *m_pvPos = m_vTarget;
        *m_pvPos -= m_fDist * *m_pvDir;
    }

    D3DVECTOR* m_pvRight;            // +0x44 the matrix's own rows
    D3DVECTOR* m_pvDir;              // +0x48
    D3DVECTOR* m_pvUp;               // +0x4c
    D3DVECTOR* m_pvPos;              // +0x50
    D3DVECTOR  m_vTarget;            // +0x54
    float      m_fPitchSpeed;        // +0x60
    float      m_fYawSpeed;          // +0x64
    float      m_fRollSpeed;         // +0x68
    float      m_fPitchLimit;        // +0x6c
    float      m_fYawLimit;          // +0x70
    float      m_fRollLimit;         // +0x74
    float      m_fPitchTurned;       // +0x78
    float      m_fYawTurned;         // +0x7c
    float      m_fRollTurned;        // +0x80
    float      m_fDistSpeed;         // +0x84
    SDistRange m_sRange;             // +0x88
    DWORD      m_dwTime;             // +0x90 of the last Update
    DWORD      m_dwWaited;           // +0x94 since the current move was done
    CVarArray<SChaseMove> m_cMoves;  // +0x98
    int        m_iMove;              // +0xac the current one
    bool       m_bLoop;              // +0xb0 start the moves over at the end
    bool       m_bFollow;            // +0xb1 the eye follows the target
    float      m_fDist;              // +0xb4 from the target
};

#endif
