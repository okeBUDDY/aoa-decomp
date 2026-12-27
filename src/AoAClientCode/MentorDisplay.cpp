#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\MentorDisplay.cpp"
// AoAClientCode\MentorDisplay.cpp: the window of the tutorial (CMentorDisplay).
#include <tchar.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAScene.h"
#include "MentorDisplay.hpp"
#include "DxSurface.hpp"
#include "DataStream.hpp"
#include "AoAAssert.hpp"
#include "KeyMgr.hpp"
#include "PlayerLoginInfo.hpp"

static const uint32 MENTORDATAID = 0x3e470531;
static const uint32 MENTORDATAVER = 0x10001;

// FUNCTION: AOA_2_8_0 0x46eb00
// ??0CMentorDisplay@@QAE@XZ
CMentorDisplay::CMentorDisplay() : CGfxWin(NULL), m_cBlock(0)
{
    SetName("Mentor Display");
    m_pc3D = NULL;
    m_cBlock.Setup(1, 1, 0, 1);
    m_sTexSize.Set(0, 0);
    m_dwTexture = 0;
    m_iBorder = 0;
    m_iBack = 0;
    m_iBottom = 0;
    Attach(this);
    m_cTable.SetName("Mentor Main Table");
    m_cTable.SetCanFocus(false);
    AddChild(&m_cTable, false);
    m_cButtons.SetSize(MENTORBTN_COUNT);
    for (unsigned int i = 0; i < m_cButtons.GetCount(); i++)
    {
        AddChild(&m_cButtons[i], false);
        m_cButtons[i].SetTag(MENTORBTN_TAG | i);
        m_cButtons[i].AddListener(this, this);
    }
    m_cHint.SetName("HintBox");
    AddChild(&m_cHint, false);
    m_cHint.Show(false);
    m_cHint.m_bReadOnly = true;
    m_cHint.SetFont(7);
    m_cHint.SetMargins(3, 0, 3, 0);
    AddChild(&m_cTopics, false);
    m_cTopics.SetFont(7);
    m_cTopics.SetRowHeight(15);
    m_cTopics.SetDropHeight(140);
    m_cTopics.SetTextMargins(3, 3, 3, 0);
    m_pcText = new CMentorText;
    m_pcText->m_pcTable = &m_cTable;
    m_pcText->m_pcTitle = &m_cTopics;
}

