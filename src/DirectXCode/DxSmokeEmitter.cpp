#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSmokeEmitter.cpp"
// The emitters of the .sfx effects and the groups they belong to (original:
// D:\dv\aoa\Src\DirectXCode\DxSmokeEmitter.cpp, 0x540ce0-0x5466df).
#include "StdAfx.h"
#include <math.h>
#include <d3d.h>
#include "AoA_Notify.hpp"
#include "DxSmokeEmitter.hpp"

#include "Random.hpp"
extern CRandom* g_pcRandom;          // 0x5e34ec

// FUNCTION: AOA_2_8_0 0x540ce0
// ??0CDxSmokeEmitter@@QAE@H@Z
CDxSmokeEmitter::CDxSmokeEmitter(int iKind) : m_cRenderStates(true), m_cWidths(true), m_cHeights(true),
    m_cRates(true), m_cSpreads(true), m_cDrags(true), m_cFollows(true), m_cColors(true), m_cTurns(true)
{
    m_uId = 0;
    m_iKind = iKind;
    m_pcMgr = NULL;
    m_bDone = true;
    m_bSingle = false;
    m_bUnk3a6 = true;
    m_bFillGaps = false;
    m_bPushed = false;
    m_bThinOut = false;
    m_bCentered = true;
    m_fRate = 1.5f;
    m_cParticles.SetSimpleCopy(true);
    m_cParticles.SetGrowBy(64);
    m_dwLastTime = 0;
    m_dwRest = 0;
    m_dwLifetime = 15000;
    m_iDelayRange = 0;      // set twice; the exe shows that one member is, but not which
    m_dwStart = 0;
    m_iDelay = 0;
    m_iStartDelay = 0;
    m_iDelayRange = 0;
    m_sSize.Set(1.5f, 3.0f);
    m_sGrowth.Set(0.3f, 0.4f);
    m_fFadePart = 1.0f;
    m_fUnk388 = 1.0f;
    m_dwVertices = 0;
    m_uThermal = 0;
    m_bPlaced = false;
    m_sTexSize.Set(0.25f, 0.25f);
    m_iTexColumns = 4;
    m_iTexFrames = 16;
    m_dwTexTime = 0;
    m_bAlongPath = true;
    m_cFollows.Add(SFxKey(0.0f, 1.0f));
    m_cDrags.Add(SFxKey(0.0f, 0.0f));
    m_cSpreads.Add(SFxKey(0.0f, 1.2f));
    m_cRates.Add(SFxKey(0.0f, 1.5f));
    m_cTurns.Add(SFxKey(0.0f, 0.0f));
    m_cWidths.Add(SFxKey(0.0f, 0.75f));
    m_cHeights.Add(SFxKey(0.0f, 0.75f));
    m_cColors.Add(SFxColorKey(0.0f, 255, 255, 255, 255));
    m_cColors.Add(SFxColorKey(1.0f, 255, 255, 255, 0));
    m_cTexture = "SmokeFx3b.tga";
    m_dwTexture = 0;
    m_bNewTexture = true;
    m_dwDuration = 120000;
    m_dwAge = 0;
    m_sColor1.Set(255, 255, 255, 150);
    m_sColor2.Set(202, 201, 181, 5);
    m_cShape.m_vUnk28.SetAll(1.2f);
    m_cShape.m_vOuter.SetAll(10.0f);
    m_cShape.m_vFalloff.Clear();
    SFxKey& rsKey = m_cShape.m_cKeys[0];
    rsKey.m_fAt = 0.0f;
    rsKey.m_fValue = 0.0f;
    switch (m_iKind)
    {
    case 0:
        m_cShape.SetDir(0.0f, 1.0f, 0.0f);
        break;
    case 1:
        m_cShape.SetDir(0.0f, 0.0f, 1.0f);
        break;
    }
    CDxRenderStates::MakeList(&m_cRenderStates, true, true, -1.0f);
    CDxStageStates::MakeList(&m_acStageStates[0], true, true, true, true);
    m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_ZWRITEENABLE, FALSE));
    m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_ZENABLE, TRUE));
    m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_LIGHTING, FALSE));
    m_cList.m_ePrimType = D3DPT_TRIANGLELIST;
    m_cList.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    m_cList.Rebuild();
    m_cList.m_cDataArray.SetGrowBy(2400);
    m_cList.m_cIndices.SetGrowBy(600);
    Restart();
}

// FUNCTION: AOA_2_8_0 0x541440
// ??1CDxSmokeEmitter@@QAE@XZ
CDxSmokeEmitter::~CDxSmokeEmitter()
{
    if (m_pcMgr && !m_cGroup.IsEmpty())
    {
        CGfxSfx* pcGroup = m_pcMgr->Find(m_cGroup, 0);
        if (pcGroup)
            pcGroup->RemoveEmitter(GetId(), false);
    }
}

