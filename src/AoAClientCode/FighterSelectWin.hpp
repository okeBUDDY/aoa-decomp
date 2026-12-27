// The window that shows the fighters and their configurations and changes the
// player's (FighterSelectWin.cpp). Placeholder names, except the file's,
// m_pcShowGfxObj and m_uTextureID.
#ifndef FIGHTERSELECTWIN_HPP
#define FIGHTERSELECTWIN_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS                   // the matrices are set by row and column
#endif
#include "WinDropList.hpp"
#include "WinMgr.hpp"
#include "AoAGame.h"
#include "DxWin.hpp"
#include "DxLight.hpp"
#include "DxMesh.hpp"
#include "DxObj.hpp"
#include "GfxObj.hpp"
#include "GfxWinTable.hpp"
#include "ChaseView.hpp"

class CFighterSelectWin;

// A chase camera that keeps its view matrix.
// VTABLE: AOA_2_8_0 0x59581c
class CFighterView : public CChaseView              // 0xf8 bytes
{
public:
    const CVector& GetR() { return *(CVector*)m_pvRight; }
    const CVector& GetU() { return *(CVector*)m_pvUp; }
    const CVector& GetD() { return *(CVector*)m_pvDir; }
    const CVector& GetP() { return *(CVector*)m_pvPos; }
    virtual void Update(DWORD dwNow)                // 0x469db0
    {
        CChaseView::Update(dwNow);
        m_sView(0, 3) = 0;
        m_sView(1, 3) = 0;
        m_sView(2, 3) = 0;
        m_sView(3, 3) = 1.0f;
        m_sView(0, 0) = m_pvRight->x;
        m_sView(1, 0) = m_pvRight->y;
        m_sView(2, 0) = m_pvRight->z;
        m_sView(0, 1) = m_pvUp->x;
        m_sView(1, 1) = m_pvUp->y;
        m_sView(2, 1) = m_pvUp->z;
        m_sView(0, 2) = m_pvDir->x;
        m_sView(1, 2) = m_pvDir->y;
        m_sView(2, 2) = m_pvDir->z;
    }

    // the view's position part, and the whole
    D3DMATRIX* GetView()
    {
        m_sView(3, 0) = -GetR().Dot(GetP());
        m_sView(3, 1) = -GetU().Dot(GetP());
        m_sView(3, 2) = -GetD().Dot(GetP());
        return &m_sView;
    }

    D3DMATRIX m_sView;                  // +0xb8
};

// The tags of the parts: the high word says which kind, the low word which one.
enum
{
    FIGHTERTAG_KIND   = 0xffff0000,
    FIGHTERTAG_BUTTON = 0xb7810000,
    FIGHTERTAG_MESH   = 0xb7920000,

    FIGHTERBTN_CLOSE = 0,
    FIGHTERBTN_SELECT
};

// A part of the window's 3D object, or a button.
class CFighterItem                                  // 0x2a4 bytes
{
public:
    enum EKind
    {
        ceKindMesh,
        ceKindWindow,
        ceKindButton,
        ceKindLines
    };

    CFighterItem()
    {
        m_iKind = ceKindMesh;
        m_pcWin = NULL;
        m_uTextureID = 0;
        m_dwTag = 0;
        m_bHover = false;
        m_bShown = true;
        m_cMesh.m_bUseTextures = false;
    }
    ~CFighterItem();                // 0x466090
    // the window that takes the part's clicks
    void CreateWin(int iKind, DWORD dwTag, CFighterSelectWin* pcParent);    // 0x466110

    void DeleteWin()
    {
        if (m_pcWin)
        {
            switch (m_iKind)
            {
            case ceKindButton:
                delete m_pcWin;
                m_pcWin = NULL;
                break;
            }
        }
    }

    CModelFrame   m_cFrame;             // +0x000
    CDxMesh       m_cMesh;              // +0x084
    int           m_iKind;              // +0x290
    DWORD         m_dwTag;              // +0x294
    unsigned long m_uTextureID;         // +0x298
    bool          m_bHover;             // +0x29c
    bool          m_bShown;             // +0x29d
    CGfxWin*      m_pcWin;              // +0x2a0
};

typedef CLinkIDNode<CFighterItem, unsigned int> CFighterItemNode;

// The texts of the window.
enum
{
    FIGHTERTEXT_NAME,
    FIGHTERTEXT_TITLE,
    FIGHTERTEXT_MODEL,
    FIGHTERTEXT_TYPE,
    FIGHTERTEXT_MAKER,
    FIGHTERTEXT_CONFIG,
    FIGHTERTEXT_NATION,
    FIGHTERTEXT_TAGNATION,
    FIGHTERTEXT_TAGMAKER,
    FIGHTERTEXT_TAGCONFIG,
    FIGHTERTEXT_COUNT
};