// SYNTHETIC: AOA_2_8_0 0x46eda0
// ??_GCMentorDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x46edc0
// ??1CMentorDisplay@@UAE@XZ
CMentorDisplay::~CMentorDisplay()
{
    if (m_pcText)
    {
        delete m_pcText;
        m_pcText = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x46f050
// ?Setup@CMentorDisplay@@QAEXPAVCDx3DSurface@@@Z
void CMentorDisplay::Setup(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;
    m_dwTexture = g_pcGfx->GetImageMgr()->Load("mentor.tga", 0, 0, 0);
    CDxTex* pcTex = g_pcGfx->GetImageMgr()->GetTexture(m_dwTexture, 0);
#line 77
    AOA_ASSERT(pcTex);
    CDxSurface* pcSurface = pcTex->m_pcSurface;
    AOA_ASSERT(pcSurface);
    m_sTexSize.x = pcSurface->m_dwSurfWidth;
    m_sTexSize.y = pcSurface->m_dwSurfHeight;

    SRect sTex;
    sTex.Set(240, 0, 255, 15);
    m_cHint.Setup(g_pcGfx, m_dwTexture, &sTex, &SWinPoint(256, 256));
    m_cHint.SetColors(&SWinColor(0xd6, 0x56, 0x16), &SWinColor(0, 0, 0));
    sTex.Set(240, 0, 255, 15);
    m_cTopics.Setup(g_pcGfx, m_dwTexture, &sTex, &SWinPoint(256, 256));

    SRect sPart;
    m_sTopLeft.Set(93, 17);
    sPart.SetPosSize(5, 0, m_sTopLeft.x, m_sTopLeft.y);
    m_iTop = m_cBlock.AddRects(3, 0);
    m_cBlock.SetTex(m_iTop, &sPart, m_sTexSize.x, m_sTexSize.y);
    sPart.left = sPart.right + 1;
    sPart.right = sPart.left + 57 - 1;
    sPart.bottom = sPart.top + m_sTopLeft.y - 1;
    m_cBlock.SetTex(m_iTop + 1, &sPart, m_sTexSize.x, m_sTexSize.y);
    m_sTopRight.Set(20, m_sTopLeft.y);
    sPart.left = sPart.right + 1;
    sPart.SetWidth(m_sTopRight.x);
    sPart.SetHeight(m_sTopRight.y);
    m_cBlock.SetTex(m_iTop + 2, &sPart, m_sTexSize.x, m_sTexSize.y);

    m_iBorder = m_cBlock.AddFrame(4, 0);
    m_cBlock.SetColor(m_iBorder, &SWinColor(255, 255, 255, 180));
    SRect sTop, sLeft, sRight, sBottom;
    sLeft.SetPosSize(0, 60, 2, 28);
    sRight.SetPosSize(2, 60, -2, 28);
    sTop.SetPosSize(0, 60, 25, 3);
    sBottom.SetPosSize(0, 63, 25, -3);
    m_cBlock.SetFrameTex(m_iBorder, &sTop, &sBottom, &sLeft, &sRight, m_sTexSize.x, m_sTexSize.y);
    m_iBack = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(m_iBack, &SWinColor(0, 0, 0, 180));
    sPart.SetPosSize(26, 60, 24, 24);
    m_cBlock.SetTex(m_iBack, &sPart, m_sTexSize.x, m_sTexSize.y);

    m_sBottomEnd.Set(20, 40);
    m_iBottom = m_cBlock.AddRects(3, 0);
    sPart.SetPosSize(0, 18, m_sBottomEnd.x, m_sBottomEnd.y);
    m_cBlock.SetTex(m_iBottom, &sPart, m_sTexSize.x, m_sTexSize.y);
    sPart.left = sPart.right + 1;
    sPart.SetWidth(139);
    sPart.SetHeight(m_sBottomEnd.y);
    m_cBlock.SetTex(m_iBottom + 1, &sPart, m_sTexSize.x, m_sTexSize.y);
    sPart.left = sPart.right + 1;
    sPart.SetWidth(m_sBottomEnd.x);
    sPart.SetHeight(m_sBottomEnd.y);
    m_cBlock.SetTex(m_iBottom + 2, &sPart, m_sTexSize.x, m_sTexSize.y);

    SWinColor sWhite(255, 255, 255);
    sPart.SetPosSize(1, 91, 20, 14);
    SRect sHover = sPart;
    SRect sDown = sPart;
    SRect sUp = sPart;
    sDown.Offset(0, 17);
    sHover.Offset(0, 34);
    for (unsigned int i = 0; i < m_cButtons.GetCount(); i++)
    {
        m_cButtons.GetList()[i].SetBlock(&m_cBlock, NULL, &m_sTexSize);
        m_cButtons.GetList()[i].SetState(DXBTN_UP, &sWhite, &sUp, 0);
        m_cButtons.GetList()[i].SetState(DXBTN_HOVER, &sWhite, &sHover, 0);
        m_cButtons.GetList()[i].SetState(DXBTN_DOWN, &sWhite, &sDown, 0);
        sUp.Offset(20, 0);
        sHover.Offset(20, 0);
        sDown.Offset(20, 0);
    }
    m_cTable.Setup(pc3D);
    m_cTable.AddColumn("Text", 100, 0);
    m_cTable.SetColumnColor(0, &SWinColor(0xb6, 0x93, 0x64));
    m_cTable.SetRowGap(-1);
    m_pcText->Setup();
    if (m_bVisible)
        m_pcText->Show(m_bVisible);
}

// FUNCTION: AOA_2_8_0 0x46f750
// ?Write@CMentorDisplay@@UAEXPAVCDataStream@@@Z
void CMentorDisplay::Write(CDataStream* pcStream)
{
    CGfxWin::Write(pcStream);
    pcStream->Write(MENTORDATAID);
    pcStream->Write(MENTORDATAVER);
    m_pcText->Write(pcStream);
}

// FUNCTION: AOA_2_8_0 0x46f860
// ?Read@CMentorDisplay@@UAE_NPAVCDataStream@@_N@Z
bool CMentorDisplay::Read(CDataStream* pcStream, bool bSize)
{
    bool bRead = CGfxWin::Read(pcStream, false);
    if (pcStream->GetReadLeft() >= sizeof(uint32) && *(uint32*)pcStream->GetReadPtr(0) == MENTORDATAID)
    {
        pcStream->Skip(sizeof(uint32));
        uint32 uVer;
        pcStream->Read(uVer);
        if ((uVer & 0xffff0000) != (MENTORDATAVER & 0xffff0000))
            return false;
        Show(false);
        bRead = m_pcText->Read(pcStream);
    }
    return bRead;
}

// FUNCTION: AOA_2_8_0 0x46f990
// ?OnWinHover@CMentorDisplay@@UAEXPAUSWinRef@@_N@Z
void CMentorDisplay::OnWinHover(SWinRef* pcRef, bool bOn)
{
    if ((pcRef->m_dwTag & MENTORBTN_TAG) != MENTORBTN_TAG)
        return;
    unsigned long dwBtn = pcRef->m_dwTag & 0xffff;
    if (bOn)
    {
        m_cHint.Show(true);
        switch (dwBtn)
        {
        case MENTORBTN_RESTART:
            m_cHint.SetText("Restart selected topic");
            break;
        case MENTORBTN_STOP:
            m_cHint.SetText("Stop topic");
            break;
        case MENTORBTN_PREV:
            m_cHint.SetText("Previous topic");
            break;
        case MENTORBTN_NEXT:
            m_cHint.SetText("Next topic");
            break;
        case MENTORBTN_TOPICS:
            m_cHint.SetText("Show topic list");
            break;
        }
    }
    else
        m_cHint.Show(false);
}

// FUNCTION: AOA_2_8_0 0x46fa60
// ?OnWinSized@CMentorDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CMentorDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == m_sRef.m_iId)
    {
        Layout();
        m_cTable.SetColumnWidth(0, m_cTable.m_sInner.GetWidth());
    }
}

// FUNCTION: AOA_2_8_0 0x46faa0
// ?OnWinScreenMoved@CMentorDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CMentorDisplay::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        Layout();
}

