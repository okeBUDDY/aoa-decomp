// Window manager for 2D windows (original: D:\dv\aoa\src\GfxCode\WinMgr.cpp).
#ifndef WINMGR_HPP
#define WINMGR_HPP

#include "../UtilCode/PtrDList.hpp"
#include "GfxWin.hpp"

// A window referenced by id (slots 9-11 take a pointer to one).
struct SWinRef
{
    int m_iId;
};

class CWinMgr
{
public:
    typedef CPtrDNode<CGfxWin> CNode;

    CWinMgr();

    // input-handler interface (empty in the manager)
    virtual void Unknown0(int, int) {}
    virtual void Unknown1(int, int, int) {}
    virtual void Unknown2(int, int) {}
    virtual void Unknown3(int, int) {}
    virtual void Unknown4(int, int, int) {}
    virtual void Unknown5(int, int) {}
    virtual void Unknown6(int, int) {}
    virtual void Unknown7(int, int) {}
    virtual void Unknown8(int, int) {}
    virtual void OnWinClosed(SWinRef* pcRef, bool bOn);        // slot 9
    virtual void OnWinFocus(SWinRef* pcRef, bool bOn);         // slot 10
    virtual void OnWinActivate(SWinRef* pcRef, bool bOn);      // slot 11
    virtual void Unknown12(int) {}
    virtual void Unknown13(int) {}
    virtual void Unknown14(int) {}
    virtual void Unknown15(int) {}
    virtual void Unknown16(int, int) {}
    virtual ~CWinMgr();

    void SetTarget(CDxSurface* pcTarget) { m_pcTarget = pcTarget; }
    CGfxWin* GetActiveWin();
    int  Add(CGfxWin* pcWin, bool bOwnsWin);
    void Remove(CGfxWin* pcWin);
    void Unknown514520();
    void Update(unsigned long dwNow);
    void OnKey(CKeyMgr* pcKeyMgr);
    int  OnMouse(CMouseHdlr* pcMouseHdlr);
    void BringToTop(CGfxWin* pcWin);
    void Unknown514940();
    void HideAll();
    void Unknown514980();
    void Draw();
    void DrawOverlays();
    void Unknown5149e0();
    void Write(CDataStream* pcStream);
    void Unknown514ec0(unsigned long dwArg);

    CNode* FindNode(int iId)
    {
        for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->m_iId == iId)
                return pcNode;
        return 0;
    }

    CNode*                  m_pcActive;     // +0x04
    CNode*                  m_pcFocus;      // +0x08
    CDxSurface*             m_pcTarget;     // +0x0c
    CPtrDataList<CGfxWin>   m_cWins;        // +0x10

    static int s_iNextId;                   // 0x5dc4ec
};

#endif
