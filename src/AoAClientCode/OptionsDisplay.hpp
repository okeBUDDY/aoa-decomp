// The options window with its pages (OptionsDisplay.cpp): the fighters and the
// controls, a 3D menu bar and two message boxes. Placeholder names, except the
// file's, COptionsDisplay and m_uTextTextureID.
#ifndef OPTIONSDISPLAY_HPP
#define OPTIONSDISPLAY_HPP

#include "FighterSelectWin.hpp"
#include "CtrlCfgWin.hpp"

class COptionsDisplay;

// A framed box with a line of text.
// VTABLE: AOA_2_8_0 0x595b6c IWinNotify
// VTABLE: AOA_2_8_0 0x595bb0 CGfxWin
class COptionsMsgWin : public CGfxWin, public IWinNotify    // 0x188 bytes
{
public:
    COptionsMsgWin();                               // 0x477de0
    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x477fe0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x477f70

    void CreateText(CDxTextMgr* pcTextMgr, int iLayer);
    void SetText(const char* pcText)
    {
        if (m_dwText && m_pcTextMgr)
            m_pcTextMgr->SetText(m_dwText, pcText);
    }
    void SetTextColor(int iRed, int iGreen, int iBlue, int iAlpha) { m_sTextColor.Set(iRed, iGreen, iBlue, iAlpha); }
    void Draw(CDxStageStates* pcStages, IDirect3DDevice7* piDevice)
    {
        if (m_bVisible)
        {
            pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
            POINT sPos;
            sPos.x = ((m_sScreen.right - m_sScreen.left + 1) >> 1) + m_sScreen.left;
            sPos.y = ((m_sScreen.bottom - m_sScreen.top - 15) >> 1) + m_sScreen.top;
            m_pcTextMgr->PlaceText(m_iLayer, m_dwText, NULL, m_sTextColor.GetARGB(), 0x10, &sPos, false, 2);
            m_cFrame.Draw(piDevice, 0);
        }
    }

    CDxTextMgr*   m_pcTextMgr;          // +0x110
    DWORD         m_dwText;             // +0x114
    int           m_iLayer;             // +0x118
    CGfxList      m_cFrame;             // +0x11c
    SGfxColor     m_sTextColor;         // +0x184
};

// The tags of the menu's buttons: the high word says which kind.
enum
{
    OPTIONSTAG_KIND   = 0xffff0000,
    OPTIONSTAG_BUTTON = 0xb70d0000,
    OPTIONSTAG_MESH   = 0xb7920000,

    OPTIONSBTN_QUIT = 1,
    OPTIONSBTN_CONTROLS,
    OPTIONSBTN_FIGHTER,
    OPTIONSBTN_INFO
};

// A part of the menu's 3D object, or a button.
class COptionsItem                                  // 0x2a4 bytes
{
public:
    enum EKind
    {
        ceKindMesh,
        ceKindWindow,
        ceKindButton
    };

    COptionsItem()
    {
        m_iKind = ceKindMesh;
        m_pcWin = NULL;
        m_uTextureID = 0;
        m_dwTag = 0;
        m_bHover = false;
        m_bShown = true;
    }
    bool IsShown() const { return m_bShown; }
    unsigned int GetTextureID() const { return m_uTextureID; }
    CDxMesh& GetMesh() { return m_cMesh; }
    ~COptionsItem();                // 0x478050
    // the window that takes the part's clicks
    void CreateWin(int iKind, DWORD dwTag, COptionsDisplay* pcParent);      // 0x4780d0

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
    const CStr& GetName() { return m_cMesh.GetName(); }

    CModelFrame   m_cFrame;             // +0x000
    CDxMesh       m_cMesh;              // +0x084
    int           m_iKind;              // +0x290
    DWORD         m_dwTag;              // +0x294
    unsigned long m_uTextureID;         // +0x298
    bool          m_bHover;             // +0x29c
    bool          m_bShown;             // +0x29d
    CGfxWin*      m_pcWin;              // +0x2a0
};

typedef CLinkIDNode<COptionsItem, unsigned int> COptionsItemNode;

