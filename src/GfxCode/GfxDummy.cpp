#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxDummy.cpp"
// Placeholder items (original: D:\dv\aoa\src\GfxCode\GfxDummy.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxDummy.hpp"

// Lists of states copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<SDummyState>::CVarArray()
{
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = true;
}

// Mark and version of the stored form (placeholder names).
#define GFXDUMMY_DATAID     0x56356887
#define GFXDUMMY_VERSION    0x10003

// FUNCTION: AOA_2_8_0 0x50ed30
// ??0CGfxDummy@@QAE@ABVCStr@@@Z
CGfxDummy::CGfxDummy(const CStr& rcName)
    : m_cStates(true)
{
    SetType(ceTypeDummy);
    m_dwKind = 1;
    m_dwVariant = 0;
    memset(&m_sFlags, 0, sizeof(m_sFlags));
    m_dwScale = 0;
    m_dwShape = ceShapeBox;
    m_sSrc.Set(0, 0, 0, 0);
    m_sColor.Set(0xff, 0xff, 0xff, 0xff);
    m_fUnk244 = 0;
    m_dwPart = (DWORD)-1;
    m_cStageStates.SetSize(ceTSSCount);
    SetName(rcName);
}

// SYNTHETIC: AOA_2_8_0 0x50eea0
// ??_GCGfxDummy@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x50eec0
// ??1CGfxDummy@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x50ef60
// ?Copy@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::Copy(const CGfxDummy& rcOther)
{
    CGfxItemBase::Copy(rcOther);
    CopyData(rcOther);
}

// FUNCTION: AOA_2_8_0 0x50ef80
// ?CopyData@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::CopyData(const CGfxDummy& rcOther)
{
    m_dwKind = rcOther.m_dwKind;
    m_dwVariant = rcOther.m_dwVariant;
    m_sFlags = rcOther.m_sFlags;
    m_cObjName = rcOther.m_cObjName;
    m_cImage = rcOther.m_cImage;
    m_sSrc = rcOther.m_sSrc;
    m_sColor = rcOther.m_sColor;
    m_fUnk244 = rcOther.m_fUnk244;
    m_dwPart = rcOther.m_dwPart;
    m_dwScale = rcOther.m_dwScale;
    m_dwShape = rcOther.m_dwShape;
    m_cStageStates = rcOther.m_cStageStates;
    m_cStates = rcOther.m_cStates;
}

// FUNCTION: AOA_2_8_0 0x50f0d0
// ?Write@CGfxDummy@@UAEXAAVCDataStream@@@Z
void CGfxDummy::Write(CDataStream& rcStream)
{
    CGfxItemBase::Write(rcStream);
    rcStream.Write((uint32)GFXDUMMY_DATAID);
    rcStream.Write((uint32)GFXDUMMY_VERSION);
    rcStream.Write((uint32)m_dwKind);
    rcStream.Write((uint32)m_dwVariant);
    rcStream.WriteData(&m_sFlags, sizeof(m_sFlags));
    rcStream.Write(m_cObjName);
    rcStream.Write(m_cImage);
    rcStream.Write(m_sSrc);
    rcStream.Write(m_sColor);
    rcStream.Write(m_fUnk244);
    rcStream.Write((uint32)m_dwPart);
    uint32 uCount = m_cStageStates.GetCount();
    rcStream.Write(uCount);
    for (uint32 i = 0; i < uCount; i++)
    {
        uint32 uStates = m_cStageStates[i].GetCount();
        rcStream.Write(uStates);
        if (uStates)
            rcStream.WriteData(m_cStageStates[i].GetList(), m_cStageStates[i].GetCount() * sizeof(SDummyState));
    }
    uCount = m_cStates.GetCount();
    rcStream.Write(uCount);
    if (uCount)
        rcStream.WriteData(m_cStates.GetList(), m_cStates.GetCount() * sizeof(SDummyState));
    rcStream.Write((uint32)m_dwScale);
}

// FUNCTION: AOA_2_8_0 0x50f4e0
// ?Write@CDataStream@@QAEXABUSGfxColor@@@Z

