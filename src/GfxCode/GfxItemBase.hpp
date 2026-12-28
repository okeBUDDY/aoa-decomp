// The base of everything in the 3D scene: a named model node with bounds, a
// place under a parent item and what the last frame's view worked out about it
// (original: D:\dv\aoa\Src\GfxCode\GfxItemBase.cpp, 0x4F8A70-0x4FAE69).
// The original's names here: m_pcParent, ceLinkItemParent and psRect.
#ifndef GFXITEMBASE_HPP
#define GFXITEMBASE_HPP

#include "DataStream.hpp"
#include "Dx7Api.hpp"
#include "GfxBox.hpp"
#include "GfxKtx.hpp"
#include "GfxNamed.hpp"
#include "LifeLinker.hpp"
#include "Rect.hpp"
#include "Str.hpp"

#define MAX_VIEW_ANGLE 0.89605206f  // 51 degrees from the view's axis

class CGfxItemBase;

// The values an item stores with its links.
enum EItemLink { ceLinkItemParent = 0x51870001, ceLinkItemChild = 0x51870002 };

// A point on the screen.
struct SGfxPoint {
  float x, y;

  void Set(float fX, float fY) {
    x = fX;
    y = fY;
  }
};

// An item that a ray hit (0x30 bytes).
struct SGfxHit {
  SGfxHit() {
    pcGfxItem = NULL;
    m_bHasPoint = false;
    m_fDist = 0;
  }

  CGfxItemBase* pcGfxItem;  // +0x00
  bool m_bHasPoint;         // the next three are filled in
  float m_fDist;            // +0x08
  CVector m_vLocalNormal;   // +0x0C in the item's axes
  CVector m_vNormal;        // +0x18
  CVector m_vPos;           // +0x24 in the item's axes
};

// What to look for along a ray, and what was found.
class CGfxHitTest {
 public:
  CGfxHitTest();               // 0x4F8C90
  bool IsSkipped(DWORD dwId);  // 0x4F8CE0
  bool WantsDetails() const { return m_bDetails; }
  bool IsSpheresOnly() const { return m_bSpheresOnly; }
  bool IsEllipsoid() const { return m_bEllipsoid; }
  bool IsMeshes() const { return m_bMeshes; }
  bool IsDummies() const { return m_bDummies; }
  void SetMeshes(bool b) { m_bMeshes = b; }
  void SetDummies(bool b) { m_bDummies = b; }

  // +0x00 fill in where each item is hit; with m_bSpheresOnly nothing is put
  // into the list without it
  bool m_bDetails;
  bool m_bSpheresOnly;  // +0x01 the bounding spheres are enough
  bool m_bEllipsoid;    // the item's box as an ellipsoid is enough
  float m_fBoxRadius;   // +0x04 of a mesh smaller than that the box is enough
  float m_fRadius;      // +0x08 of the ray
  union {
    DWORD m_dwKinds;
    struct {
      DWORD m_bMeshes : 1;   // look through the meshes
      DWORD m_bDummies : 1;  // and the dummies
    };
  };
  bool m_bFirstOnly;                  // stop at the first item that is hit
  CVarArray<SGfxHit> m_cHitItemList;  // +0x14
  CVarArray<DWORD> m_cSkipIds;        // +0x28
};

// VTABLE: AOA_2_8_0 0x59ECBC
class CGfxItemBase : public CLifeLinker, public CGfxNamed {
 public:
  enum EType {
    ceTypeNone = 0,
    ceTypeMesh = 1,
    ceTypeDummy = 2,
    ceTypeCam = 4,
    ceTypeLight = 8,
    ceTypeObj = 16
  };

  // the values of the links with a Direct3D mesh (the first is the original's)
  enum EMeshLink {
    ceLinkGfxItemBase = 0x51870005,  // from the mesh to its item
    ceLinkDxMesh = 0x51870007,       // from the item to its mesh
    ceLinkPlaceItem =
        0x5187000A  // from the mesh to the item whose place it is drawn at
  };

  CGfxItemBase();           // 0x4F8D10
  virtual ~CGfxItemBase();  // 0x4F8EC0, slot 3
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);  // 0x4F9370
  // a new frame: moves the node on and forgets what was worked out
  virtual bool SetTime(DWORD dwTime);         // 0x4F9330, slot 4
  virtual void Write(CDataStream& rcStream);  // 0x4FA5B0
  virtual void Read(CDataStream& rcStream);   // 0x4FA900
  // whether a ray from rvStart, given from this item, along rvDir hits the
  // bounding sphere within fMaxDist
  virtual bool HitTest(const CVector& rvStart, const CVector& rvDir,
                       float fMaxDist, CGfxHitTest* pcTest);  // 0x4FA3F0
  virtual void OnBoxChanged(CGfxBox& rcBox) {}  // 0x44E7F0, slot 8

  void Copy(const CGfxItemBase& rcOther);  // 0x4F9030
  void SetName(const CStr& rcName) {
    if (!rcName.IsEmpty()) m_cName = rcName;
  }
  void SetType(EType eType);  // 0x4F9180
  CLifeLinker* GetMeshLink() { return GetLinkByData(ceLinkDxMesh); }
  bool IsMesh() const { return m_eType == ceTypeMesh; }
  const CVector& GetPos() { return (const CVector&)m_cNode.m_cFrame.m_vPos; }
  float GetRadius() const { return m_fRadius; }
  float GetDist() const { return m_fDist; }
  const CVector& GetVelocity() const { return m_cNode.m_vVelocity; }
  bool IsDrawn();  // 0x4F9220
#if AOA_VERSION >= AOA_2_9_2
  bool IsEnabled() const { return m_bEnabled; }
