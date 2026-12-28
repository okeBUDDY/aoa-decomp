// Placeholder items (original: D:\dv\aoa\src\GfxCode\GfxDummy.cpp).
#include "GfxDummy.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 277 "D:\\dv\\aoa\\src\\GfxCode\\GfxDummy.cpp"

#define DEFAULT_LOGO_COLOR 0xFFu, 0xFFu, 0xFFu, 0xFFu
// what each version added to the file
#define DUMMY_VER_KIND 1u
#define DUMMY_VER_IMAGE 2u
#define DUMMY_VER_SCALE 3u
#define DUMMY_VER_VALUES 4u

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
#if AOA_VERSION >= AOA_2_9_2
#define GFXDUMMY_VERSION 0x10004u
#else
#define GFXDUMMY_VERSION 0x10003u
#endif

// FUNCTION: AOA_2_8_0 0x50ED30
// ??0CGfxDummy@@QAE@ABVCStr@@@Z
CGfxDummy::CGfxDummy(const CStr& rcName) : m_cStates(true) {
  SetType(ceTypeDummy);
#if AOA_VERSION < AOA_2_9_2
  m_dwCategory = 1u;
  m_dwVariant = 0u;
#endif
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

// FUNCTION: AOA_2_9_2 0x54E520
// ?SetValue@?$CNamedValues@K@@QAEXPBDK@Z
// FUNCTION: AOA_2_9_2 0x54E5D0
// ?Read@?$CNamedValues@K@@QAEXAAVCDataStream@@@Z

// FUNCTION: AOA_2_8_0 0x50EF60
// ?Copy@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::Copy(const CGfxDummy& rcOther) {
  CGfxItemBase::Copy(rcOther);
  CopyData(rcOther);
}

// FUNCTION: AOA_2_8_0 0x50EF80
// ?CopyData@CGfxDummy@@QAEXABV1@@Z
void CGfxDummy::CopyData(const CGfxDummy& rcOther) {
#if AOA_VERSION >= AOA_2_9_2
  *(CNamedValues<DWORD>*)this = rcOther;
#else
  m_dwCategory = rcOther.m_dwCategory;
  m_dwVariant = rcOther.m_dwVariant;
#endif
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
#if AOA_VERSION >= AOA_2_9_2
  // the category and the variant stood here
  rcStream.Write((uint32)0u);
  rcStream.Write((uint32)0u);
#else
  rcStream.Write((uint32)m_dwCategory);
  rcStream.Write((uint32)m_dwVariant);
#endif
  rcStream.WriteData(&m_sFlags, sizeof(m_sFlags));
  rcStream.Write(m_cObjName);
  rcStream.Write(m_cImage);
  rcStream.Write(m_sSrc);
  rcStream.Write(m_sColor);
  rcStream.Write(m_fUnusedLogoSize);
  rcStream.Write(m_uPart);
  uint32 uCount = m_cStageStates.GetCount();
  rcStream.Write(uCount);
  if (uCount > 0u) {
    for (uint32 i = 0u; i < uCount; i++) {
      uint32 uStates = m_cStageStates[i].GetCount();
      rcStream.Write(uStates);
      if (uStates)
        rcStream.WriteData(m_cStageStates[i].GetList(),
                           m_cStageStates[i].GetCount() * sizeof(SDummyState));
    }
  }
  uCount = m_cStates.GetCount();
  rcStream.Write(uCount);
  if (uCount)
    rcStream.WriteData(m_cStates.GetList(),
                       m_cStates.GetCount() * sizeof(SDummyState));
  rcStream.Write((uint32)m_dwScale);
#if AOA_VERSION >= AOA_2_9_2
  CNamedValues<DWORD>::Write(rcStream);
#endif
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
    AOA_ASSERT(false);
  // later versions added more at the end
  uint32 uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= DUMMY_VER_KIND) {
    uint32 uKind;
    rcStream.Read(uKind);
#if AOA_VERSION >= AOA_2_9_2
    SetValue(DUMMY_CATEGORY, uKind);
    rcStream.Skip(sizeof(uint32));  // a turret's variant
#else
    m_dwCategory = uKind;
    rcStream.Read((uint32&)m_dwVariant);
#endif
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
#if AOA_VERSION >= AOA_2_9_2
    m_cStates.SetSize(uStates);
#else
    m_cStates.RemoveAll();
    m_cStates.AddNew(uStates);
#endif
    if (uCount)
      rcStream.ReadData(m_cStates.GetList(),
                        m_cStates.GetCount() * sizeof(SDummyState));
  }
  if (uMinor >= DUMMY_VER_SCALE) {
    uint32 uScale;
    rcStream.Read(uScale);
    m_dwScale = uScale;
  }
#if AOA_VERSION >= AOA_2_9_2
  if (uMinor >= DUMMY_VER_VALUES) CNamedValues<DWORD>::Read(rcStream);
#endif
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

// Whether a ray hits the dummy's shape, a box or a ball; adds the hit to the
// list of pcTest.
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

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x54E240
// ??0?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE@ABU?$less@VCStr@@@1@_NABV?$allocator@K@1@@Z
// TEMPLATE: AOA_2_9_2 0x54E3A0
// ?_Copy@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEXABV12@@Z
// TEMPLATE: AOA_2_9_2 0x54E490
// ?_Copy@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEPAU_Node@12@PAU312@0@Z
// TEMPLATE: AOA_2_9_2 0x54E6D0
// ?_Construct@std@@YAXPAU?$pair@$$CBVCStr@@K@1@ABU21@@Z
// TEMPLATE: AOA_2_9_2 0x54E730
// ?insert@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE?AU?$pair@Viterator@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@_N@2@ABU?$pair@$$CBVCStr@@K@2@@Z
// TEMPLATE: AOA_2_9_2 0x54E9D0
// ?_Lrotate@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEXPAU_Node@12@@Z
// TEMPLATE: AOA_2_9_2 0x54EA30
// ?_Rrotate@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEXPAU_Node@12@@Z
// TEMPLATE: AOA_2_9_2 0x54EA90
// ?_Buynode@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEPAU_Node@12@PAU312@W4_Redbl@12@@Z
// TEMPLATE: AOA_2_9_2 0x54EAB0
// ?_Insert@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBVCStr@@K@2@@Z
// TEMPLATE: AOA_2_9_2 0x54ED10
// ?_Dec@const_iterator@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAEXXZ
// TEMPLATE: AOA_2_9_2 0x54E270
// ?erase@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE?AViterator@12@V312@0@Z
// TEMPLATE: AOA_2_9_2 0x54E320
// ?_Init@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEXXZ
// SYNTHETIC: AOA_2_9_2 0x54EF60
// ??_ECGfxDummy@@WCAE@AEPAXI@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxDummySizeCheck[sizeof(CGfxDummy) == 0x2C8u ? 1 : -1];
#endif
