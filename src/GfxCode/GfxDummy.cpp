#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxDummy.cpp"
// Placeholder items (original: D:\dv\aoa\src\GfxCode\GfxDummy.cpp).
#include "GfxDummy.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define DEFAULT_LOGO_COLOR 0xFFu, 0xFFu, 0xFFu, 0xFFu
// what each version added to the file
#define DUMMY_VER_KIND 1u
#define DUMMY_VER_IMAGE 2u
#define DUMMY_VER_SCALE 3u

// Lists of states copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<SDummyState>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}

// Mark and version of the stored form.
#define GFXDUMMY_DATAID 0x56356887u
#define GFXDUMMY_VERSION 0x10003u

// FUNCTION: AOA_2_8_0 0x50ED30
// ??0CGfxDummy@@QAE@ABVCStr@@@Z
CGfxDummy::CGfxDummy(const CStr& rcName) : m_cStates(true) {
  SetType(ceTypeDummy);
  m_dwKind = 1u;
  m_dwVariant = 0u;
  memset(&m_sFlags, 0, sizeof(m_sFlags));
  m_dwScale = 0u;
  m_dwShape = ceShapeBox;
  m_sSrc.Set(0, 0, 0, 0);
  m_sColor.Set(DEFAULT_LOGO_COLOR);
  m_fUnusedLogoSize = 0;
  m_uPart = (uint32)-1;
  m_cStageStates.SetSize(ceTSSCount);
  SetName(rcName);
}

// SYNTHETIC: AOA_2_8_0 0x50EEA0
// ??_GCGfxDummy@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x50EEC0
// ??1CGfxDummy@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x50EF60
// ?Copy@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::Copy(const CGfxDummy& rcOther) {
  CGfxItemBase::Copy(rcOther);
  CopyData(rcOther);
}

// FUNCTION: AOA_2_8_0 0x50EF80
// ?CopyData@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::CopyData(const CGfxDummy& rcOther) {
  m_dwKind = rcOther.m_dwKind;
  m_dwVariant = rcOther.m_dwVariant;
  m_sFlags = rcOther.m_sFlags;
  m_cObjName = rcOther.m_cObjName;
  m_cImage = rcOther.m_cImage;
  m_sSrc = rcOther.m_sSrc;
  m_sColor = rcOther.m_sColor;
  m_fUnusedLogoSize = rcOther.m_fUnusedLogoSize;
  m_uPart = rcOther.m_uPart;
  m_dwScale = rcOther.m_dwScale;
  m_dwShape = rcOther.m_dwShape;
  m_cStageStates = rcOther.m_cStageStates;
  m_cStates = rcOther.m_cStates;
}

// FUNCTION: AOA_2_8_0 0x50F0D0
// ?Write@CGfxDummy@@UAEXAAVCDataStream@@@Z
void CGfxDummy::Write(CDataStream& rcStream) {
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
  rcStream.Write(m_fUnusedLogoSize);
  rcStream.Write(m_uPart);
  uint32 uCount = m_cStageStates.GetCount();
  rcStream.Write(uCount);
  for (uint32 i = 0u; i < uCount; i++) {
    uint32 uStates = m_cStageStates[i].GetCount();
    rcStream.Write(uStates);
    if (uStates)
      rcStream.WriteData(m_cStageStates[i].GetList(),
                         m_cStageStates[i].GetCount() * sizeof(SDummyState));
  }
  uCount = m_cStates.GetCount();
  rcStream.Write(uCount);
  if (uCount)
    rcStream.WriteData(m_cStates.GetList(),
                       m_cStates.GetCount() * sizeof(SDummyState));
  rcStream.Write((uint32)m_dwScale);
}

// FUNCTION: AOA_2_8_0 0x50F4E0
// ?Write@CDataStream@@QAEXABUSGfxColor@@@Z

// FUNCTION: AOA_2_8_0 0x50F560
// ?Read@CGfxDummy@@UAEXAAVCDataStream@@@Z
void CGfxDummy::Read(CDataStream& rcStream) {
  CGfxItemBase::Read(rcStream);
  // older files have no data of their own for it
  if (rcStream.GetReadLeft() < sizeof(uint32)) return;
  if (*(uint32*)rcStream.GetReadPtr(0) != GFXDUMMY_DATAID) return;
  rcStream.Skip(sizeof(uint32));
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(GFXDUMMY_VERSION))
#line 417
    AOA_ASSERT(false);
  // later versions added more at the end
  uint32 uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= DUMMY_VER_KIND) {
    uint32 uKind;
    rcStream.Read(uKind);
    m_dwKind = uKind;
    rcStream.Read((uint32&)m_dwVariant);
    rcStream.ReadData(&m_sFlags, sizeof(m_sFlags));
  }
  if (uMinor >= DUMMY_VER_IMAGE) {
    rcStream.Read(m_cObjName);
    rcStream.Read(m_cImage);
    rcStream.Read(m_sSrc);
    rcStream.Read(m_sColor);
    rcStream.Read(m_fUnusedLogoSize);
    rcStream.Read(m_uPart);
    // the states for each texture stage, then the general ones
    uint32 uCount;
    rcStream.Read(uCount);
#line 443
    AOA_ASSERT(uCount == ceTSSCount);
    for (uint32 i = 0u; i < uCount; i++) {
      uint32 uStates;
      rcStream.Read(uStates);
      m_cStageStates[i].SetSize(uStates);
      if (uStates)
        rcStream.ReadData(m_cStageStates[i].GetList(),
                          m_cStageStates[i].GetCount() * sizeof(SDummyState));
    }
    rcStream.Read(uCount);
    uint32 uStates = uCount;
    m_cStates.RemoveAll();
    m_cStates.AddNew(uStates);
    if (uCount)
      rcStream.ReadData(m_cStates.GetList(),
                        m_cStates.GetCount() * sizeof(SDummyState));
  }
  if (uMinor >= DUMMY_VER_SCALE) {
    uint32 uScale;
    rcStream.Read(uScale);
    m_dwScale = uScale;
  }
}

