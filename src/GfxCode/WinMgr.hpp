// Window manager for 2D windows (original: D:\dv\aoa\src\GfxCode\WinMgr.cpp).
#ifndef WINMGR_HPP
#define WINMGR_HPP

#include "PtrDList.hpp"
#include "GfxWin.hpp"

// VTABLE: AOA_2_8_0 0x59ef6c
class CWinMgr : public IWinNotify
{
public:
    typedef CPtrDNode<CGfxWin> CNode;

    CWinMgr();

    virtual void OnWinShown(SWinRef* pcRef, bool bOn);         // slot 9
    virtual void OnWinFocus(SWinRef* pcRef, bool bOn);         // slot 10
    virtual void OnWinActivate(SWinRef* pcRef, bool bOn);      // slot 11
    virtual ~CWinMgr();                                        // slot 17

    void SetOwner(CGfxWin* pcOwner);                 // 0x5143e0
    CGfxWin* GetActiveWin();
    int  Add(CGfxWin* pcWin, bool bOwnsWin);
    void Remove(CGfxWin* pcWin);
    void UpdateScreenRects();
    void Update(unsigned long dwNow);
    bool OnKey(CKeyMgr* pcKeyMgr);
    CGfxWin* OnMouse(CGameWndMgr* pcMouseHdlr);
    void BringToTop(CGfxWin* pcWin);
    void SaveState();
    void HideAll();
    void Unknown514980();
    void Draw();
    void DrawOverlays();
    void RestoreState();
    void Write(CDataStream* pcStream);
    bool Read(CDataStream* pcStream);                       // 0x514bd0
    void Unknown514ec0(bool bOn);

    CNode* FindNode(int iId)
    {
        for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->GetId() == iId)
                return pcNode;
        return 0;
    }

    CNode* FindName(const char* szName)
    {
        if (szName)
            for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
                if (pcNode->GetItem()->m_sRef.m_cName.Compare(szName, false))
                    return pcNode;
        return 0;
    }

    // the window other than pcWin that has the exclusive hover
    CGfxWin* FindHover(CGfxWin* pcWin)
    {
        for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem != pcWin && pcNode->m_pcItem->m_bHover && pcNode->m_pcItem->m_bHoverAlone)
                return pcNode->m_pcItem;
        return 0;
    }

    CNode*                  m_pcActive;     // +0x04
    CNode*                  m_pcFocus;      // +0x08
    CGfxWin*                m_pcOwner;      // +0x0c the window whose children these are
    CPtrDataList<CGfxWin>   m_cWins;        // +0x10

    static int s_iNextId;                   // 0x5dc4ec
};

#endif
