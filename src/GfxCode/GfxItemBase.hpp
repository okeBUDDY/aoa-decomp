// The base of everything in the 3D scene: a named model node with bounds, a
// place under a parent item and what the last frame's view worked out about it
// (original: D:\dv\aoa\Src\GfxCode\GfxItemBase.cpp, 0x4f8a70-0x4fae69).
// Placeholder names, except m_pcParent, ceLinkItemParent and psRect.
#ifndef GFXITEMBASE_HPP
#define GFXITEMBASE_HPP

#include "LifeLinker.hpp"
#include "Str.hpp"
#include "GfxNamed.hpp"
#include "Rect.hpp"
#include "Dx7Api.hpp"
#include "GfxKtx.hpp"
#include "DataStream.hpp"
#include "GfxBox.hpp"

class CGfxItemBase;

// The values an item stores with its links.
enum EItemLink
{
    ceLinkItemParent = 0x51870001,
    ceLinkItemChild  = 0x51870002
};

// A point on the screen.
struct SGfxPoint
{
    float x, y;

    void Set(float fX, float fY)
    {
        x = fX;
        y = fY;
    }
};

// An item that a ray hit (0x30 bytes).
struct SGfxHit
{
    SGfxHit()
    {
        pcGfxItem = NULL;
        m_bHasPoint = false;
        m_fDist = 0;
    }

    CGfxItemBase* pcGfxItem;     // +0x00
    bool          m_bHasPoint;  // the next three are filled in
    float         m_fDist;      // +0x08
    D3DVECTOR     m_vLocalNormal;   // +0x0c in the item's axes
    D3DVECTOR     m_vNormal;    // +0x18
    D3DVECTOR     m_vPos;       // +0x24 in the item's axes
};

// What to look for along a ray, and what was found.
class CGfxHitTest
{
public:
    CGfxHitTest();                  // 0x4f8c90
    bool IsSkipped(DWORD dwId);     // 0x4f8ce0
    bool IsSpheres() const { return m_bSpheres; }
    bool IsList() const { return m_bList; }
    bool IsEllipsoid() const { return m_bEllipsoid; }
    bool IsMeshes() const { return m_bMeshes; }
    bool IsDummies() const { return m_bDummies; }
    void SetMeshes(bool b) { m_bMeshes = b; }
    void SetDummies(bool b) { m_bDummies = b; }

    bool               m_bSpheres;  // +0x00 the bounding spheres are enough
    bool               m_bList;     // +0x01 fill in m_cHitItemList
    bool               m_bEllipsoid;    // the item's box as an ellipsoid is enough
    float              m_fMaxDist;  // +0x04
    float              m_fRadius;   // +0x08 of the ray
    union
    {
        DWORD          m_dwKinds;
        struct
        {
            DWORD      m_bMeshes : 1;       // look through the meshes
            DWORD      m_bDummies : 1;      // and the dummies
        };
    };
    bool               m_bFirstOnly;    // stop at the first item that is hit
    CVarArray<SGfxHit> m_cHitItemList;     // +0x14
    CVarArray<DWORD>   m_cSkipIds;  // +0x28
};

// VTABLE: AOA_2_8_0 0x59ecbc
class CGfxItemBase : public CLifeLinker, public CGfxNamed
{
public:
    enum EType
    {
        ceTypeNone  = 0,
        ceTypeMesh  = 1,
        ceTypeDummy = 2,
        ceTypeBox   = 4,
        ceTypeLight = 8,
        ceTypeObj   = 16
    };

    // the values of the links with a Direct3D mesh (the first is the original's)
    enum EMeshLink
    {
        ceLinkGfxItemBase = 0x51870005,     // from the mesh to its item
        ceLinkDxMesh      = 0x51870007,     // from the item to its mesh
        ceLinkPlaceItem   = 0x5187000a      // from the mesh to the item whose place it is drawn at
    };

