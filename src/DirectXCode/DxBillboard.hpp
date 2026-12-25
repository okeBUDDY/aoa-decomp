// Pictures of far-away items, drawn in place of the items themselves
// (original: D:\dv\aoa\src\DirectXCode\DxBillboard.cpp, 0x51c2a0-0x51daf7).
// m_pcGfxRef is the original's name; the others are placeholders.
#ifndef DXBILLBOARD_HPP
#define DXBILLBOARD_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "../UtilCode/LifeLinker.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../GfxCode/GfxItemBase.hpp"

class CDxBillboardMgr;

// Its rectangle; a class of its own, going by what its destructor expands.
class CDxBillboardFace : public CGfxList
{
};

class CDxBillboard : public CLifeLinker, public CDxTex
{
public:
    enum
    {
        ceLinkItem      = 1,            // from the billboard to its item
        ceLinkBillboard = 0x51870003    // and back
    };

    CDxBillboard(unsigned int uId);         // 0x51c2a0
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);   // 0x51c5b0
    virtual void OnFrameAlloc(SDxTexFrame* pcFrame, SDxFrameUse* psUse);    // 0x51c6d0

    // prcItem is the item on the screen, for a view fViewDist from it, and
    // prcTex the part of the texture with its picture
    void SetArea(const SRect* prcItem, float fViewDist, const SRect* prcTex);    // 0x51c5d0
    void PlaceCorners();                            // 0x51c770
    void PlaceTexture();                            // 0x51c960

    void SetDist(float fDist) { m_fDist = fDist; }
    void SetEdgeDist(float fEdgeDist) { m_fEdgeDist = fEdgeDist; }
    void SetVisible(bool bVisible) { m_bVisible = bVisible; }
    void Set3DDevice(bool b) { m_b3DDevice = b; }
    void SetUnk1fc(DWORD dw) { m_dwUnk1fc = dw; }
    CGfxItemBase* GetGfxItem() { return (CGfxItemBase*)FindLink(ceLinkItem); }

    CVector           m_vDir;           // +0x78 to the viewer
    CVector           m_vRight;         // +0x84
    CVector           m_vUp;            // +0x90
    SRect             m_rcItem;         // +0x9c from 0, 0
    SRect             m_rcTex;          // +0xac
    CVector           m_vPos;           // +0xbc
    float             m_fDist;          // +0xc8 from the viewer
    float             m_fEdgeDist;      // +0xcc
    CVector           m_avCorners[4];   // +0xd0
    CMatrix           m_cMatrix;        // +0x100
    CDxBillboardFace  m_cList;          // +0x140
    unsigned int      m_uId;            // +0x1a8
    CDxBillboardMgr*  m_pcMgr;          // +0x1ac
    bool              m_bRemove;        // +0x1b0 its item is gone
    float             m_fLeft;          // +0x1b4
    float             m_fTop;           // +0x1b8
    float             m_fRight;         // +0x1bc
    float             m_fBottom;        // +0x1c0
    bool              m_bRedraw;        // +0x1c4
    float             m_fUnk1c8;
    float             m_fSize;          // +0x1cc on the screen, when last drawn
    bool              m_bVisible;       // +0x1d0
    CSimpleVarArray<CVector> m_cUnk1d4;
    CSimpleVarArray<CVector> m_cUnk1e8;
    DWORD             m_dwUnk1fc;
    float             m_fTurnRight;     // +0x200 how far it was turned when last drawn
    float             m_fTurnDir;       // +0x204
};

typedef char CDxBillboardSizeCheck[sizeof(CDxBillboard) == 0x208 ? 1 : -1];

typedef CLinkIDNode<CDxBillboard, unsigned int> CDxBillboardNode;

class CDxBillboardMgr
{
public:
    enum { ceFindRedraw = 1 };          // those that need a new picture

    CDxBillboardMgr();                              // 0x51ca50
    ~CDxBillboardMgr();                             // 0x51ca80
    void Restore();                                 // 0x51cb30
    // the first and the next one that dwFlags asks for
    CDxBillboard* GetFirst(DWORD dwFlags, DWORD dwArg);    // 0x51cba0
    CDxBillboard* GetNext();                        // 0x51cc10
    CDxBillboard* Add(CGfxItemBase* pcItem);        // 0x51cc70
    void Sort();                                    // 0x51cdb0 the farthest first
    void Update(CGfxItemBase* pcCamera);            // 0x51d0c0
    void Init(CDx7Api* pcGfx);                      // 0x51d630
    void Draw(IDirect3DDevice7* piDevice);          // 0x51d670

    CDxBillboard* FindNext()
    {
        CDxBillboardNode* pcFound = NULL;
        while (m_pcFindNode && !pcFound)
        {
            DWORD dwFlags = 0;
            if ((m_dwFindFlags & ceFindRedraw) && m_pcFindNode->m_pcItem->m_bRedraw)
                dwFlags = ceFindRedraw;
            if (dwFlags == m_dwFindFlags)
                pcFound = m_pcFindNode;
            m_pcFindNode = m_pcFindNode->m_pcNext;
        }
        if (pcFound)
            return pcFound->m_pcItem;
        return NULL;
    }

    CDx7Api*                  m_pcGfxRef;       // +0x00
    CLinkIDList<CDxBillboard> m_cList;          // +0x04
    DWORD                     m_dwFindFlags;    // +0x14
    DWORD                     m_dwFindArg;      // +0x18
    CDxBillboardNode*         m_pcFindNode;     // +0x1c
    float                     m_fUnk20;
    float                     m_fUnk24;
    int                       m_iVisible;       // +0x28

    static unsigned int       s_uNextId;        // 0x5dd488
};

#endif