// VTABLE: AOA_2_8_0 0x595bd8 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x595bdc IWinNotify
// VTABLE: AOA_2_8_0 0x595c20 CGfxWin
class COptionsDisplay : public CGfxWin, public IWinNotify, public IWinBtnNotify     // 0x3f00 bytes
{
public:
    COptionsDisplay();                              // 0x478240
    virtual bool Read(CDataStream* pcStream, bool bSize);       // 0x478710
    virtual bool OnKey(CKeyMgr* pcKeyMgr);          // 0x478730

    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x479b90
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x479b10
    virtual void OnWinShown(SWinRef* pcRef, bool bOn);          // 0x479630
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);          // 0x4799e0
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);             // 0x479720

    void Setup(CDx3DSurface* pc3D);                 // 0x478ad0
    void SelectFighter(const char* pcName, int iArg);           // 0x479530
    void ShowMessage(const char* pcText);           // 0x479550
    void ShowControls();                            // 0x4795a0
    void Update(DWORD* pdwNow);                     // 0x4795d0
    void Render(IDirect3DDevice7* piDevice, int iArg);          // 0x479c10
    // the rectangle on the screen that covers a box
    void Project(const CVector* pvBox, SRect* psRect);          // 0x4788c0
    // the item with a tag or, if there is none, a name; NULL if there is neither
    COptionsItemNode* FindNode(DWORD dwTag, const char* pcName)                 // 0x47a370
    {
        COptionsItemNode* pcFound = NULL;
        if (dwTag)
            for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode && !pcFound; pcNode = pcNode->m_pcNext)
                if (pcNode->GetItem()->m_dwTag == dwTag)
                    pcFound = pcNode;
        if (!pcFound && pcName)
            for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode && !pcFound; pcNode = pcNode->m_pcNext)
                if (((CStr&)pcNode->GetItem()->GetName()).Compare(pcName, false))
                    pcFound = pcNode;
        return pcFound;
    }
    COptionsItem* AddItem() { return m_cItems.AddNode()->GetItem(); }
    void OpenBtn(COptionsItem* pcItem, DWORD dwTag, const char* pcName, CGfxMesh* pcMesh)
    {
        pcItem->CreateWin(COptionsItem::ceKindButton, dwTag, this);
        SRect sRect;
        Project((CVector*)&pcMesh->m_cBox, &sRect);
        CGfxWin* pcWin = pcItem->m_pcWin;
        pcWin->SetName(pcName);
        pcWin->SetRect(&sRect);
        pcWin->Show(true);
    }
    COptionsItem* FindItem(DWORD dwTag)
    {
        COptionsItemNode* pcNode = FindNode(dwTag, NULL);
        return pcNode ? pcNode->GetItem() : NULL;
    }
    // the pages
    void OpenControls()
    {
        if (!m_bVisible)
            Show(true);
        m_cFighterWin.Show(false);
        m_cCtrlWin.Show(true);
    }
    void OpenFighters()
    {
        if (!m_bVisible)
            Show(true);
        m_cCtrlWin.Show(false);
        m_cFighterWin.Show(true);
    }
    void OpenInfo()
    {
        if (!m_bVisible)
            Show(true);
        m_cCtrlWin.Show(false);
        m_cFighterWin.Show(false);
    }
    void SetState(int iState, DWORD dwNow)
    {
        m_dwChanged = dwNow;
        m_iState = iState;
    }
    void SetMessage(const char* pcText)
    {
        if (m_bVisible)
        {
            m_pcMsgWin->SetText(pcText);
            m_pcMsgWin->Show(true);
        }
    }

    void SetInfo(const char* pcText)
    {
        if (m_pcInfoWin)
        {
            m_pcInfoWin->SetText(pcText);
            m_pcInfoWin->Show(true);
        }
    }

    CDx3DSurface* m_pc3D;               // +0x114
    CFighterSelectWin m_cFighterWin;    // +0x118
    CCtrlCfgWin   m_cCtrlWin;           // +0x2098
    CGfxList      m_cBack;              // +0x2b8c the background
    DWORD         m_dwChanged;          // +0x2bf4 when it was shown or hidden
    DWORD         m_dwNow;              // +0x2bf8
    int           m_iState;             // +0x2bfc 1 shown, 3 hidden
    DWORD         m_dwUnk2c00;          // +0x2c00
    CGfxWinTable  m_cTable;             // +0x2c04
    COptionsMsgWin* m_pcMsgWin;         // +0x341c
    COptionsMsgWin* m_pcInfoWin;        // +0x3420
    CVarArray<CDxMesh> m_cMeshes;       // +0x3424
    unsigned long m_uTextTextureID;     // +0x3438 odtextur.tga
    CGfxObj       m_cGfxObj;            // +0x343c copies of the buttons' meshes
    CGfxHitTest   m_cHitTest;           // +0x3778
    CStr          m_cUnk37b4;           // +0x37b4
    DWORD         m_adwUnk37c0[2];      // +0x37c0
    CModelFrame   m_cFrontFrame;        // +0x37c8
    CModelFrame   m_cBackFrame;         // +0x384c
    CVector       m_vFrontPos;          // +0x38d0
    CVector       m_vBackPos;           // +0x38dc
    int           m_iTextLayer;         // +0x38e8
    float         m_fScale;             // +0x38ec
    DWORD         m_adwUnk38f0[2];      // +0x38f0
    CLinkIDList<COptionsItem> m_cItems; // +0x38f8
    SWinPoint     m_asUnk3908[9];       // +0x3908
    CVarArray<unsigned long> m_cTexts;  // +0x3950
    CDxLight      m_cLight;             // +0x3964
    CFighterView  m_cView;              // +0x3c18
    CFighterView  m_cEdgeView;          // +0x3d10
    CFighterView  m_cSideView;          // +0x3e08
};

typedef char COptionsDisplaySizeCheck[sizeof(COptionsDisplay) == 0x3f00 && sizeof(COptionsMsgWin) == 0x188 ? 1 : -1];

#endif