// FUNCTION: AOA_2_8_0 0x541640
// ?Assign@CDxSmokeEmitter@@QAEXABV1@@Z
void CDxSmokeEmitter::Assign(const CDxSmokeEmitter& rcOther)
{
    m_cName = rcOther.m_cName;
    m_cTexture = rcOther.m_cTexture;
    m_dwTexture = rcOther.m_dwTexture;
    m_uThermal = rcOther.m_uThermal;
    m_cShape = rcOther.m_cShape;
    m_dwDuration = rcOther.m_dwDuration;
    m_sColor1 = rcOther.m_sColor1;
    m_sColor2 = rcOther.m_sColor2;
    m_fRate = rcOther.m_fRate;
    m_sGrowth = rcOther.m_sGrowth;
    m_sSize = rcOther.m_sSize;
    m_dwLifetime = rcOther.m_dwLifetime;
    m_iDelay = rcOther.m_iDelay;
    m_iDelayRange = rcOther.m_iDelayRange;
    m_fFadePart = rcOther.m_fFadePart;
    m_bCentered = rcOther.m_bCentered;
    m_bAlongPath = rcOther.m_bAlongPath;
    m_bPlaced = rcOther.m_bPlaced;
    m_fUnk388 = rcOther.m_fUnk388;
    m_sTexSize = rcOther.m_sTexSize;
    m_iTexColumns = rcOther.m_iTexColumns;
    m_iTexFrames = rcOther.m_iTexFrames;
    m_dwTexTime = rcOther.m_dwTexTime;
    m_cWidths = rcOther.m_cWidths;
    m_cHeights = rcOther.m_cHeights;
    m_cRates = rcOther.m_cRates;
    m_cTurns = rcOther.m_cTurns;
    m_cSpreads = rcOther.m_cSpreads;
    m_cDrags = rcOther.m_cDrags;
    m_cFollows = rcOther.m_cFollows;
    m_cColors = rcOther.m_cColors;
    m_vLastPos = rcOther.m_vLastPos;
    m_bNewTexture = true;
    m_bFillGaps = rcOther.m_bFillGaps;
    m_bThinOut = rcOther.m_bThinOut;
    m_bPushed = rcOther.m_bPushed;
    m_cList.Reset();
    m_dwVertices = 0;
    m_dwAge = 0;
    m_dwLastTime = 0;
    m_dwRest = 0;
    m_dwStart = 0;
    m_iStartDelay = 0;
    m_vBoxMin = rcOther.m_vBoxMin;
    m_vUnk348 = rcOther.m_vUnk348;
    m_vUnk354 = rcOther.m_vUnk354;
    m_vUnk360 = rcOther.m_vUnk360;
    m_cParticles.Remove(-1, -1);
    if (rcOther.m_iKind == 0 && m_iKind == 1)
    {
        CVector vPos = m_cShape.m_vPos;
        vPos.x = -vPos.x;
        float fY = vPos.y;
        vPos.y = vPos.z;
        vPos.z = fY;
        m_cShape.SetPos(vPos.x, vPos.y, vPos.z);
        CVector vDir = m_cShape.m_vDir;
        vDir.x = -vDir.x;
        fY = vDir.y;
        vDir.y = vDir.z;
        vDir.z = fY;
        m_cShape.SetDir(vDir.x, vDir.y, vDir.z);
    }
    m_bSingle = rcOther.m_bSingle;
    m_bUnk3a6 = rcOther.m_bUnk3a6;
    m_cRenderStates = rcOther.m_cRenderStates;
    for (int i = 0; i < 3; i++)
        m_acStageStates[i] = rcOther.m_acStageStates[i];
}

// FUNCTION: AOA_2_8_0 0x541bb0
// ?Scale@CDxSmokeEmitter@@QAEXM@Z
void CDxSmokeEmitter::Scale(float fScale)
{
    unsigned int i;
    m_cShape.Scale(fScale);
    m_sGrowth.x *= fScale;
    m_sGrowth.y *= fScale;
    m_sSize.x *= fScale;
    m_sSize.y *= fScale;
    m_vBoxMin *= fScale;
    for (i = 0; i < m_cWidths.m_uCount; i++)
        m_cWidths[i].m_fValue *= fScale;
    for (i = 0; i < m_cHeights.m_uCount; i++)
        m_cHeights[i].m_fValue *= fScale;
    for (i = 0; i < m_cRates.m_uCount; i++)
        m_cRates[i].m_fAt *= fScale;
    for (i = 0; i < m_cTurns.m_uCount; i++)
        m_cTurns[i].m_fAt *= fScale;
}

// FUNCTION: AOA_2_8_0 0x541ce0
// ?IsDone@CDxSmokeEmitter@@QAE_NXZ
bool CDxSmokeEmitter::IsDone()
{
    if (m_dwDuration && m_dwStart > 0 && m_dwAge > m_dwDuration + m_dwLifetime && m_cParticles.m_uCount == 0)
        return true;
    return false;
}
static inline const CVector& GetWorldPos(const CFxShape& rcShape) { return rcShape.m_vWorldPos; }

// FUNCTION: AOA_2_8_0 0x541d20
// ?Restart@CDxSmokeEmitter@@QAEXXZ
void CDxSmokeEmitter::Restart()
{
    m_cParticles.Empty();
    m_cList.Reset();
    m_dwLastTime = 0;
    m_dwRest = 0;
    m_dwAge = 0;
    m_dwStart = 0;
    m_dwVertices = 0;
    m_bDone = false;
    m_vLastPos = m_cShape.GetWorldPos();
    m_iStartDelay = m_iDelay + g_pcRandom->RandRange(0, m_iDelayRange);
}

inline CVector operator/(const CVector& rvVec, float fDivisor)
{
    return CVector(rvVec.x / fDivisor, rvVec.y / fDivisor, rvVec.z / fDivisor);
}

// half the way
static inline CVector GetHalf(const CVector& rvVec) { return rvVec * 0.5f; }

// turns a new puff to the camera
static inline void Look(SFxParticle* psNew, CDx7Api::SView* psView)
{
    psNew->m_vRight = (const CVector&)psView->m_cFrame.m_vRight;
    psNew->m_vUp = (const CVector&)psView->m_cFrame.m_vUp;
}

static inline CFxShape* GetFirstShape(CFxShapeList& l) { return l.GetFirst(); }
static inline CFxShape* GetNextShape(CFxShapeList& l) { return l.GetNext(); }
static inline float GetViewDist(const CVector& v) { return v.GetLen(); }
static inline float GetAgePart(SFxParticle* p) { return (float)p->m_dwAge / p->m_dwLifetime; }
static inline void CopyParticle(SFxParticle* p, const SFxParticle& r) { *p = r; }
static inline void MoveParticle(CVarArray<SFxParticle>& l, int a, int b) { l.MoveItem(a, b); }
static inline void SetPlace(CVector& r, const CVector& v) { r = v; }
static inline bool IsTooOld(const SFxParticle& r) { return r.m_dwAge > r.m_dwLifetime; }
static inline void RemoveParticle(CVarArray<SFxParticle>& l, unsigned int u) { l.Remove(u, u); }