    CGfxItemBase();                                 // 0x4f8d10
    virtual ~CGfxItemBase();                        // 0x4f8ec0, slot 3
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);  // 0x4f9370
    // a new frame: moves the node on and forgets what was worked out
    virtual bool SetTime(DWORD dwTime);             // 0x4f9330, slot 4
    virtual void Write(CDataStream& rcStream);      // 0x4fa5b0
    virtual void Read(CDataStream& rcStream);       // 0x4fa900
    // whether a ray from rvStart, given from this item, along rvDir hits the
    // bounding sphere within fMaxDist
    virtual bool HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest);  // 0x4fa3f0
    virtual void OnBoxChanged(CGfxBox& rcBox) {}    // 0x44e7f0, slot 8

    void Copy(const CGfxItemBase& rcOther);         // 0x4f9030
    void SetName(const CStr& rcName) { if (!rcName.IsEmpty()) m_cName = rcName; }
    void SetType(EType eType);                      // 0x4f9180
    CLifeLinker* GetMeshLink() { return FindLink(ceLinkDxMesh); }
    bool IsMesh() const { return m_eType == ceTypeMesh; }
    const CVector& GetPos() { return *(CVector*)&m_cNode.m_cFrame.m_vPos; }
    float GetRadius() const { return m_fRadius; }
    float GetDist() const { return m_fDist; }
    const CVector& GetVelocity() const { return m_cNode.m_vVelocity; }
    bool IsDrawn();                                 // 0x4f9220
    void SetSizeLimits(float fMin, float fMax);     // 0x4f9250
    void SetBox(const CGfxBox& rcBox);              // 0x4f9270
    void SetEnabled(bool bEnabled);                 // 0x4f9320
    void SetParent(CGfxItemBase* pcParent);         // 0x4f9390
    // in the world's axes, kept until the next frame
    D3DVECTOR* GetWorldPos();                       // 0x4f95d0
    const CVector& GetWorldPosRef() { return *(CVector*)GetWorldPos(); }
    CMatrix* GetWorldMatrix();                      // 0x4f9660
    CGfxItemBase* GetTopParent();                   // 0x4b8f90 the outermost item (placeholder name)
    D3DVECTOR* GetWorldDir();                       // 0x4f96c0
    const CVector& GetWorldDirRef() { return *(CVector*)GetWorldDir(); }
    // from the world's axes to the item's: a direction, and a point
    void ToLocalDir(float* pfX, float* pfY, float* pfZ);   // 0x4f9790
    void ToLocalPos(float* pfX, float* pfY, float* pfZ);   // 0x4f9840
    void SetPos(float fX, float fY, float fZ);      // 0x4f9a60
    void SetPos(const D3DVECTOR* pvPos);            // 0x4f9a90
    // on by its velocity
    void Move(float fTime)
    {
        CVector vVelocity = m_cNode.m_vVelocity;
        CVector vMove = vVelocity * fTime;
        CVector vPos(vMove.x + m_cNode.m_cFrame.m_vPos.x, vMove.y + m_cNode.m_cFrame.m_vPos.y, vMove.z + m_cNode.m_cFrame.m_vPos.z);
        SetPos(&vPos);
    }
    void SetVisible(bool bVisible);                 // 0x4f9ac0 also the mesh items under it
    void SetItemVisible(bool bVisible) { m_bVisible = bVisible; }   // this item alone
    // checks a size on the screen (the last one, if negative) against the limits
    void CheckSize(float fSize);                    // 0x4f9b40
    // how the item looks from pcViewer
    void UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView);   // 0x4f9bb0
    // the box on the screen; false when it is too near
    bool GetScreenRect(SRect* psRect, SGfxPoint* pvCenter, CDx7Api::SView* pView);   // 0x4f9f20

    static float Abs(float f) { return f > 0.0f ? f : -f; }
    static bool IsAngleInView(float fAngle)
    {
        if (fAngle <= 0.89605206f)
            return true;
        return false;
    }
    bool IsSizeInLimits(float fSize)
    {
        if (fSize < 0.0f)
            return m_fSize >= m_fMinSize && m_fSize < m_fMaxSize;
        return fSize >= m_fMinSize && fSize < m_fMaxSize;
    }

                                    // +0x20 m_cName
    CGfxKtx   m_cNode;              // +0x2c
    CGfxBox   m_cBox;               // +0x108
    EType     m_eType;              // +0x134
    CStr      m_cText;              // +0x138
    CGfxItemBase* m_pcParent;       // +0x144
    int       m_iItemId;            // +0x148
    DWORD     m_dwShield;           // +0x14c a shield dummy: its number in DxCapShipMesh
    bool      m_bEnabled;           // +0x150
    bool      m_bVisible;           // +0x151
    bool      m_bSizeOk;            // +0x152
    bool      m_bInView;            // +0x153
    bool      m_bInRange;           // +0x154
    CVector   m_vToItem;            // +0x158 from the viewer, one long
    float     m_fRadius;            // +0x164
    float     m_fDist;              // +0x168 from the viewer
    float     m_fEdgeDist;          // +0x16c the same to the bounding sphere
    float     m_fEdgeCos;           // +0x170 of the angle to the sphere's edge
    float     m_fCos;               // +0x174 of the angle to the middle
    float     m_fDepth;             // +0x178
    float     m_fSize;              // +0x17c on the screen
    float     m_fMinSize;           // +0x180
    float     m_fMaxSize;           // +0x184
    bool      m_bViewed;            // +0x188
    bool      m_bWorldPos;          // +0x189 m_vWorldPos is up to date
    CVector   m_vWorldPos;          // +0x18c
    bool      m_bWorldDir;          // +0x198
    CVector   m_vWorldDir;          // +0x19c
    CMatrix   m_cWorld;             // +0x1a8
    bool      m_bWorld;             // +0x1e8
    bool      m_bScreen;            // +0x1e9 the next three are up to date
    SGfxPoint m_vScreen;            // +0x1ec
    SRect     m_sScreen;            // +0x1f4

    static int s_iNextId;           // 0x5dbe2c
};

typedef char CGfxItemBaseSizeCheck[sizeof(CGfxItemBase) == 0x204 ? 1 : -1];

// An item that is only a box (0x4f8a70-0x4f8c81). Placeholder name.
// VTABLE: AOA_2_8_0 0x59ec94
class CGfxBoxItem : public CGfxItemBase
{
public:
    struct SData
    {
        D3DVECTOR m_vTarget;        // when it is a camera
        DWORD     m_adwUnk0c[4];
    };

    CGfxBoxItem(const CStr& rcName = CStr(""));               // 0x4f8a70
    virtual ~CGfxBoxItem();                         // 0x4f8b10
    CGfxBoxItem& operator=(const CGfxBoxItem& rcOther);   // 0x4f8b20
    virtual void Write(CDataStream& rcStream);      // 0x4f8b50
    virtual void Read(CDataStream& rcStream);       // 0x4f8bf0

    SData m_sData;                  // +0x204
};

#endif