#endif
  void SetSizeLimits(float fMin, float fMax);  // 0x4F9250
  void SetBox(const CGfxBox& rcBox);           // 0x4F9270
  void SetEnabled(bool bEnabled);              // 0x4F9320
  void SetParent(CGfxItemBase* pcParent);      // 0x4F9390
  // in the world's axes, kept until the next frame
  D3DVECTOR* GetWorldPos();  // 0x4F95D0
  const CVector& GetWorldPosRef() { return *(CVector*)GetWorldPos(); }
  CMatrix* GetWorldMatrix();     // 0x4F9660
  CGfxItemBase* GetTopParent();  // 0x4B8F90 the outermost item
  D3DVECTOR* GetWorldDir();      // 0x4F96C0
  const CVector& GetWorldDirRef() { return *(CVector*)GetWorldDir(); }
  // from the world's axes to the item's: a direction, and a point
  void ToLocalDir(float* pfX, float* pfY, float* pfZ);  // 0x4F9790
  void ToLocalPos(float* pfX, float* pfY, float* pfZ);  // 0x4F9840
  void SetPos(float fX, float fY, float fZ);            // 0x4F9A60
  void SetPos(const D3DVECTOR* pvPos);                  // 0x4F9A90
  // on by its velocity
  void Move(float fTime) {
    CVector vVelocity = m_cNode.m_vVelocity;
    CVector vMove = vVelocity * fTime;
    CVector vPos(vMove.x + m_cNode.m_cFrame.m_vPos.x,
                 vMove.y + m_cNode.m_cFrame.m_vPos.y,
                 vMove.z + m_cNode.m_cFrame.m_vPos.z);
    SetPos(&vPos);
  }
  void SetVisible(bool bVisible);  // 0x4F9AC0 also the mesh items under it
  void SetItemVisible(bool bVisible) {
    m_bVisible = bVisible;
  }  // this item alone
  // checks a size on the screen (the last one, if negative) against the limits
#if AOA_VERSION >= AOA_2_9_2
  bool IsSizeInLimits(float fSize);
#endif
  void CheckSize(float fSize);  // 0x4F9B40
  // how the item looks from pcViewer
  void UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView);  // 0x4F9BB0
  // the box on the screen; false when it is too near
  bool GetScreenRect(SRect* psRect, SGfxPoint* pvCenter,
                     CDx7Api::SView* pView);  // 0x4F9F20

  static float Abs(float f) { return f > 0.0f ? f : -f; }
  static bool IsAngleInView(float fAngle) {
    if (fAngle <= MAX_VIEW_ANGLE) return true;
    return false;
  }
#if AOA_VERSION < AOA_2_9_2
  bool IsSizeInLimits(float fSize) {
    if (fSize < 0.0f) return m_fSize >= m_fMinSize && m_fSize < m_fMaxSize;
    return fSize >= m_fMinSize && fSize < m_fMaxSize;
  }
#endif

  // +0x20 m_cName
  CGfxKtx m_cNode;           // +0x2C
  CGfxBox m_cBox;            // +0x108
  EType m_eType;             // +0x134
  CStr m_cText;              // +0x138
  CGfxItemBase* m_pcParent;  // +0x144
  int m_iItemId;             // +0x148
  DWORD m_dwShield;     // +0x14C a shield dummy: its number in DxCapShipMesh
  bool m_bEnabled;      // +0x150
  bool m_bVisible;      // +0x151
  bool m_bSizeOk;       // +0x152
  bool m_bInView;       // +0x153
  bool m_bInRange;      // +0x154
  CVector m_vToItem;    // +0x158 from the viewer, one long
  float m_fRadius;      // +0x164
  float m_fDist;        // +0x168 from the viewer
  float m_fEdgeDist;    // +0x16C the same to the bounding sphere
  float m_fEdgeCos;     // +0x170 of the angle to the sphere's edge
  float m_fCos;         // +0x174 of the angle to the middle
  float m_fDepth;       // +0x178
  float m_fSize;        // +0x17C on the screen
  float m_fMinSize;     // +0x180
  float m_fMaxSize;     // +0x184
  bool m_bViewed;       // +0x188
  bool m_bWorldPos;     // +0x189 m_vWorldPos is up to date
  CVector m_vWorldPos;  // +0x18C
  bool m_bWorldDir;     // +0x198
  CVector m_vWorldDir;  // +0x19C
  CMatrix m_cWorld;     // +0x1A8
  bool m_bWorld;        // +0x1E8
  bool m_bScreen;       // +0x1E9 the next three are up to date
  SGfxPoint m_vScreen;  // +0x1EC
  SRect m_sScreen;      // +0x1F4

  static int s_iNextId;  // 0x5DBE2C
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CGfxItemBaseSizeCheck[sizeof(CGfxItemBase) == 0x204u ? 1 : -1];
#endif

// A camera in a model, as 3D Studio saves it (0x4F8A70-0x4F8C81). The members
// of SData are named after the words that build 2.7.1 writes for them when it
// logs an object (0x581D60, "Camera Objects[%d]:"). The game uses only the
// target.
// VTABLE: AOA_2_8_0 0x59EC94
class CGfxCam : public CGfxItemBase {
 public:
  struct SData {
    CVector m_vTarget;
    // the bank angle, the focal length, the near and the far plane; one list,
    // since each name more here turns functions in other files
    float m_afLens[4];
  };

  CGfxCam(const CStr& rcName = CStr(""));      // 0x4F8A70
  virtual ~CGfxCam();                          // 0x4F8B10
  CGfxCam& operator=(const CGfxCam& rcOther);  // 0x4F8B20
  virtual void Write(CDataStream& rcStream);   // 0x4F8B50
  virtual void Read(CDataStream& rcStream);    // 0x4F8BF0

  SData m_sData;  // +0x204
};

#endif