// FUNCTION: AOA_2_8_0 0x46fac0
// ?WinChangedVisibile@CMentorDisplay@@UAEXPAUSWinRef@@_N@Z
void CMentorDisplay::WinChangedVisibile(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        m_pcText->Show(bOn);
}

// FUNCTION: AOA_2_8_0 0x46faf0
// ?OnPress@CMentorDisplay@@UAEXPAVCWinBtn@@_N1@Z
void CMentorDisplay::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if ((pcBtn->m_sRef.m_dwTag & MENTORBTN_TAG) != MENTORBTN_TAG || !bDown)
        return;
    switch (pcBtn->m_sRef.m_dwTag & 0xffff)
    {
    case MENTORBTN_RESTART:
        m_pcText->ShowLesson();
        break;
    case MENTORBTN_STOP:
        m_pcText->Stop();
        break;
    case MENTORBTN_PREV:
        m_pcText->PrevLesson();
        break;
    case MENTORBTN_NEXT:
        m_pcText->NextLesson();
        break;
    case MENTORBTN_TOPICS:
        m_cTopics.ShowDrop(!m_cTopics.IsOpen());
        break;
    case MENTORBTN_CLOSE:
        Show(false);
        m_pcText->m_pcShip->SetEnabled(false);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x46fbe0
// ?Layout@CMentorDisplay@@QAEXXZ
void CMentorDisplay::Layout()
{
    SRect sWin = m_sScreen;
    SRect sPlace;
    sPlace.SetPosSize(sWin.left, sWin.top, m_sTopLeft.x, m_sTopLeft.y);
    m_cBlock.SetRect(m_iTop, &sPlace);
    sPlace.left = sPlace.right + 1;
    sPlace.SetWidth(sWin.right - sWin.left + 1 - m_sTopLeft.x - m_sTopRight.x);
    sPlace.SetHeight(m_sTopLeft.y);
    m_cBlock.SetRect(m_iTop + 1, &sPlace);
    sPlace.left = sPlace.right + 1;
    sPlace.SetWidth(m_sTopRight.x);
    sPlace.SetHeight(m_sTopRight.y);
    m_cBlock.SetRect(m_iTop + 2, &sPlace);

    sPlace.SetPosSize(sWin.left - 5, sWin.bottom - m_sBottomEnd.y, m_sBottomEnd.x, m_sBottomEnd.y);
    m_cBlock.SetRect(m_iBottom, &sPlace);
    sPlace.left = sPlace.right + 1;
    sPlace.SetWidth(sWin.GetWidth() - m_sBottomEnd.x * 2 + 9);
    sPlace.SetHeight(m_sBottomEnd.y);
    m_cBlock.SetRect(m_iBottom + 1, &sPlace);
    sPlace.left = sPlace.right + 1;
    sPlace.SetWidth(m_sBottomEnd.x);
    sPlace.SetHeight(m_sBottomEnd.y);
    m_cBlock.SetRect(m_iBottom + 2, &sPlace);

    sPlace = sWin;
    sPlace.top += m_sTopLeft.y;
    sPlace.bottom -= m_sBottomEnd.y;
    m_cBlock.SetFrame(m_iBorder, &sPlace, &SWinPoint(2, 3));
    sPlace.left += 2;
    sPlace.right -= 2;
    sPlace.top += 3;
    sPlace.bottom -= 3;
    m_cBlock.SetRect(m_iBack, &sPlace);

    sPlace.SetPosSize(0, m_sTopLeft.y, m_sInner.GetWidth(), m_sInner.GetHeight() - m_sBottomEnd.y - m_sTopLeft.y);
    m_cTable.SetMargins(10, 10, 10, 7);
    m_cTable.SetRect(&sPlace);

    sPlace.SetPosSize(20, m_sWindow.GetHeight() - 17, 20, 14);
    for (unsigned int i = 0; i <= MENTORBTN_NEXT; i++)
    {
        m_cButtons[i].SetRect(&sPlace);
        sPlace.left += 20;
        sPlace.right += 20;
    }
    sPlace.left += 5;
    sPlace.right = m_sWindow.GetWidth() - 17;
    m_cHint.SetRect(&sPlace);
    sPlace.SetPosSize(m_sWindow.GetWidth() - 16, m_sWindow.GetHeight() - 36, 20, 14);
    m_cButtons[MENTORBTN_TOPICS].SetRect(&sPlace);
    sPlace.SetPosSize(m_sWindow.GetWidth() - 20, 3, 20, 14);
    m_cButtons[MENTORBTN_CLOSE].SetRect(&sPlace);
    sPlace.left = 9;
    sPlace.top = m_sWindow.GetHeight() - 38;
    sPlace.right = m_sWindow.GetWidth() - 19;
    sPlace.SetHeight(17);
    m_cTopics.SetRect(&sPlace);
}

// FUNCTION: AOA_2_8_0 0x470000
// ?Draw@CMentorDisplay@@QAEXPAUIDirect3DDevice7@@_N@Z
void CMentorDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_bVisible)
        return;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
    if (bScene)
        piDevice->BeginScene();
    m_cBlock.Draw(piDevice);
    m_cTable.Draw(piDevice);
    m_cHint.Draw(piDevice);
    m_cTopics.Draw(piDevice);
    if (bScene)
        piDevice->EndScene();
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}


