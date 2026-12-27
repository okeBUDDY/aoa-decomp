// The shapes of the .sfx effects: where particles start and what pushes them
// (DirectXCode, 0x5466e0-0x54837f; no assert names the file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include <d3d.h>
#include "AoA_Notify.hpp"
#include "DxSmokeEmitter.hpp"

#include "Random.hpp"
extern CRandom* g_pcRandom;          // 0x5e34ec
// GLOBAL: AOA_2_8_0 0x5de434
unsigned int CFxShapeList::s_uNextShape = 1;

// FUNCTION: AOA_2_8_0 0x5466e0
// ??0CFxShape@@QAE@XZ
CFxShape::CFxShape() : m_cKeys(true)
{
    const float fDefault = 1.0f;
    m_vPos.Clear();
    m_vDir.Set(0.0f, 1.0f, 0.0f);
    m_vSpeed.Clear();
    m_fStrength = fDefault;
    m_vFalloff.SetAll(fDefault);
    m_vInner.Clear();
    m_vOuter.SetAll(30.0f);
    m_vUnk28.Set(1.0f, 1.0f, 0.2f);
    m_vWorldDir = m_vDir;
    m_vWorldPos = m_vPos;
    m_cMatrix.SetIdentity();
    m_cFrame.SetIdentity();
    m_cWorld.SetIdentity();
    m_cKeys.Add(SFxKey(0.0f, 1.0f));
}

// FUNCTION: AOA_2_8_0 0x546950
// ??4CFxShape@@QAEXABV0@@Z
void CFxShape::operator=(const CFxShape& rcOther)
{
    m_fStrength = rcOther.m_fStrength;
    m_vFalloff = rcOther.m_vFalloff;
    m_vInner = rcOther.m_vInner;
    m_vOuter = rcOther.m_vOuter;
    m_vUnk28 = rcOther.m_vUnk28;
    m_vSpeed = rcOther.m_vSpeed;
    m_cMatrix = rcOther.m_cMatrix;
    m_cFrame = rcOther.m_cFrame;
    m_cWorld = rcOther.m_cWorld;
    m_vPos = rcOther.m_vPos;
    CVector& rvDir = m_vDir;
    rvDir = rcOther.m_vDir;
    m_cKeys = rcOther.m_cKeys;
    UpdateWorld();
}

// FUNCTION: AOA_2_8_0 0x546b70
// ?Scale@CFxShape@@QAEXM@Z
void CFxShape::Scale(float fScale)
{
    m_fStrength *= fScale;
    m_vFalloff *= fScale;
    m_vInner *= fScale;
    m_vOuter *= fScale;
    m_vSpeed *= fScale;
    m_vPos *= fScale;
    for (unsigned int i = 0; i < m_cKeys.m_uCount; i++)
        m_cKeys[i].m_fValue *= fScale;
}

// how far ahead a point beside the axis is on the edge of a cone
static inline float GetConeDist(float fX, float fY, float fAngle)
{
    return sqrtf(fX * fX + fY * fY) / (float)tan(fAngle * (3.1415926f / 180.0f));
}

// FUNCTION: AOA_2_8_0 0x546c50
// ?Spread@CFxShape@@QAEXPAUSFxParticle@@M@Z
void CFxShape::Spread(SFxParticle* psParticle, float fAngle)
{
    float fA = g_pcRandom->Ran1() - 0.5f;
    float fB = g_pcRandom->Ran1() - 0.5f;
    CVector& rvDir = psParticle->m_vDir;
    float fDist = GetConeDist(fB, fA, fAngle);
    CVector vSide(-m_vWorldDir.x, m_vWorldDir.z, m_vWorldDir.y);
    CVector vUp;
    vUp.Cross(m_vWorldDir, vSide);
    rvDir = m_vWorldDir * fDist + vSide * fA + vUp * fB;
    rvDir.Normalize();
}

inline float AbsF(float f) { return f > 0.0f ? f : -f; }