static inline void SetAge(SFxParticle* psParticle, DWORD dw) { psParticle->m_dwAge = dw; }
static inline SFxParticle* GetPuff(CVarArray<SFxParticle>& rcList, unsigned int uIndex) { return &rcList[uIndex]; }
static inline DWORD GetFrameTime(const CDx7Api::SView* psView) { return psView->m_dwTime; }
static inline float ToSeconds(DWORD dwTime) { return dwTime / 1000.0f; }
static inline float GetPart(DWORD dwAge, DWORD dwDuration) { return (float)dwAge / dwDuration; }
static inline const CVector& GetWorldDir(const CFxShape& rcShape) { return rcShape.m_vWorldDir; }
static inline const CVector& GetDir(const CFxShape& rcShape) { return rcShape.m_vDir; }
static inline const CVector& GetSpeed(const CFxShape& rcShape) { return rcShape.m_vSpeed; }
static inline const CFxKeys& GetKeys(const CFxShape& rcShape) { return rcShape.m_cKeys; }
static inline DWORD GetAge(const SFxParticle* psParticle) { return psParticle->m_dwAge; }
static inline float GetSize(const SFxParticle* psParticle) { return psParticle->m_fSize; }
static inline DWORD GetShorten(const SFxParticle* psParticle) { return psParticle->m_dwShorten; }
static inline void SetLifetime(SFxParticle* psParticle, DWORD dw) { psParticle->m_dwLifetime = dw; }