// FUNCTION: AOA_2_8_0 0x50f560
// ?Read@CGfxDummy@@UAEXAAVCDataStream@@@Z
void CGfxDummy::Read(CDataStream& rcStream)
{
    CGfxItemBase::Read(rcStream);
    if (rcStream.GetReadLeft() < sizeof(uint32))
        return;
    if (*(uint32*)rcStream.GetReadPtr(0) != GFXDUMMY_DATAID)
        return;
    rcStream.Skip(sizeof(uint32));
    uint32 uVersion;
    rcStream.Read(uVersion);
#line 416
    if ((uVersion & 0xffff0000) != 0x10000)
        AOA_ASSERT(false);
    uint32 uMinor = uVersion & 0xffff;
    if (uMinor >= 1)
    {
        uint32 uTemp;
        rcStream.Read(uTemp);
        m_dwKind = uTemp;
        rcStream.Read((uint32&)m_dwVariant);
        rcStream.ReadData(&m_sFlags, sizeof(m_sFlags));
    }
    if (uMinor >= 2)
    {
        rcStream.Read(m_cObjName);
        rcStream.Read(m_cImage);
        rcStream.Read(m_sSrc);
        rcStream.Read(m_sColor);
        rcStream.Read(m_fUnk244);
        rcStream.Read(*(uint32*)&m_dwPart);
        uint32 uCount;
        rcStream.Read(uCount);
#line 443
        AOA_ASSERT(uCount == ceTSSCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            uint32 uStates;
            rcStream.Read(uStates);
            m_cStageStates[i].SetSize(uStates);
            if (uStates)
                rcStream.ReadData(m_cStageStates[i].GetList(), m_cStageStates[i].GetCount() * sizeof(SDummyState));
        }
        rcStream.Read(uCount);
        uint32 uStates = uCount;
        m_cStates.RemoveAll();
        m_cStates.AddNew(uStates);
        if (uCount)
            rcStream.ReadData(m_cStates.GetList(), m_cStates.GetCount() * sizeof(SDummyState));
    }
    if (uMinor >= 3)
    {
        uint32 uTemp;
        rcStream.Read(uTemp);
        m_dwScale = uTemp;
    }
}

// FUNCTION: AOA_2_8_0 0x50fa50
// ?Read@CDataStream@@QAEXAAUSGfxColor@@@Z

// FUNCTION: AOA_2_8_0 0x50fad0
// ?SetShape@CGfxDummy@@QAEXK@Z
void CGfxDummy::SetShape(DWORD dwShape)
{
    m_dwShape = dwShape;
    OnBoxChanged(m_cBox);
}

void CGfxDummy::OnBoxChanged(CGfxBox& rcBox)
{
}

// where it was hit, and the normal there in the dummy's own axes
static inline void SetHitPos(SGfxHit* psHit, const CVector& rvPos)
{
    psHit->m_vPos = rvPos;
}

static inline void SetHitNormal(SGfxHit* psHit, const CVector& rvNormal)
{
    psHit->m_vLocalNormal = rvNormal;
    psHit->m_vNormal = rvNormal;
}

// FUNCTION: AOA_2_8_0 0x50faf0
// ?HitTest@CGfxDummy@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxDummy::HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest)
{
    CVector vStart = rvStart;
    CVector vDir = rvDir;
    ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
    GetWorldMatrix()->TransformBack(&vDir, false);
    if (CGfxItemBase::HitTest(vStart, vDir, fMaxDist, pcTest))
    {
        if (pcTest->m_bList)
            return true;
        if (m_dwShape == ceShapeBox)
        {
            CVector vFrom;
            CVector vTo;
            vFrom = vStart;
            vTo = vStart + vDir * fMaxDist;
            if (m_cBox.CrossesLine(vTo, vFrom))
            {
                SGfxHit* psHit = &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1)];
                psHit->pcGfxItem = this;
                psHit->m_fDist = vStart.GetDistanceSq(m_cNode.GetPos());
                if (pcTest->m_bSpheres)
                    psHit->m_vPos = CVector(0, 0, 0);
                return true;
            }
        }
        else
        {
            CVector vHit;
            CVector vNormal;
            float fDist;
            if (m_dwShape == ceShapeMaxSphere)
            {
                fDist = m_cBox.HitSphere(&vHit, vStart, vDir, fMaxDist);
                vNormal.SetDiff(vHit, m_cBox.m_vCenter);
                float fLen = vNormal.GetLenDot();
                if (fLen > 0.0f)
                    vNormal.DivideBy(fLen);
            }
            else
            {
                fDist = m_cBox.HitEllipsoid(&vHit, vStart, vDir, fMaxDist, m_dwShape == ceShapeSphere);
                vNormal.SetDiff(vHit, m_cBox.m_vCenter);
                m_cBox.DivideBySize(&vNormal);
                float fLen = vNormal.GetLenDot();
                if (fLen > 0.0f)
                    vNormal.DivideBy(fLen);
            }
            if (fDist >= 0.0f)
            {
                SGfxHit* psHit = &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1)];
                psHit->pcGfxItem = this;
                psHit->m_fDist = fDist * fDist;
                if (pcTest->m_bSpheres)
                {
                    psHit->m_bHasPoint = true;
                    SetHitPos(psHit, vHit);
                    SetHitNormal(psHit, vNormal);
                    GetWorldMatrix()->Transform(&psHit->m_vNormal);
                }
                return true;
            }
        }
    }
    return false;
}

// Compiled from the headers (template members):
// TEMPLATE: AOA_2_8_0 0x50ff60
// ?Add@?$CVarArray@V?$CVarArray@USDummyState@@@@@@QAEIIPBV?$CVarArray@USDummyState@@@@@Z
// SYNTHETIC: AOA_2_8_0 0x5101c0
// ??_E?$CVarArray@USDummyState@@@@QAEPAXI@Z