// Enter goes to the next lesson.
// FUNCTION: AOA_2_8_0 0x470130
// ?OnKey@CMentorDisplay@@UAE_NPAVCKeyMgr@@@Z
bool CMentorDisplay::OnKey(CKeyMgr* pcKeyMgr)
{
    bool bUsed = false;
    if (g_cLoginInfo.IsNewAccount() && g_cLoginInfo.IsOffline())
    {
        bUsed = CGfxWin::OnKey(pcKeyMgr);
        if (!bUsed)
        {
            bUsed = true;
            switch (pcKeyMgr->m_byLastChar)
            {
            case VK_RETURN:
                m_pcText->NextLesson();
                break;
            default:
                bUsed = false;
                break;
            }
        }
    }
    return bUsed;
}

// Compiled from the headers in this file.
// TEMPLATE: AOA_2_8_0 0x470190
// ?Remove@?$CVarArray@VCDxWinBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4704f0
// ?Add@?$CVarArray@VCDxWinBtn@@@@QAEIIPBVCDxWinBtn@@@Z
// SYNTHETIC: AOA_2_8_0 0x4709b0
// ??_ECDxWinBtn@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x470a10
// ??4CDxWinText@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x470d50
// ??4CGfxWin@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x471160
// ??4SWinRef@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x471190
// ??4SWinSaved@@QAEAAU0@ABU0@@Z