// FUNCTION: AOA_2_8_0 0x546ee0
// ?Push@CFxShape@@QAE_NKMPAUSFxParticle@@M@Z
bool CFxShape::Push(DWORD dwTime, float fAt, SFxParticle* psParticle, float fDrag)
{
    m_fStrength = GetKeyValue(m_cKeys, fAt, 0.0f);
    if (m_fStrength == 0.0f || (m_vInner.x > m_vOuter.x || m_vInner.y > m_vOuter.y || m_vInner.z > m_vOuter.z))
        return false;
    g_pcRandom->Ran1();
    float fDistX = AbsF(psParticle->m_vPos.x - m_vWorldPos.x);
    float fDistY = AbsF(psParticle->m_vPos.y - m_vWorldPos.y);
    float fDistZ = AbsF(psParticle->m_vPos.z - m_vWorldPos.z);
    float fX = 1.0f;
    if (m_vFalloff.x != 0.0f && fDistX >= m_vInner.x)
        fX = 1.0f - (fDistX - m_vInner.x) * m_vFalloff.x / (m_vOuter.x - m_vInner.x);
    float fY = 1.0f;
    if (m_vFalloff.y != 0.0f && fDistY >= m_vInner.y)
        fY = 1.0f - (fDistY - m_vInner.y) * m_vFalloff.y / (m_vOuter.y - m_vInner.y);
    float fZ = 1.0f;
    if (m_vFalloff.z != 0.0f && fDistZ >= m_vInner.z)
        fZ = 1.0f - (fDistZ - m_vInner.z) * m_vFalloff.z / (m_vOuter.z - m_vInner.z);
    if (fX < 0.0f)
        fX = 0.0f;
    if (fY < 0.0f)
        fY = 0.0f;
    if (fZ < 0.0f)
        fZ = 0.0f;
    float fOldX = fX;
    float fOldY = fY;
    fX *= fZ * fY;
    fY *= fOldX * fZ;
    fZ *= fOldY * fOldX;
    if (fX == 0.0f && fY == 0.0f && fZ == 0.0f)
        return false;
    CVector vPush = psParticle->m_vDir;
    float fScale = dwTime * m_fStrength / 1000.0f;
    fScale *= fDrag;
    vPush.x *= fScale * fX;
    vPush.y *= fScale * fY;
    vPush.z *= fScale * fZ;
    if (dwTime)
    {
        psParticle->m_vPos += vPush;
        psParticle->m_vDir = vPush;
        psParticle->m_vDir.Normalize();
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x5472c0
// ?SetPos@CFxShape@@QAEXMMM@Z
void CFxShape::SetPos(float fX, float fY, float fZ)
{
    CVector& rvWorldPos = m_vWorldPos;
    CVector& rvWorldDir = m_vWorldDir;
    CFxMatrix& rcMatrix = m_cMatrix;
    CVector& rvPos = m_vPos;
    rvPos.Set(fX, fY, fZ);

    // the steps of UpdateWorld
    rvWorldPos = m_vPos;
    rvWorldDir = m_vDir;
    m_cWorld = m_cFrame;
    m_cMatrix.Rotate(&m_vWorldPos);
    rcMatrix.Move(&m_vWorldPos);
    rcMatrix.TransformDir(&m_vWorldDir);
    for (int i = 0; i < ceFrameAxes; i++)
    {
        CVector* pvAxis = (CVector*)&((SMatrixRow*)&m_cWorld)[i].m_vAxis;
        m_cMatrix.TransformAxis(pvAxis, false);
    }
}

// FUNCTION: AOA_2_8_0 0x547480
// ?SetDir@CFxShape@@QAEXMMM@Z
void CFxShape::SetDir(float fX, float fY, float fZ)
{
    m_vDir.Set(fX, fY, fZ);
    m_vDir.Normalize();
    UpdateWorld();
}

// FUNCTION: AOA_2_8_0 0x5475f0
// ?Turn@CFxShape@@QAEXAAVCMatrix@@@Z
void CFxShape::Turn(CMatrix& rcMatrix)
{
    ((CFxMatrix&)rcMatrix).Rotate(&m_vDir);
    for (int i = 0; i < ceFrameAxes; i++)
        ((CFxMatrix&)rcMatrix).TurnAxis((CVector*)&((SMatrixRow*)&m_cFrame)[i].m_vAxis);
    UpdateWorld();
}

// the original calls it in Read; keep /Ob2 from inlining it
#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x547770
// ?SetMatrix@CFxShape@@QAEXPBVCMatrix@@@Z
void CFxShape::SetMatrix(const CMatrix* pcMatrix)
{
    m_cMatrix = *pcMatrix;
    UpdateWorld();
}
#pragma auto_inline(on)

#define FX_SHAPE_MAGIC          0x80d1da7a
#define FX_SHAPE_LIST_MAGIC     0x8d85da7a
#define FX_SHAPE_VERSION        0x10000

// FUNCTION: AOA_2_8_0 0x5478e0
// ?Read@CFxShape@@QAE_NPAVCDataStream@@@Z
bool CFxShape::Read(CDataStream* pcStream)
{
    unsigned int uMagic;
    pcStream->Read(uMagic);
    if (uMagic != FX_SHAPE_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    unsigned int uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != FX_SHAPE_VERSION)
    {
        pcStream->SkipBlock();
        return false;
    }
    unsigned int uSize;
    pcStream->Read(uSize);
    pcStream->Read((CXYZ_f&)m_vPos);
    pcStream->ReadDir((CXYZ_f&)m_vDir);
    m_vDir.NormalizeLen();
    const CVector& rvDir = m_vDir;
    m_cFrame.m_vUp = m_vDir;
    ((CVector&)m_cFrame.m_vDir).Set(-m_vDir.x, m_vDir.z, rvDir.y);
    ((CVector&)m_cFrame.m_vRight).Cross(m_cFrame.m_vUp, m_cFrame.m_vDir);
    pcStream->Read(m_fStrength);
    float fFalloff;
    pcStream->Read(fFalloff);
    if (fFalloff != 0.0f)
        m_vFalloff.SetAll(fFalloff);
    pcStream->Read((CXYZ_f&)m_vInner);
    pcStream->Read((CXYZ_f&)m_vOuter);
    pcStream->Read((CXYZ_f&)m_vUnk28);
    unsigned int uMinor = uVersion & 0xffff;
    if (uMinor >= 2)
        pcStream->Read(m_cName);
    if (uMinor >= 3)
        pcStream->Read((CXYZ_f&)m_vFalloff);
    if (uMinor >= 4)
    {
        unsigned int uCount;
        pcStream->Read(uCount);
        if (uCount)
        {
            m_cKeys.Set(uCount, NULL);
            pcStream->ReadData(m_cKeys.m_pacList, m_cKeys.m_uCount * sizeof(SFxKey));
        }
        else
            m_cKeys.RemoveAll();
    }
    else
    {
        m_cKeys.Empty();
        m_cKeys.Add(SFxKey(0.0f, m_fStrength));
    }
    SetMatrix(&m_cMatrix);
    return true;
}

// FUNCTION: AOA_2_8_0 0x547d60
// ?Read@CDataStream@@QAEXAAUCXYZ_f@@@Z

// reads the version; skips the rest of the block if it isn't ours (placeholder name)
static inline bool ReadVersion(CDataStream* pcStream, unsigned int& ruVersion)
{
    pcStream->Read(ruVersion);
    if ((ruVersion & 0xffff0000) != FX_SHAPE_VERSION)
    {
        pcStream->SkipBlock();
        return false;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x547df0
// ?Read@CFxShapeList@@QAE_NPAVCDataStream@@@Z
bool CFxShapeList::Read(CDataStream* pcStream)
{
    unsigned int uMagic;
    pcStream->Read(uMagic);
    if (uMagic != FX_SHAPE_LIST_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    unsigned int uVersion;
    if (!ReadVersion(pcStream, uVersion))
        return false;
    unsigned int uSize;
    pcStream->Read(uSize);
    unsigned int uCount;
    pcStream->Read(uCount);
    RemoveAll();
    for (unsigned int i = 0; i < uCount; i++)
    {
        AddShape()->Read(pcStream);
    }
    return true;
}

// TEMPLATE: AOA_2_8_0 0x5480f0
// ?AddNode@?$CLinkIDList@VCFxShape@@I@@QAEPAV?$CLinkIDNode@VCFxShape@@I@@XZ

// SYNTHETIC: AOA_2_8_0 0x548250
// ??_G?$CLinkIDNode@VCFxShape@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f56c
// class CLinkIDNode<CFxShape, unsigned int>

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x41ded0
// ?GetLengthSq@CVector@@QBEMXZ
// FUNCTION: AOA_2_8_0 0x5413c0
// ??1CFxShape@@QAE@XZ

// Folded with 0x5386c0 in the exe.
CFxShapeList::CFxShapeList()
{
    m_pcCurrent = NULL;
}