// FUNCTION: AOA_2_8_0 0x541ed0
// ?Update@CDxSmokeEmitter@@QAE_NPAUSView@CDx7Api@@@Z
bool CDxSmokeEmitter::Update(CDx7Api::SView* psView)
{
    if (!IsStrEmpty(m_cGroup) && !m_bPlaced)
        return false;
    DWORD dwNow = GetFrameTime(psView);
    DWORD dwTime = dwNow;
    if (m_dwStart == 0)
    {
        Restart();
        m_dwStart = psView->m_dwTime;
    }
    if (m_dwDuration != 0 && m_dwAge >= m_dwDuration && m_cParticles.GetCount() == 0)
        m_bDone = true;
    if (dwNow - m_dwStart < (DWORD)m_iStartDelay)
        return true;
    dwTime = m_dwLastTime != 0 ? dwNow - m_dwLastTime : 0;
    float fSeconds = ToSeconds(dwTime);
    float fAt = GetPart(m_dwAge, m_dwDuration);
    if (dwTime == 0 && !m_bSingle)
    {
        unsigned int uNew = m_cParticles.AddNew(1);
        SFxParticle* psNew = &m_cParticles[uNew];
        SetPlace(psNew->m_vPos, GetWorldPos(m_cShape));
        SetAge(psNew, 0);
        float fSize = m_sSize.y * 0.5f;
        psNew->m_fSize = fSize;
        psNew->m_dwLifetime = m_dwLifetime;
        SetPlace(psNew->m_vDir, GetDir(m_cShape));
        m_cShape.Spread(psNew, GetKeyValue(m_cSpreads, fAt, 0.0f));
        SetPlace(psNew->m_vSpeed, GetSpeed(m_cShape));
        Look(psNew, psView);
    }
    if (m_dwLastTime != 0 && dwTime < 15)
        return false;
    if (dwTime > 250)
        dwTime = 250;
    float fFollow = GetKeyValue(m_cFollows, 0.0f, 0.0f);
    const CVector& rvPos = GetWorldPos(m_cShape);
    CVector& rvLast = m_vLastPos;
    CVector vMove = rvPos - rvLast;
    float fWay = (1.0f - fFollow) * vMove.GetLength() / fSeconds;
    float fRate = GetKeyValue(m_cRates, fWay, 0.0f);
    DWORD dwNew = (DWORD)((dwTime + m_dwRest) * fRate / 1000.0f);
    if (!m_bSingle && dwNew != 0 && m_dwAge < m_dwDuration)
    {
        // new ones along the way since the last picture
        CVector vStep = vMove / dwNew;
        CVector vPos = rvLast + vStep;
        DWORD dwFirst = m_cParticles.AddNew(dwNew);
        for (DWORD i = 0; i < dwNew; i++)
        {
            SFxParticle* psNew = GetPuff(m_cParticles, dwFirst + i);
            SetPlace(psNew->m_vPos, vPos);
            SetAge(psNew, 0);
            float fSize = m_sSize.y * 0.5f;
            psNew->m_fSize = fSize;
            psNew->m_dwLifetime = m_dwLifetime;
            SetPlace(psNew->m_vDir, GetDir(m_cShape));
            m_cShape.Spread(psNew, GetKeyValue(m_cSpreads, fAt, 0.0f));
            SetPlace(psNew->m_vSpeed, vMove / fSeconds);
            Look(psNew, psView);
            vPos += vStep;
        }
    }
    float fViewY = rvPos.y - psView->m_vPos.y;
    CVector vView(rvPos.x - psView->m_vPos.x, fViewY, rvPos.z - psView->m_vPos.z);
    float fStretch = vView.Dot(GetWorldDir(m_cShape)) > 0.0f ? vView.Dot(GetWorldDir(m_cShape)) : -vView.Dot(GetWorldDir(m_cShape));
    float fDist = GetViewDist(vView);
    if (fDist < 0.01f)
        return false;
    fStretch /= fDist;
    m_dwVertices = 0;
    m_cList.Clear(false);
    if (m_cParticles.GetCount() != 0)
    {
        if (!m_bSingle)
        {
            int i;
            for (i = 0; i < (int)m_cParticles.GetCount(); i++)
            {
                SFxParticle* psParticle = &m_cParticles[i];
                CVector vPush;
                if (m_bPushed)
                    vPush = GetDir(m_cShape) * GetKeyValue(GetKeys(m_cShape), 0.0f, 0.0f);
                float fAge = GetAgePart(psParticle);
                float fSpeed = GetKeyValue(m_cDrags, fAge, 0.0f);
                if (fSpeed != 0.0f && GetAge(psParticle) > 0)
                    psParticle->m_vPos += psParticle->m_vSpeed * (fSpeed * fSeconds);
                float fWith = GetKeyValue(m_cFollows, fAge, 0.0f);
                if (fWith != 0.0f && GetAge(psParticle) > 0)
                    psParticle->m_vPos += vMove * fWith;
                m_cShape.Push(dwTime, fAge, psParticle, 1.0f);
                if (m_pcMgr != NULL)
                {
                    CGfxSfx* pcGroup = m_pcMgr->FindGroup(m_cGroup.m_pcStr);
                    if (pcGroup != NULL)
                    {
                        CFxShapeList& rcShapes = pcGroup->m_cShapes;
                        for (CFxShape* pcShape = GetFirstShape(rcShapes); pcShape; pcShape = GetNextShape(rcShapes))
                            if (pcShape->Push(dwTime, 0.0f, psParticle, 1.0f) && m_bPushed)
                                vPush += GetDir(*pcShape) * GetKeyValue(GetKeys(*pcShape), 0.0f, 0.0f);
                    }
                }
                // nothing else uses vPush; the exe shows that x and z are named here, not the text of the line
                TRACE("Push %f %f\n", vPush.x, vPush.z);
            }
            // close the gaps between them, or mark the ones that are too near
            int iCount = m_cParticles.GetCount();
            int iAdded = 0;
            for (i = 0; i < iCount; i++)
            {
                SFxParticle* psParticle = &m_cParticles[iAdded + i];
                if (GetShorten(psParticle) > 0 || i + 1 >= iCount)
                    continue;
                SFxParticle* psNext = &m_cParticles[iAdded + i + 1];
                float fX = psParticle->m_vPos.x - psNext->m_vPos.x;
                float fY = psParticle->m_vPos.y - psNext->m_vPos.y;
                float fZ = psParticle->m_vPos.z - psNext->m_vPos.z;
                if (GetSize(psParticle) / GetSize(psNext) <= 2.0f)
                {
                    float fOverlap = 1.0f - (float)sqrt(fX * fX + fY * fY + fZ * fZ) / (GetSize(psParticle) + psNext->m_fSize);
                    if (fOverlap <= 0.2f)
                    {
                        if (m_bFillGaps)
                        {
                            unsigned int uNew = m_cParticles.AddNew(1);
                            SFxParticle* psNew = &m_cParticles[uNew];
                            CopyParticle(psNew, m_cParticles[iAdded + i + 1]);
                            SetLifetime(psNew, m_dwLifetime);
                            CVector vGap = m_cParticles[iAdded + i].m_vPos - psNew->m_vPos;
                            psNew->m_vPos += GetHalf(vGap);
                            MoveParticle(m_cParticles, uNew, iAdded + i + 1);
                            iAdded = iAdded + 1;
                        }
                    }
                    else if (fOverlap > 0.8f && m_bThinOut)
                        psNext->m_dwShorten = 500;
                }
            }
        }
        float fFade = 1.0f;
        if (m_pcMgr != NULL)
            fFade = m_pcMgr->GetFade(&m_cShape.m_vPos) * m_fFadePart + (1.0f - m_fFadePart);
        for (int i = m_cParticles.GetCount() - 1; i >= 0; i--)
            if (AddQuad(psView, &m_cParticles[i], m_dwVertices, m_bSingle ? 0 : dwTime, fFade, fStretch))
                m_dwVertices = m_dwVertices + 4;
        if (!m_bSingle)
        {
            unsigned int uAt = 0;
            for (unsigned int uLeft = m_cParticles.GetCount(); uLeft > 0; uLeft--)
            {
                if (IsTooOld(m_cParticles[uAt]))
                    RemoveParticle(m_cParticles, uAt);
                else
                    uAt++;
            }
        }
    }
    if (!m_bSingle)
    {
        if (fRate > 0.0f)
            m_dwRest += dwTime - (DWORD)(dwNew * 1000.0f / fRate);
        m_dwLastTime = dwNow;
        m_dwAge = m_dwAge + dwTime;
    }
    SetPlace(rvLast, rvPos);
    return true;
}

// FUNCTION: AOA_2_8_0 0x5430f0
// ?GetNext@CFxShapeList@@QAEPAVCFxShape@@XZ
// one corner of a puff's quad
static inline void SetCorner(CGfxList& rcList, int iVertex, float fX, float fY, float fZ)
{
    rcList.SetVertex(iVertex, fX, fY, fZ);
}

// turns the puff the way of rcFrame
static inline void SetAxes(SFxParticle* psParticle, const CMatrix& rcFrame)
{
    psParticle->m_vUp = (const CVector&)rcFrame.m_vDir;
    psParticle->m_vRight = (const CVector&)rcFrame.m_vRight;
}

// the length of a vector, by way of its parts
static inline float GetVectorLen(const CVector& rvVec)
{
    float fY = rvVec.y;
    float fZ = rvVec.z;
    float fX = rvVec.x;
    return (float)sqrt((fX * fX + fY * fY) + fZ * fZ);
}