// FUNCTION: AOA_2_8_0 0x50FA50
// ?Read@CDataStream@@QAEXAAUSGfxColor@@@Z

// FUNCTION: AOA_2_8_0 0x50FAD0
// ?SetShape@CGfxDummy@@QAEXK@Z
void CGfxDummy::SetShape(DWORD dwShape) {
  m_dwShape = dwShape;
  OnBoxChanged(m_cBox);
}

void CGfxDummy::OnBoxChanged(CGfxBox& rcBox) {}

// where it was hit, and the normal there in the dummy's own axes
static inline void SetHitPos(SGfxHit* psHit, const CVector& rvPos) {
  psHit->m_vPos = rvPos;
}

// the way out of the surface that was hit, for the item and for the world
static inline void SetHitNormal(SGfxHit* psHit, const CVector& rvNormal) {
  psHit->m_vLocalNormal = rvNormal;
  psHit->m_vNormal = rvNormal;
}

// FUNCTION: AOA_2_8_0 0x50FAF0
// ?HitTest@CGfxDummy@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxDummy::HitTest(const CVector& rvStart, const CVector& rvDir,
                        float fMaxDist, CGfxHitTest* pcTest) {
  // the line as the dummy sees it
  CVector vStart = rvStart;
  CVector vDir = rvDir;
  ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
  GetWorldMatrix()->TransformBack(&vDir, false);
  if (CGfxItemBase::HitTest(vStart, vDir, fMaxDist, pcTest)) {
    if (pcTest->m_bSpheresOnly) return true;
    // a box: only whether it is hit; the distance is that of its middle
    if (m_dwShape == ceShapeBox) {
      CVector vFrom;
      CVector vTo;
      vFrom = vStart;
      vTo = vStart + vDir * fMaxDist;
      if (m_cBox.CrossesLine(vTo, vFrom)) {
        SGfxHit* psHit = &pcTest->m_cHitItemList
                              .m_pacList[pcTest->m_cHitItemList.AddNew(1u)];
        psHit->pcGfxItem = this;
        psHit->m_fDist = vStart.GetDistanceSq(m_cNode.GetPos());
        if (pcTest->m_bDetails) psHit->m_vPos = CVector(0, 0, 0);
        return true;
      }
    } else {
      // a ball, or one that is stretched to fill the box: also where it is hit
      CVector vHit;
      CVector vNormal;
      float fDist;
      if (m_dwShape == ceShapeMaxSphere) {
        fDist = m_cBox.HitSphere(&vHit, vStart, vDir, fMaxDist);
        vNormal.SetDiff(vHit, m_cBox.m_vCenter);
        float fLen = vNormal.GetLenDot();
        if (fLen > 0.0f) vNormal.DivideBy(fLen);
      } else {
        fDist = m_cBox.HitEllipsoid(&vHit, vStart, vDir, fMaxDist,
                                    m_dwShape == ceShapeSphere);
        vNormal.SetDiff(vHit, m_cBox.m_vCenter);
        m_cBox.DivideBySize(&vNormal);
        float fLen = vNormal.GetLenDot();
        if (fLen > 0.0f) vNormal.DivideBy(fLen);
      }
      if (fDist >= 0.0f) {
        SGfxHit* psHit = &pcTest->m_cHitItemList
                              .m_pacList[pcTest->m_cHitItemList.AddNew(1u)];
        psHit->pcGfxItem = this;
        psHit->m_fDist = fDist * fDist;
        if (pcTest->m_bDetails) {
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
// TEMPLATE: AOA_2_8_0 0x50FF60
// ?Add@?$CVarArray@V?$CVarArray@USDummyState@@@@@@QAEIIPBV?$CVarArray@USDummyState@@@@@Z
// SYNTHETIC: AOA_2_8_0 0x5101C0
// ??_E?$CVarArray@USDummyState@@@@QAEPAXI@Z
