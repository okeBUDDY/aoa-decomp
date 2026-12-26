// Explosions of ships, mines and missiles: the object's look falls apart into debris
// (original: D:\dv\aoa\src\GfxCode\ExplosionHdlr.cpp, 0x507920-0x50a250).
// Placeholder names, except the file's.
#ifndef EXPLOSIONHDLR_HPP
#define EXPLOSIONHDLR_HPP

#include "../UtilCode/LinkList.hpp"
#include "GfxObj.hpp"

// A piece of debris (an assert has psDebrisElement->pcDxMesh).
struct SDebrisElement
{
    SDebrisElement()
    {
        m_fSpeed = 0.0f;
        m_uEffectId = 0;
        m_dwUnk08 = 0;
        m_dwStart = 0;
        m_dwUnk10 = 0;
        pcDxMesh = NULL;
        m_iSlowed = 0;
        m_vEffect.x = 0.0f;
        m_vEffect.y = 0.0f;
        m_vEffect.z = 0.0f;
    }
    ~SDebrisElement();                     // 0x5078c0

    float    m_fSpeed;              // +0x00 along m_vDir
    unsigned int m_uEffectId;       // +0x04 the trail
    DWORD    m_dwUnk08;
    DWORD    m_dwStart;             // +0x0c
    DWORD    m_dwUnk10;
    CVector  m_vEffect;             // +0x14 where the trail starts
    int      m_iSlowed;             // +0x20 m_fSpeed has its end value
    CVector  m_vSpeed;              // +0x24 the object's own
    CVector  m_vDir;                // +0x30 away from the middle
    class CDxMesh* pcDxMesh;      // +0x3c
    CGfxMesh m_cMesh;               // +0x40
};

// An exploding object and its debris.
class CExplosion
{
public:
    enum EKind
    {
        ceFighter = 1,
        ceMine    = 2,
        ceMissile = 4
    };

    CGfxObj  m_cObj;                // +0x000 a copy
    CLinkIDList<SDebrisElement, unsigned int> m_cDebris;   // +0x33c
    DWORD    m_dwStart;             // +0x34c
    DWORD    m_dwLifetime;          // +0x350
    DWORD    m_dwDelay;             // +0x354 before the object breaks
    DWORD    m_dwBreakFrom;         // +0x358 after the delay
    DWORD    m_dwBreakTime;         // +0x35c how long it may break after that
    unsigned int m_uEffectId;       // +0x360
    DWORD    m_dwDebris;            // +0x364 percent or number
    int      m_iSlowTime;           // +0x368 when the debris slows down
    float    m_fSlow;               // +0x36c and by how much
    float    m_fUnk370;
    DWORD    m_dwLastTime;          // +0x374 of the last update
    EKind    m_eKind;               // +0x378
};

typedef CLinkIDNode<SDebrisElement, unsigned int>    CDebrisNode;
typedef CLinkIDNode<CExplosion, unsigned int> CExplosionNode;

// The effects of .sfx files.
class CGfxSfx
{
public:
    BYTE         m_abUnk00[0x34];
    unsigned int m_uId;             // +0x34
    void Attach(class CGfxItemBase* pcGfxItem);     // 0x545840 its emitters follow the item (placeholder name)
};
class CGfxSfxMgr
{
public:
    CGfxSfx* Add(const char* szFile, const CVector* pvPos, int iItemId, const CVector* pvDir, const CVector* pvUp);     // 0x528590
    void SetMatrix(unsigned int uId, CMatrix* pcMatrix);    // 0x528820
};

class CDxObjMgr;

class CExplosionHdlr
{
public:
    CExplosionHdlr();                               // 0x507920
    void ExplodeFighter(CGfxObj* pcObj, DWORD dwTime);  // 0x507950
    void ExplodeMine(CGfxObj* pcObj, DWORD dwTime);     // 0x507b40
    void ExplodeMissile(CGfxObj* pcObj, DWORD dwTime);  // 0x507c50

    // moves the explosions on and removes the old ones; the view is of the last frame
    void Update(CDx7Api::SView* psView);                // 0x507dd0
    // breaks some triangles off pcFrom; gives the first new piece
    CDebrisNode* Break(CGfxObj* pcFrom, CExplosion* pcExplosion, const CVector& rvPos, int iMode);   // 0x508520

    void SetSfxMgr(CGfxSfxMgr* pcSfxMgr) { m_pcSfxMgr = pcSfxMgr; }

    float GetNearest() const { return m_fNearest; }
    float GetFarthest() const { return m_fFarthest; }
    void LowerNearest(float fDist)
    {
        if (m_fNearest > fDist)
            m_fNearest = fDist;
    }
    void RaiseFarthest(float fDist)
    {
        if (m_fFarthest < fDist)
            m_fFarthest = fDist;
    }
    // widens the range to a sphere fDist in front of the viewer
    void AddRange(float fDist, float fRadius)
    {
        if (fDist >= -fRadius)
        {
            float fNear = fDist - fRadius;
            float fFar = fRadius + fDist;
            LowerNearest(fNear);
            RaiseFarthest(fFar);
        }
    }
    // starts an effect that follows an item
    CGfxSfx* StartSfx(const char* szFile, int iItemId)
    {
        CVector vPos(0.0f, 0.0f, 0.0f);
        return m_pcSfxMgr->Add(szFile, &vPos, iItemId, NULL, NULL);
    }

    float    m_fNearest;            // +0x00 of the last update
    float    m_fFarthest;           // +0x04
    CLinkIDList<CExplosion, unsigned int> m_cExplosions;    // +0x08
    DWORD    m_dwTime;              // +0x18 of the last update
    DWORD    m_dwUnk1c;
    void SetObjMgr(CDxObjMgr* pcObjMgr) { m_pcObjMgr = pcObjMgr; }
    CDxObjMgr*  m_pcObjMgr;         // +0x20
    CGfxSfxMgr* m_pcSfxMgr;         // +0x24
};

typedef char CExplosionSizeCheck[sizeof(CExplosion) == 0x37c && sizeof(SDebrisElement) == 0x2d8 ? 1 : -1];

#endif
