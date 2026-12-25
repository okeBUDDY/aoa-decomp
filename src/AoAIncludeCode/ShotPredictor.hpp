// Where to aim to hit a moving item
// (D:\dv\aoa\src\AoAIncludeCode\ShotPredictor.cpp).
#ifndef SHOTPREDICTOR_HPP
#define SHOTPREDICTOR_HPP

#include "../GfxCode/GfxMatrix.hpp"

class CGfxItemBase;

// What Predict works out (placeholder layout).
struct SShotPrediction
{
    // m_iResult
    enum
    {
        SHOT_NONE,                      // no way to hit, or behind the shooter
        SHOT_INRANGE,                   // within the time limit
        SHOT_NEAR,                      // less than two seconds past it
        SHOT_FAR
    };

    SShotPrediction() { Clear(); }
    void Clear()
    {
        m_iResult = SHOT_NONE;
        m_vScreen.SetAll(-1.0f);
        SetTime(-1.0f);
    }
    void SetMiss()                      // (placeholder name) the same as Clear, without its setters
    {
        m_iResult = SHOT_NONE;
        m_vScreen.Set(-1.0f, -1.0f, -1.0f);
        m_fTime = -1.0f;
    }

    void SetResult(int iResult) { m_iResult = iResult; }
    void SetTime(float fTime) { m_fTime = fTime; }
    void SetPos(const CVector& rvPos) { m_vPos = rvPos; }
    void SetDir(const CVector& rvDir) { m_vDir = rvDir; }

    int     m_iResult;                  // +0x00
    CVector m_vScreen;                  // +0x04 where the point is on the screen; z is the scale
    CVector m_vPos;                     // +0x10 the point to aim at
    CVector m_vDir;                     // +0x1c from the shooter, one long
    float   m_fTime;                    // +0x28 seconds until the hit
};

class CShotPredictor
{
public:
    CShotPredictor();                                           // 0x4c4390
    // fScale 0: no screen position
    void SetView(float fWidth, float fHeight, float fScale);    // 0x4c43b0
    void Predict(SShotPrediction* psResult, CGfxItemBase* pcSelf, CGfxItemBase* pcTgt, float fSpeed);  // 0x4c43e0

    float m_fCenterX;                   // +0x00
    float m_fCenterY;                   // +0x04
    float m_fScale;                     // +0x08
    float m_fMaxTime;                   // +0x0c seconds
};

#endif