static inline float GetDot(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return ((rvA.z * rvB.z) + rvA.y * rvB.y) + rvA.x * rvB.x;
}

// the same, y first
static inline float GetDotFromY(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return ((float)(rvA.y * rvB.y) + rvA.z * rvB.z) + rvA.x * rvB.x;
}

static inline void AddTo(float& rfSum, float fBy)
{
    rfSum = rfSum + fBy;
}

// FUNCTION: AOA_2_8_0 0x543230
// ?AddQuad@CDxSmokeEmitter@@QAE_NPAUSView@CDx7Api@@PAUSFxParticle@@KKMM@Z
bool CDxSmokeEmitter::AddQuad(CDx7Api::SView* psView, SFxParticle* psParticle, DWORD dwVertex, DWORD dwTime, float fFade, float fStretch)
{
    psParticle->m_dwAge += dwTime;
    if (m_bThinOut)
        psParticle->m_dwLifetime -= psParticle->m_dwShorten;
    DWORD dwAge = psParticle->m_dwAge;
    DWORD dwLifetime = psParticle->m_dwLifetime;
    if (dwAge > dwLifetime)
        return false;
    float fAt = (float)dwAge / dwLifetime;
    SFloatPair sSize;
    float fWidth = GetKeyValue(m_cWidths, fAt, 0.0f);
    sSize.x = fWidth;
    float fHeight = GetKeyValue(m_cHeights, fAt, 0.0f);
    sSize.y = fHeight;
    if (fWidth <= 0.0f || fHeight <= 0.0f)
        return false;
    DWORD dwColor = GetKeyColor(m_cColors, fAt);
    SFloatPair sHalf = sSize;
    sHalf.x *= 0.5f;
    sHalf.y *= 0.5f;
    CVector vDir;
    vDir = psParticle->m_vPos - (CVector&)psView->m_vPos;
    float fDist = GetVectorLen(vDir);
    if (fDist < 2.0f)
        return false;
    vDir /= fDist;
    float fSize = sHalf.x > sHalf.y ? sHalf.x : sHalf.y;
    float fCos = GetDot(vDir, psView->m_cFrame.m_vDir) / vDir.GetLength();
    if (fCos <= 0.5f)
        return false;
    if (fSize * psView->m_fViewDist / fDist > 5.0f)
        fCos = (float)cos((float)acos(fCos) - (float)asin(fSize / fDist));
    if (fCos != 0.0f && fCos < psView->m_fMinCos)
        return false;
    if (m_bAlongPath)
    {
        // along its path
        float fRight = GetDotFromY(psParticle->m_vDir, psView->m_cFrame.m_vRight);
        float fUp = ((CVector&)psView->m_cFrame.m_vUp).Dot(psParticle->m_vDir);
        fStretch *= fStretch;
        fStretch *= fStretch;
        fUp += (1.0f - fUp) * (fStretch > 0.0f ? fStretch : -fStretch);
        CVector vUp;
        vUp = (CVector&)psView->m_cFrame.m_vRight * fRight + (CVector&)psView->m_cFrame.m_vUp * fUp;
        float fLen = GetVectorLen(vUp);
        if (fLen != 0.0f)
            vUp /= fLen;
        psParticle->m_vRight.Cross(vUp, vDir);
        psParticle->m_vRight.Normalize();
        psParticle->m_vUp = vUp;
        sHalf.y -= (sHalf.y - sHalf.x) * fStretch;
    }
    else
    {
        m_cShape.m_cFrame.RotateUp((float)(dwTime / 1000.0f) * GetKeyValue(m_cTurns, fAt, 0.0f));
        SetAxes(psParticle, m_cShape.m_cFrame);
    }
    psParticle->m_fSize = sHalf.x > sHalf.y ? sHalf.x : sHalf.y;
    int wFirst = m_cList.Enable(true);
    m_cList.SetColor(wFirst, 4, dwColor);
    {
        CVector vPos;
        vPos = psParticle->m_vPos;
        CVector vRight = psParticle->m_vRight * sHalf.x;
        CVector vUp = psParticle->m_vUp * sHalf.y;
        if (!m_bCentered)
        {
            AddTo(vPos.x, vUp.x);
            AddTo(vPos.y, vUp.y);
            AddTo(vPos.z, vUp.z);
        }
        float fZ = -vRight.z + vPos.z;
        float fY = -vRight.y + vPos.y;
        float fX = -vRight.x + vPos.x;
        SetCorner(m_cList, wFirst, fX + vUp.x, fY + vUp.y, fZ + vUp.z);
        SetCorner(m_cList, wFirst + 1, vPos.x + vRight.x + vUp.x, vPos.y + vRight.y + vUp.y, vPos.z + vRight.z + vUp.z);
        SetCorner(m_cList, wFirst + 2, vPos.x + vRight.x - vUp.x, vPos.y + vRight.y - vUp.y, vPos.z + vRight.z - vUp.z);
        SetCorner(m_cList, wFirst + 3, fX - vUp.x, fY - vUp.y, fZ - vUp.z);
    }
    unsigned int uFrame;
    if (m_dwTexTime)
        uFrame = m_iTexFrames * dwAge / m_dwTexTime % m_iTexFrames;
    else
        uFrame = m_iTexFrames * dwAge / dwLifetime % m_iTexFrames;
    unsigned int uColumn = uFrame % m_iTexColumns;
    unsigned int uRow = uFrame / m_iTexColumns;
    SFVFUV sMin;
    sMin.u = uColumn * m_sTexSize.x;
    sMin.v = uRow * m_sTexSize.y;
    SFVFUV sMax;
    sMax.u = sMin.u + m_sTexSize.x;
    sMax.v = sMin.v + m_sTexSize.y;
    m_cList.SetVertexUV(wFirst, 0, sMin.u, sMin.v);
    m_cList.SetVertexUV(wFirst + 1, 0, sMax.u, sMin.v);
    m_cList.SetVertexUV(wFirst + 2, 0, sMax.u, sMax.v);
    m_cList.SetVertexUV(wFirst + 3, 0, sMin.u, sMax.v);
    return true;
}