// VTABLE: AOA_2_8_0 0x59578c ISliderNotify
// VTABLE: AOA_2_8_0 0x595790 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x5957ac IWinBtnNotify
// VTABLE: AOA_2_8_0 0x5957b0 IWinNotify
// VTABLE: AOA_2_8_0 0x5957f4 CGfxWin
class CFighterSelectWin : public CGfxWin, public IWinNotify, public IWinBtnNotify, public IGfxTableNotify,
    public ISliderNotify                            // 0x1f80 bytes
{
public:
    CFighterSelectWin();                            // 0x466280
    virtual ~CFighterSelectWin();                   // 0x466630
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse); // 0x467f00

    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x469760
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x4697f0
    virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);                   // 0x565840 (folded)
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);          // 0x469880
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);             // 0x469970
    // IGfxTableNotify
    virtual void OnSelect(unsigned long dwTag, int iRow, unsigned long dwData); // 0x467df0
    // ISliderNotify
    virtual void OnSlide(int iId, int iPos, SRect* psThumb);    // 0x469a60

    void Setup(CDx3DSurface* pc3D);                 // 0x466b50
    void Update(CDx7Api::SView* pView);             // 0x467f50
    void Draw(IDirect3DDevice7* piDevice, bool bScene);         // 0x4681b0
    void SelectFighter(const char* pcName, int iArg);           // 0x468c50
    // the rectangle on the screen that covers an item's box as seen from pvEye
    void Project(SRect* psRect, CGfxItemBase* pcItem, const D3DVECTOR* pvEye, float fScale);    // 0x4668c0

    // the items and the text block on top of them
    void DrawItems(IDirect3DDevice7* piDevice, CDxRenderStates* pcStates, CDxStageStates* pcStages)
    {
        pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
        pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
        for (CFighterItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CFighterItem* pcItem = pcNode->GetItem();
            if (pcItem->m_bShown)
            {
                if (pcItem->m_iKind == CFighterItem::ceKindLines)
                    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
                if (pcItem->m_uTextureID)
                {
                    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                }
                else
                    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
                pcItem->m_cMesh.DrawPrimitive(NULL, piDevice, 0);
                if (pcItem->m_iKind == CFighterItem::ceKindLines)
                    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
            }
        }
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        m_cBlock.Draw(piDevice);
    }
    CFighterItem* AddItem() { return m_cItems.AddNode()->GetItem(); }
    // the item with a tag, or NULL
    CFighterItem* FindItem(DWORD dwTag)
    {
        for (CFighterItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->m_dwTag == dwTag)
                return pcNode->m_pcItem;
        return NULL;
    }

    CDx3DSurface* m_pc3D;               // +0x11c
    DWORD         m_dwUnk120;           // +0x120
    CGfxWinTable  m_cFighters;          // +0x124 "FighterList"
    CGfxWinTable  m_cConfigs;           // +0x93c "ConfigList"
    unsigned long m_uTextureID;         // +0x1154 odtextur.tga
    CVarArray<CDxMesh> m_cMeshes;       // +0x1158 two outlines of the model
    CGfxObj       m_cGfxObj;            // +0x116c
    CGfxHitTest   m_cHitTest;           // +0x14a8
    CStr          m_cName;              // +0x14e4 the fighter on show
    DWORD         m_dwConfig;           // +0x14f0 -1 when it can't be had
    CGfxObj*      m_pcShowGfxObj;       // +0x14f4 its model
    CDxObj*       m_pcDxObj;            // +0x14f8
    CModelFrame   m_cFrontFrame;        // +0x14fc the model is shown twice
    CModelFrame   m_cBackFrame;         // +0x1580
    CVector       m_vFrontPos;          // +0x1604
    CVector       m_vBackPos;           // +0x1610
    int           m_iTextLayer;         // +0x161c
    float         m_fScale;             // +0x1620
    CLinkIDList<CFighterItem> m_cItems; // +0x1624
    SWinPoint     m_sNamePos;           // +0x1634
    SWinPoint     m_sModelPos;          // +0x163c
    SWinPoint     m_sTypePos;           // +0x1644
    SWinPoint     m_sNationPos;         // +0x164c
    SWinPoint     m_sTitlePos;          // +0x1654
    SWinPoint     m_sMakerPos;          // +0x165c
    SWinPoint     m_sConfigPos;         // +0x1664
    SWinPoint     m_sListSize;          // +0x166c of the two tables
    SWinPoint     m_sConfigSize;        // +0x1674
    SWinPoint     m_sTagNationPos;      // +0x167c
    SWinPoint     m_sTagMakerPos;       // +0x1684
    SWinPoint     m_sTagConfigPos;      // +0x168c
    CVarArray<unsigned long> m_cTexts;  // +0x1694 by FIGHTERTEXT_*
    CDxLight      m_cLight;             // +0x16a8
    CFighterView  m_cView;              // +0x195c of the window
    CFighterView  m_cEdgeView;          // +0x1a54 of the outlines
    CFighterView  m_cSideView;          // +0x1b4c
    CDxFVFBlock   m_cBlock;             // +0x1c44
    CWinSlider    m_cSlider;            // +0x1cec
    int           m_iThumb;             // +0x1f74 blocks in m_cBlock: a frame
    int           m_iTrack;             // +0x1f78
    int           m_iPage;              // +0x1f7c
};

typedef char CFighterSelectWinSizeCheck[sizeof(CFighterSelectWin) == 0x1f80 && sizeof(CFighterItem) == 0x2a4 ? 1 : -1];

#endif
