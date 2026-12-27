// The window of the tutorial (MentorDisplay.cpp): the text of a lesson, the
// buttons to go through them, a hint for the button under the mouse and the
// list of topics. AoASceneParts.h has an older view without the window's own
// type for the files that only see the scene.
#ifndef MENTORDISPLAY_HPP
#define MENTORDISPLAY_HPP

#include "MentorText.hpp"
#include "DxWin.hpp"
#include "Dx7Api.hpp"

// The buttons, by the low word of their tag.
enum
{
    MENTORBTN_RESTART,
    MENTORBTN_STOP,
    MENTORBTN_PREV,
    MENTORBTN_NEXT,
    MENTORBTN_TOPICS,
    MENTORBTN_CLOSE,
    MENTORBTN_COUNT,

    MENTORBTN_TAG = 0x9a7b0000
};

// VTABLE: AOA_2_8_0 0x595908 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x59590c IWinNotify
// VTABLE: AOA_2_8_0 0x595950 CGfxWin
class CMentorDisplay : public CGfxWin, public IWinNotify, public IWinBtnNotify      // 0xdb4 bytes
{
public:
    CMentorDisplay();                               // 0x46eb00
    virtual ~CMentorDisplay();                      // 0x46edc0
    virtual void Write(CDataStream* pcStream);      // 0x46f750
    virtual bool Read(CDataStream* pcStream, bool bSize);       // 0x46f860
    virtual bool OnKey(CKeyMgr* pcKeyMgr);          // 0x470130

    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x46fa60
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x46faa0
    virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);  // 0x46fac0
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);          // 0x46f990
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);             // 0x46faf0

    void Setup(CDx3DSurface* pc3D);                 // 0x46f050
    void Layout();                                  // 0x46fbe0
    void Draw(IDirect3DDevice7* piDevice, bool bScene);         // 0x470000

    CDx3DSurface* m_pc3D;               // +0x114
    CDxFVFBlock   m_cBlock;             // +0x118
    unsigned long m_dwTexture;          // +0x1c0 mentor.tga
    int           m_iBorder;            // +0x1c4 blocks in m_cBlock
    int           m_iBack;              // +0x1c8
    int           m_iTop;               // +0x1cc three: left, middle, right
    int           m_iBottom;            // +0x1d0 three
    SWinPoint     m_sTexSize;           // +0x1d4
    SWinPoint     m_sTopLeft;           // +0x1dc sizes
    SWinPoint     m_sTopRight;          // +0x1e4
    SWinPoint     m_sBottomEnd;         // +0x1ec
    CDxEditBox    m_cHint;              // +0x1f4 "HintBox"
    CVarArray<CDxWinBtn> m_cButtons;    // +0x420
    CDxWinTable   m_cTable;             // +0x434 "Mentor Main Table"
    CDxDropList   m_cTopics;            // +0x6c4
    CMentorText*  m_pcText;             // +0xdb0
};

#endif