// FUNCTION: AOA_2_8_0 0x543c70
// ?Blend@SGfxColor@@QAEXABU1@M@Z

// FUNCTION: AOA_2_8_0 0x543d50
// ?Draw@CDxSmokeEmitter@@QAEXPAUIDirect3DDevice7@@@Z
void CDxSmokeEmitter::Draw(IDirect3DDevice7* piDevice)
{
    if (!m_pcMgr)
        return;
    if (m_bNewTexture)
    {
        m_dwTexture = m_pcMgr->LoadTexture(m_cTexture);
        m_bNewTexture = false;
    }
    if (m_dwTexture)
        m_pcMgr->BindTexture(m_dwTexture);
    g_pcGfx->m_c3DSurface.m_cRenderStates.SetAll(&m_cRenderStates, true);
    g_pcGfx->m_c3DSurface.m_cStageStates.SetAll(0, &m_acStageStates[0], true);
    g_pcGfx->m_c3DSurface.m_cStageStates.Set(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    m_cList.Draw(piDevice, (DWORD)-1);
}

#define FX_GROUP_VERSION    0x10000

#define FX_EMITTER_MAGIC    0xe876da7a

#line 1695
// FUNCTION: AOA_2_8_0 0x543e00
// ?Read@CDxSmokeEmitter@@QAE_NPAVCDataStream@@@Z
bool CDxSmokeEmitter::Read(CDataStream* pcStream)
{
    unsigned int uMagic;
    pcStream->Read(uMagic);
    if (uMagic != FX_EMITTER_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    unsigned int uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != FX_GROUP_VERSION)
    {
        pcStream->SkipBlock();
        return false;
    }
    unsigned int uSize;
    pcStream->Read(uSize);
    pcStream->Read(m_cName);
    CVector vPos;
    pcStream->Read((CXYZ_f&)vPos);
    pcStream->Read((unsigned int&)m_dwDuration);
    pcStream->Read(m_sColor1);
    pcStream->Read(m_sColor2);
    pcStream->Read(m_fRate);
    pcStream->ReadPair(m_sGrowth);
    pcStream->ReadPair(m_sSize);
    pcStream->Read((unsigned int&)m_dwLifetime);
    m_cShape.Read(pcStream);
    if (vPos.x != 0.0f || vPos.y != 0.0f || vPos.z != 0.0f)
        m_cShape.SetPos(vPos);
    unsigned int uLegacyCount;
    pcStream->Read(uLegacyCount);
#line 1092
    AOA_ASSERT(uLegacyCount == 0);
    unsigned int uMinor = uVersion & 0xffff;
    if (uMinor >= 2)
    {
        pcStream->Read((unsigned int&)m_iDelay);
        pcStream->Read((unsigned int&)m_iDelayRange);
        pcStream->Read(m_cTexture);
    }
    if (uMinor >= 3)
    {
        unsigned int uFlag;
        pcStream->Read(uFlag);
        if (uFlag == 0 && m_iKind == 1)
        {
            // the older files have y and z the other way round
            CVector vOld = m_cShape.GetPos();
            vOld.x = -vOld.x;
            float fY = vOld.y;
            vOld.y = vOld.z;
            vOld.z = fY;
            m_cShape.SetPos(vOld);
            vOld = m_cShape.GetDir();
            vOld.x = -vOld.x;
            fY = vOld.y;
            vOld.y = vOld.z;
            vOld.z = fY;
            m_cShape.SetDir(vOld);
        }
        pcStream->Read(m_cGroup);
    }
    if (uMinor >= 4)
    {
        unsigned int uFlag;
        pcStream->Read(uFlag);
        m_bFillGaps = uFlag != 0;
        pcStream->Read(uFlag);
        m_bThinOut = uFlag != 0;
        pcStream->Read(uFlag);
        m_bPushed = uFlag != 0;
    }
    else
    {
        m_bFillGaps = false;
        m_bThinOut = true;
        m_bPushed = true;
    }
    if (uMinor >= 5)
        pcStream->Read(m_fFadePart);
    else
        m_fFadePart = 1.0f;
    if (uMinor >= 6)
    {
        unsigned int uThermal;
        pcStream->Read(uThermal);
        m_uThermal = uThermal;
    }
    else
        m_uThermal = 0;
    if (uMinor >= 7)
    {
        unsigned int uFlag;
        pcStream->Read(uFlag);
        m_bCentered = uFlag != 0;
        pcStream->Read(m_fUnk388);
    }
    else
    {
        m_bCentered = true;
        m_fUnk388 = 1.0f;
    }
    if (uMinor >= 8)
    {
        pcStream->ReadPair(m_sTexSize);
        pcStream->Read((unsigned int&)m_iTexColumns);
        pcStream->Read((unsigned int&)m_iTexFrames);
        pcStream->Read((unsigned int&)m_dwTexTime);
    }
    else
    {
        m_sTexSize.Set(0.25f, 0.25f);
        m_iTexColumns = 4;
        m_iTexFrames = 16;
    }
    if (uMinor >= 9)
    {
        unsigned int uCount;
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cWidths.Set(uCount, NULL);
            pcStream->ReadData(&m_cWidths[0], m_cWidths.m_uCount * sizeof(SFxKey));
        }
        else
            m_cWidths.RemoveAll();
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cHeights.Set(uCount, NULL);
            pcStream->ReadData(&m_cHeights[0], m_cHeights.m_uCount * sizeof(SFxKey));
        }
        else
            m_cHeights.RemoveAll();
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cRates.Set(uCount, NULL);
            pcStream->ReadData(&m_cRates[0], m_cRates.m_uCount * sizeof(SFxKey));
        }
        else
            m_cRates.RemoveAll();
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cColors.Set(uCount, NULL);
            pcStream->ReadData(&m_cColors[0], m_cColors.m_uCount * sizeof(SFxColorKey));
        }
        else
            m_cColors.RemoveAll();
    }
    else
    {
        float fLife = m_dwLifetime / 1000.0f;
        float fWidth = fLife * m_sGrowth.x + m_sSize.x;
        float fHeight = fLife * m_sGrowth.y + m_sSize.y;
        m_cWidths.Empty();
        m_cWidths.Add(SFxKey(0.0f, m_sSize.x));
        m_cWidths.Add(SFxKey(1.0f, fWidth));
        m_cHeights.Empty();
        m_cHeights.Add(SFxKey(0.0f, m_sSize.y));
        m_cHeights.Add(SFxKey(1.0f, fHeight));
        m_cRates.Empty();
        m_cRates.Add(SFxKey(0.0f, m_fRate));
        m_cColors.Empty();
        m_cColors.Add(SFxColorKey(0.0f, m_sColor1));
        m_cColors.Add(SFxColorKey(1.0f, m_sColor2));
    }
    if (uMinor >= 10)
    {
        unsigned int uCount;
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cSpreads.Set(uCount, NULL);
            pcStream->ReadData(&m_cSpreads[0], m_cSpreads.m_uCount * sizeof(SFxKey));
        }
        else
            m_cSpreads.RemoveAll();
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cDrags.Set(uCount, NULL);
            pcStream->ReadData(&m_cDrags[0], m_cDrags.m_uCount * sizeof(SFxKey));
        }
        else
            m_cDrags.RemoveAll();
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cFollows.Set(uCount, NULL);
            pcStream->ReadData(&m_cFollows[0], m_cFollows.m_uCount * sizeof(SFxKey));
        }
        else
            m_cFollows.RemoveAll();
    }
    else
    {
        m_cFollows.Empty();
        m_cFollows.Add(SFxKey(0.0f, 0.0f));
        m_cDrags.Empty();
        m_cDrags.Add(SFxKey(0.0f, 0.0f));
        m_cSpreads.Empty();
        m_cSpreads.Add(SFxKey(0.0f, 1.2f));
    }
    if (uMinor >= 11)
    {
        unsigned int uCount;
        pcStream->Read(uCount);
        if (uCount != 0)
        {
            m_cTurns.Set(uCount, NULL);
            pcStream->ReadData(&m_cTurns[0], m_cTurns.m_uCount * sizeof(SFxKey));
        }
        else
            m_cTurns.RemoveAll();
        unsigned int uFlag;
        pcStream->Read(uFlag);
        m_bAlongPath = uFlag != 0;
    }
    else
    {
        m_cTurns.Empty();
        m_cTurns.Add(SFxKey(0.0f, 0.0f));
    }
    if (uMinor >= 12)
    {
        unsigned int uCount;
        pcStream->Read(uCount);
        m_cRenderStates.Set(uCount, NULL);
        if (uCount != 0)
            pcStream->ReadData(&m_cRenderStates[0], m_cRenderStates.GetCount() * sizeof(SMeshState));
        SetState(&m_cRenderStates, D3DRENDERSTATE_LIGHTING, FALSE);
        pcStream->Read(uCount);
#line 1335
        AOA_ASSERT(uCount == 3);
        for (int i = 0; i < 3; i++)
        {
            pcStream->Read(uCount);
            m_acStageStates[i].Set(uCount, NULL);
            if (uCount != 0)
                pcStream->ReadData(&m_acStageStates[i][0], m_acStageStates[i].GetCount() * sizeof(SMeshState));
        }
    }
    Restart();
    return true;
}

