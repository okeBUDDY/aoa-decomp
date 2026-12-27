// A 3D object: lists of materials, boxes, lights, meshes and dummies
// (original: D:\dv\aoa\Src\GfxCode\GfxObj.cpp, 0x503b00-0x5078b8).
// Placeholder names, except the file's.
#ifndef GFXOBJ_HPP
#define GFXOBJ_HPP

#include "LinkList.hpp"
#include "GfxItemBase.hpp"
#include "GfxMat.hpp"
#include "GfxLight.hpp"
#include "GfxMesh.hpp"
#include "GfxDummy.hpp"

typedef CLinkIDNode<CGfxMat, unsigned int>     CGfxMatNode;
typedef CLinkIDNode<CGfxBoxItem, unsigned int> CGfxBoxNode;
typedef CLinkIDNode<CGfxLight, unsigned int>   CGfxLightNode;
typedef CLinkIDNode<CGfxMesh, unsigned int>    CGfxMeshNode;
typedef CLinkIDNode<CGfxDummy, unsigned int>   CGfxDummyNode;

// VTABLE: AOA_2_8_0 0x59ed4c
class CGfxObj : public CGfxItemBase
{
public:
    enum { ceCorners = 8 };

    CGfxObj();                                      // 0x503b00
    virtual ~CGfxObj();                             // 0x503c70
    virtual bool SetTime(DWORD dwTime);             // 0x5041f0
    void Clear();                                   // 0x504260
    // a new mesh that copies cMesh
    CGfxMesh* AddMesh(const CGfxMesh& cMesh);       // 0x504410
    // the box around all meshes
    void UpdateBox();                               // 0x504440
    void SetMargin(float fMargin);                  // 0x504570
    // how the object looks from pcViewer, and with bCorners its corners
    void UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView, bool bCorners);   // 0x5045d0
    void UpdateCorners();                           // 0x5047e0
    // its rectangle on a screen iScale wide, whose middle is psMiddle
    void Project(CGfxKtx* pcViewer, int iScale, const POINT* psMiddle);     // 0x504920
    virtual bool HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest);  // 0x504d30
    // whether the objects' boxes, or a big one's meshes, touch (placeholder name)
    bool Touches(CGfxObj* pcOther, SGfxTouch* psTouch);     // 0x505130
    // the same for a big object: whether this one's box, or its way until the
    // next frame, goes through a triangle of pcOther (placeholder name)
    bool TouchesMeshes(CGfxObj* pcOther, SGfxTouch* psTouch);   // 0x505390
    // whether pcItem is within fRange in front of the object, at most fRadius
    // to the side
    bool IsAhead(CGfxItemBase* pcItem, float fRange, float fRadius);    // 0x505850
    CGfxItemBase* FindItem(EType eType, const char* szName);    // 0x505a00
    CGfxItemBase* FindItem(int iItemId);            // 0x505b00
    void Copy(const CGfxObj& rcOther);              // 0x505b50
    virtual void Write(CDataStream& rcStream);      // 0x505f30
    virtual void Read(CDataStream& rcStream);       // 0x506320
    bool ReadOld(CDataStream& rcStream, uint32 uVersion);   // 0x506470
    CGfxItemBase* FindNode(CGfxKtx::EType eType, uint32 uId);   // 0x506980
    // makes each item a child of the one that its node names
    void UpdateParents();                           // 0x506a20

    void SetParentOf(CGfxItemBase* pcItem)
    {
        SetParentOf(pcItem, pcItem->m_cNode.m_eParentType, pcItem->m_cNode.m_uParentId);
    }
    void SetParentOf(CGfxItemBase* pcItem, CGfxKtx::EType eType, uint32 uId)
    {
        CGfxItemBase* pcParent = FindNode(eType, uId);
        if (pcParent)
            pcItem->SetParent(pcParent);
        else
            pcItem->SetParent(this);
    }
    CGfxMat* FindMat(const char* szName)
    {
        for (CGfxMatNode* pcNode = m_cMats.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->GetItem();
        return NULL;
    }
    CGfxMesh* FindMesh(const char* szName)
    {
        for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        return NULL;
    }
    CGfxLight* FindLight(const char* szName)
    {
        for (CGfxLightNode* pcNode = m_cLights.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        return NULL;
    }
    CGfxBoxItem* FindBox(const char* szName)
    {
        for (CGfxBoxNode* pcNode = m_cBoxes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        return NULL;
    }
    CGfxDummy* FindDummy(const char* szName)
    {
        for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        return NULL;
    }
    bool HasMeshLimits() const
    {
        if (m_bMeshLimits)
            return true;
        return false;
    }

    CLinkIDList<CGfxMat, unsigned int>     m_cMats;     // +0x204
    CLinkIDList<CGfxBoxItem, unsigned int> m_cBoxes;    // +0x214
    CLinkIDList<CGfxLight, unsigned int>   m_cLights;   // +0x224
    CLinkIDList<CGfxMesh, unsigned int>    m_cMeshes;   // +0x234
    CLinkIDList<CGfxDummy, unsigned int>   m_cDummies;  // +0x244
    float   m_fMargin;              // +0x254 of the next one
    CGfxBox m_cOuterBox;            // +0x258
    CVarArray<CVector> m_cCorners;          // +0x284 of the box
    CVector m_avCorners[ceCorners]; // +0x298 the same in the world
    int     m_aiLowest[3];          // +0x2f8 the corners with the lowest x, y and z
    SRect   m_sScreen;              // +0x304
    POINT   m_sScreenPos;           // +0x314
    float   m_fViewX;               // +0x31c from the viewer
    float   m_fViewY;               // +0x320
    int     m_iOffsetX;             // +0x324 from m_sScreenPos to the rectangle's middle
    int     m_iOffsetY;             // +0x328
    float   m_fTimeToMeet;          // +0x32c with the viewer
    float   m_fSpeed;               // +0x330
    float   m_fClosing;             // +0x334 the speed towards the viewer
    bool    m_bCorners;             // +0x338 m_avCorners is up to date
    bool    m_bProjected;           // +0x339
    bool    m_bMeshLimits;          // +0x33a the size limits come from the meshes
};

#endif