// FUNCTION: AOA_2_8_0 0x5453c0
// ??0SFxColorKey@@QAE@MABUSGfxColor@@@Z
SFxColorKey::SFxColorKey(float fAt, const SGfxColor& rsColor)
{
    m_fAt = fAt;
    m_sColor = rsColor;
}

// FUNCTION: AOA_2_8_0 0x5453e0
// ?SetState@CDxSmokeEmitter@@SAXPAV?$CVarArray@USMeshState@@@@KK@Z
void CDxSmokeEmitter::SetState(CVarArray<SMeshState>* pcStates, DWORD dwType, DWORD dwValue)
{
    for (unsigned int i = 0; i < pcStates->m_uCount; i++)
    {
        if (pcStates->m_pacList[i].m_dwType == dwType)
        {
            pcStates->m_pacList[i].m_dwValue = dwValue;
            return;
        }
    }
    pcStates->Add(SMeshState(dwType, dwValue));
}

// FUNCTION: AOA_2_8_0 0x545440
// ??0CGfxSfx@@QAE@XZ
CGfxSfx::CGfxSfx()
{
    m_pcMgr = NULL;
    m_uId = 0;
    m_fLoad = 0.0f;
    m_vPos.Clear();
    m_cMatrix.SetIdentity();
    m_cEmitters.SetGrowBy(5);
    m_cEmitters.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x545530
// ??_GCGfxSfx@@UAEPAXI@Z


// FUNCTION: AOA_2_8_0 0x545550
// ??1CGfxSfx@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x545750
// ?SetMgr@CGfxSfx@@QAEXPAVCGfxSfxMgr@@@Z
void CGfxSfx::SetMgr(CGfxSfxMgr* pcMgr)
{
    m_pcMgr = pcMgr;
    for (unsigned int i = 0; i < m_cEmitters.m_uCount; i++)
    {
        CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
        if (pcEmitter)
        {
            pcEmitter->m_cGroup = m_cName.m_pcStr;
            pcEmitter->m_cShape.SetMatrix(&m_cMatrix);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x5457c0
// ?SetName@CGfxSfx@@QAEXPBD@Z
void CGfxSfx::SetName(const char* pcName)
{
    m_cName = pcName;
    for (unsigned int i = 0; i < m_cEmitters.m_uCount; i++)
    {
        CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
        if (pcEmitter)
            pcEmitter->m_cGroup = m_cName.m_pcStr;
    }
}

// FUNCTION: AOA_2_8_0 0x545830
// ?SetId@CGfxSfx@@QAEXI@Z
void CGfxSfx::SetId(unsigned int uId)
{
    m_uId = uId;
}
#line 1419
// FUNCTION: AOA_2_8_0 0x545840
// ?Attach@CGfxSfx@@QAEXPAVCGfxItemBase@@@Z
void CGfxSfx::Attach(CGfxItemBase* pcGfxItem)
{
    AOA_ASSERT(pcGfxItem);
    CLifeLinker* pcOld = FindLink(CGfxItemBase::ceLinkGfxItemBase);
    if (pcOld)
        Unlink(pcOld, true);
    Link(pcGfxItem, CGfxItemBase::ceLinkGfxItemBase, true);
    pcGfxItem->SetLinkData(this, ceLinkGfxSfx);
}

// FUNCTION: AOA_2_8_0 0x545a10
// ?AddEmitter@CGfxSfx@@QAEXPAVCDxSmokeEmitter@@@Z
void CGfxSfx::AddEmitter(CDxSmokeEmitter* pcEmitter)
{
    if (!pcEmitter)
        return;
    unsigned int uId = pcEmitter->m_uId;
    for (unsigned int i = 0; i < m_cEmitters.m_uCount; i++)
        if (m_cEmitters[i] == uId)
            return;
    m_cEmitters.Add(uId);
    pcEmitter->m_cGroup = m_cName.m_pcStr;
    OnEmittersChanged();
}

// FUNCTION: AOA_2_8_0 0x545a80
// ?RemoveEmitter@CGfxSfx@@QAEXI_N@Z
void CGfxSfx::RemoveEmitter(unsigned int uId, bool bDelete)
{
    for (int i = 0; i < m_cEmitters.GetCount(); i++)
    {
        if (m_cEmitters[i] == uId)
        {
            m_cEmitters.Remove(i, i);
            OnEmittersChanged();
            if (m_pcMgr)
            {
                CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(uId);
                if (pcEmitter)
                {
                    if (bDelete)
                        m_pcMgr->RemoveEmitter(NULL, pcEmitter->m_uId);
                    else
                        pcEmitter->m_cGroup = "";
                    return;
                }
            }
        }
    }
}


// FUNCTION: AOA_2_8_0 0x545be0
// ?SetMatrix@CGfxSfx@@QAEXPBVCMatrix@@@Z
void CGfxSfx::SetMatrix(const CMatrix* pcMatrix)
{
    m_cMatrix = *pcMatrix;
    m_cMatrix.GetPos(&m_vPos);
    if (m_pcMgr)
    {
        for (unsigned int i = 0; i < m_cEmitters.m_uCount; i++)
        {
            CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
            if (pcEmitter)
            {
                pcEmitter->m_cShape.SetMatrix(&m_cMatrix);
                pcEmitter->m_bPlaced = true;
            }
        }
    }
}

#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x545c70
// ?UpdateLoad@CGfxSfx@@QAEMXZ
float CGfxSfx::UpdateLoad()
{
    m_fLoad = 0.0f;
    for (unsigned int i = 0; i < m_cEmitters.m_uCount; i++)
    {
        CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
        if (pcEmitter)
        {
            float fHeight = pcEmitter->m_cHeights.m_uCount ? pcEmitter->m_cHeights[pcEmitter->m_cHeights.m_uCount - 1].m_fValue : 0.0f;
            m_fLoad += pcEmitter->m_dwLifetime * pcEmitter->m_cShape.m_fStrength + fHeight * 0.5f;
        }
    }
    return m_fLoad;
}

#pragma auto_inline(on)
#define FX_GROUP_MAGIC      0x5609da7a

// FUNCTION: AOA_2_8_0 0x545d20
// ?Read@CGfxSfx@@QAE_NPAVCDataStream@@@Z
bool CGfxSfx::Read(CDataStream* pcStream)
{
    unsigned int uMagic;
    pcStream->Read(uMagic);
    if (uMagic != FX_GROUP_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    unsigned int uVersion;
    pcStream->Read(uVersion);
    unsigned int uSize;
    if ((uVersion & 0xffff0000) != FX_GROUP_VERSION)
    {
        pcStream->SkipBlock();
        return false;
    }
    pcStream->Read(uSize);
    pcStream->Read(m_cName);
    return true;
}

// template instances and inline functions with a copy in this file
// FUNCTION: AOA_2_8_0 0x543080
// ?Clear@CGfxList@@QAEX_N@Z
// FUNCTION: AOA_2_8_0 0x543110
// ?RandRange@CRandomGen@@QAEHHH@Z
// TEMPLATE: AOA_2_8_0 0x545f70
// ?Set@?$CVarArray@USFxColorKey@@@@QAEXIPBUSFxColorKey@@@Z
// TEMPLATE: AOA_2_8_0 0x546090
// ?Add@?$CVarArray@USFxColorKey@@@@QAEIIPBUSFxColorKey@@@Z
// TEMPLATE: AOA_2_8_0 0x546200
// ?Remove@?$CVarArray@USFxParticle@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x546540
// ?Add@?$CVarArray@USFxParticle@@@@QAEIIPBUSFxParticle@@@Z
// TEMPLATE: AOA_2_8_0 0x546300
// ?MoveItem@?$CVarArray@USFxParticle@@@@QAEXII@Z
