// AoAClientCode\OptionsDisplay.cpp: the options window that Esc opens in flight,
// with the pages for the controls and the fighters.
#include "StdAfx.h"
#include <math.h>
#include "OptionsDisplay.hpp"
#include "../DirectXCode/Dx3DSurface.hpp"
#include "../DirectXCode/DxSurface.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/ResMgr.hpp"

extern CResMgr g_cResMgr;                                               // 0x5e4200
extern CTimer* g_pTimer;                                                // 0x5e350c

// Only what is needed here: AoAScene.h has its own short forms of the windows.
class CAoAScene
{
public:
    void SetUnk1b6(bool bOn);           // 0x44f230
};
extern CAoAScene* g_pScene;                                             // 0x5e3524

// How the player flies (AoA_Scene.cpp sets it).
struct SFlightInput
{
    DWORD m_dwUnk0 : 11;
    DWORD m_bMouse : 1;                 // bit 11 flying with the mouse
};
extern SFlightInput g_sFlightInput;                                     // 0x5e3904

D3DMATRIX IdentityMatrix();                                             // 0x518260

// FUNCTION: 0x477de0 ??0COptionsMsgWin@@QAE@XZ
COptionsMsgWin::COptionsMsgWin()
    : CGfxWin(NULL)
{
    m_pcTextMgr = NULL;
    m_dwText = 0;
    m_iLayer = 0;
    m_cFrame.Setup(true, true, false, 0);
    m_cFrame.AddFrame(true);
    m_cFrame.AddFrame(true);
    m_cFrame.SetColor(0, 8, 0xff202020);
    m_cFrame.SetColor(8, 8, 0x94181b26);
}

// FUNCTION: 0x477f70 ?OnWinScreenMoved@COptionsMsgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void COptionsMsgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    m_cFrame.SetFramePosition(0, (RECT*)psScreen, 4.0f, 0, 1.0f);
    SRect sInner = *psScreen;
    sInner.left += 2;
    sInner.right -= 2;
    sInner.top += 2;
    sInner.bottom -= 2;
    m_cFrame.SetFramePosition(8, (RECT*)&sInner, 3.0f, 0, 1.0f);
}

// FUNCTION: 0x477fe0 ?OnWinSized@COptionsMsgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void COptionsMsgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    m_cFrame.SetFramePosition(0, (RECT*)psScreen, 4.0f, 0, 1.0f);
    SRect sInner = *psScreen;
    sInner.left += 2;
    sInner.right -= 2;
    sInner.top += 2;
    sInner.bottom -= 2;
    m_cFrame.SetFramePosition(8, (RECT*)&sInner, 3.0f, 0, 1.0f);
}

// FUNCTION: 0x4780d0 ?CreateWin@COptionsItem@@QAEXHKPAVCOptionsDisplay@@@Z
void COptionsItem::CreateWin(int iKind, DWORD dwTag, COptionsDisplay* pcParent)
{
    DeleteWin();
    m_iKind = iKind;
    switch (iKind)
    {
    case ceKindWindow:
        m_pcWin = new CGfxWin(NULL);
        break;
    case ceKindButton:
        m_pcWin = new CWinBtn(NULL);
        ((CWinBtn*)m_pcWin)->AddListener(pcParent, NULL);
        break;
    default:
        m_pcWin = NULL;
        break;
    }
    if (m_pcWin)
    {
        m_pcWin->SetTag(dwTag);
        m_dwTag = dwTag;
        pcParent->AddChild(m_pcWin, false);
        m_pcWin->Attach(pcParent);
        m_pcWin->SetCanHover(true);
        m_pcWin->Show(true);
    }
}

// FUNCTION: 0x478240 ??0COptionsDisplay@@QAE@XZ
COptionsDisplay::COptionsDisplay()
    : CGfxWin(NULL), m_cTexts(true)
{
    SetName("OptionsWin_Root");
    m_dwUnk2c00 = 0;
    m_pc3D = NULL;
    m_dwChanged = 0;
    m_dwNow = 0;
    m_iTextLayer = 0;
    m_fScale = 1.0f;
    m_adwUnk38f0[0] = 0;
    SetCanActivate(true);
    m_cBack.Setup(true, true, false, 0);
    m_iState = 3;
    SetCanHover(false);
    SetDrag(false, false);
    SetUnk5b(false, false);
    Show(false);
    Attach(this);
    AddChild(&m_cFighterWin, false);
    m_cFighterWin.Show(false);
    AddChild(&m_cCtrlWin, false);
    m_cCtrlWin.Show(false);
}

// FUNCTION: 0x478710 ?Read@COptionsDisplay@@UAE_NPAVCDataStream@@_N@Z
bool COptionsDisplay::Read(CDataStream* pcStream, bool bSize)
{
    CGfxWin::Read(pcStream, false);
    return false;
}

// FUNCTION: 0x478730 ?OnKey@COptionsDisplay@@UAE_NPAVCKeyMgr@@@Z
bool COptionsDisplay::OnKey(CKeyMgr* pcKeyMgr)
{
    if (!m_bVisible)
        return false;
    if (CGfxWin::OnKey(pcKeyMgr))
        return true;
    bool bUsed = false;
    if (pcKeyMgr->m_bUnk1150)
    {
        switch (pcKeyMgr->m_byLastChar)
        {
        case VK_ESCAPE:
            Show(false);
            bUsed = true;
            break;
        case 'C':
        case 'c':
            OpenControls();
            bUsed = true;
            break;
        case 'F':
        case 'f':
            OpenFighters();
            bUsed = true;
            break;
        case 'G':
        case 'g':
            OpenInfo();
            bUsed = true;
            break;
        case 'Q':
        case 'q':
            Show(false);
            break;
        }
    }
    return bUsed;
}

inline void ToFrame(CFrame* pcFrame, CVector* pvVec)
{
    float fZ = (pcFrame->m_vDir.x * pvVec->x + pcFrame->m_vDir.y * pvVec->y) + pcFrame->m_vDir.z * pvVec->z;
    float fY = (pcFrame->m_vUp.x * pvVec->x + pcFrame->m_vUp.y * pvVec->y) + pcFrame->m_vUp.z * pvVec->z;
    pvVec->x = (pcFrame->m_vRight.y * pvVec->y + pcFrame->m_vRight.z * pvVec->z) + pcFrame->m_vRight.x * pvVec->x;
    pvVec->y = fY;
    pvVec->z = fZ;
}

// FUNCTION: 0x4788c0 ?Project@COptionsDisplay@@QAEXPBVCVector@@PAUSRect@@@Z
// Near miss: the last sums stay on the FPU stack in another order, and two registers are
// swapped.
void COptionsDisplay::Project(const CVector* pvBox, SRect* psRect)
{
    if (!m_pc3D || !psRect)
        return;
    CDxSurface* pcTarget = m_pc3D->m_pTarget;
    CFighterView* pcView = &m_cView;
    double fMiddleX = (float)((int)pcTarget->m_dwSurfWidth >> 1);
    float fDist = fMiddleX / (float)tan(1.5707963705062866 / 2);
    CVector vMin = pvBox[0] - *(CVector*)pcView->m_pvPos;
    CVector vMax = pvBox[1] - *(CVector*)pcView->m_pvPos;
    ToFrame(pcView, &vMin);
    ToFrame(pcView, &vMax);
    float fMin = fDist / vMin.z;
    vMin.x *= fMin;
    vMin.y *= fMin;
    float fMax = fDist / vMax.z;
    vMax.x *= fMax;
    vMax.y *= fMax;
    float fMiddleY = (float)((int)pcTarget->m_dwSurfHeight >> 1);
    vMax.x = fMiddleX + vMax.x;
    vMin.x = fMiddleX + vMin.x;
    vMax.y = fMiddleY - vMax.y;
    vMin.y = fMiddleY - vMin.y;
    if (vMax.x < vMin.x)
    {
        psRect->left = (int)vMax.x;
        psRect->right = (int)vMin.x;
    }
    else
    {
        psRect->left = (int)vMin.x;
        psRect->right = (int)vMax.x;
    }
    if (vMax.y < vMin.y)
    {
        psRect->top = (int)vMax.y;
        psRect->bottom = (int)vMin.y;
    }
    else
    {
        psRect->top = (int)vMin.y;
        psRect->bottom = (int)vMax.y;
    }
}

// makes the vector one long, by way of GetLength
inline void NormalizeBy(CVector& rvVec)
{
    float fLen = rvVec.GetLength();
    rvVec.x /= fLen;
    rvVec.y /= fLen;
    rvVec.z /= fLen;
}

// the same with the squares added in the other order
inline void NormalizeByZyx(CVector& rvVec)
{
    float fLen = (float)sqrt(rvVec.z * rvVec.z + rvVec.y * rvVec.y + rvVec.x * rvVec.x);
    rvVec.x /= fLen;
    rvVec.y /= fLen;
    rvVec.z /= fLen;
}

inline CGfxBoxItem* GetBox(CGfxObj* pcObj, unsigned int uIndex)
{
    CLinkIDNode<CGfxBoxItem, unsigned int>* pcNode = pcObj->m_cBoxes.GetNode(uIndex);
    if (pcNode)
        return pcNode->GetItem();
    return NULL;
}

// FUNCTION: 0x478ad0 ?Setup@COptionsDisplay@@QAEXPAVCDx3DSurface@@@Z
// Near miss: the frame has 12 bytes more, and registers and the order of a few loads differ.
void COptionsDisplay::Setup(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;
    m_cFighterWin.Setup(pc3D);
    m_cCtrlWin.Setup(pc3D);
    CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load("optionsdisplay");
#line 369 "D:\\dv\\aoa\\src\\AoAClientCode\\OptionsDisplay.cpp"
    AOA_ASSERT(pcGfxObj);
    float fDist = ((int)m_pc3D->m_pTarget->GetSurfWidth() >> 1) / (float)tan(1.5707963705062866 / 2);
    SRect sBack;
    sBack.SetPosSize(0, 0, pc3D->m_pTarget->m_dwSurfWidth, pc3D->m_pTarget->m_dwSurfHeight);
    m_cBack.Enable(true);
    m_cBack.SetPosition(0, &sBack, 0.99999f, 65535.0f);
    m_cBack.SetAllColors(SGfxColor(0, 0, 0));
    m_uTextTextureID = g_pDx7Api->GetImageMgr()->Load("odtextur.tga", 0, 0, 0);
#line 384
    AOA_ASSERT(m_uTextTextureID);
    // the camera that the 3D object was made for
    CGfxBoxItem* pcCamera = GetBox(pcGfxObj, 0);
    AOA_ASSERT(pcCamera);
    CVector vDir;
    vDir = *(CVector*)&pcCamera->m_sData.m_vTarget - pcCamera->GetPos();
    NormalizeByZyx(vDir);
    CVector vRight;
    vRight.Cross(CVector(0, 1.0f, 0), vDir);
    NormalizeByZyx(vRight);
    CVector vUp;
    vUp.Cross(vDir, vRight);
    NormalizeBy(vUp);
    m_cView.SetView(&vDir, &vUp, &vRight);
    m_cView.SetEye(pcCamera->GetPos().x, pcCamera->GetPos().y, pcCamera->GetPos().z);
    m_cView.SetTarget(pcCamera->m_sData.m_vTarget);
    m_cView.Update(100);
    m_fScale = fDist / pcCamera->GetPos().z;

    int iItem = 0;
    for (CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext, iItem++)
    {
        CGfxMesh* pcMesh = pcNode->GetItem();
        COptionsItem* pcItem = AddItem();
        CDxMesh* pcDxMesh = &pcItem->m_cMesh;
        pcMesh->m_bVisible = true;
        if (pcMesh->m_cName.CompareWild("B_", false))
        {
            pcMesh = m_cGfxObj.AddMesh(*pcMesh);
            pcMesh->RemoveStageState(0, 0);
            pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            pcMesh->SetStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            pcMesh->SetStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            pcDxMesh->Setup(false, true, false, 1);
            pcDxMesh->SetName(pcMesh->m_cName);
            pcDxMesh->Build(pcMesh, false);
            CGfxList* pcList = pcDxMesh;
            pcList->SetAllColors(SGfxColor(0xff, 0xff, 0xff));
            pcItem->m_cFrame = pcMesh->m_cNode.m_cFrame;
            if (pcMesh->m_cName.Compare("B_Quit", false))
                OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_QUIT, "OD_Quit", pcMesh);
            else if (pcMesh->m_cName.CompareWild("B_Contr", false))
                OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_CONTROLS, "OD_Controls", pcMesh);
            else if (pcMesh->m_cName.CompareWild("B_Fighter", false))
                OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_FIGHTER, "OD_Controls", pcMesh);
            else if (pcMesh->m_cName.CompareWild("B_Info", false))
                OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_INFO, "OD_GloveCfg", pcMesh);
            else
            {
                SGfxColor sGrey;
                sGrey.Set(0x80, 0x80, 0x80, 0x80);
                pcDxMesh->SetAllColors(sGrey);
            }
        }
        else if (pcMesh->m_cName.Compare("NavBar", false))
        {
            pcItem->m_iKind = COptionsItem::ceKindMesh;
            pcDxMesh->Setup(false, true, false, 1);
            pcDxMesh->Build(pcMesh, false);
            CGfxList* pcList = pcDxMesh;
            pcList->SetAllColors(SGfxColor(0xff, 0xff, 0xff));
            pcItem->m_cFrame = pcMesh->m_cNode.m_cFrame;
            pcItem->m_dwTag = OPTIONSTAG_MESH | iItem;
        }
        if (pcDxMesh->GetVertexCount())
            pcDxMesh->SetGfxItem(pcMesh);
    }

    CDxTextMgr* pcTextMgr = g_pDx7Api->m_pTextMgr;
    m_iTextLayer = pcTextMgr->AddLayer();
    m_pcMsgWin = new COptionsMsgWin;
    m_pcMsgWin->SetName("MsgBox");
    AddChild(m_pcMsgWin, true);
    m_pcMsgWin->CreateText(pcTextMgr, m_iTextLayer);
    SRect sRect;
    int iY = (int)(m_fScale * 5.0f);
    sRect.SetPosSize((m_sWindow.GetWidth() - 200) >> 1, iY, 200, 25);
    m_pcMsgWin->SetRect(&sRect);
    m_pcMsgWin->SetAutoHide(true, 3000);
    m_pcMsgWin->SetTextColor(0x87, 0x99, 0x72, 0xff);

    m_pcInfoWin = new COptionsMsgWin;
    AddChild(m_pcInfoWin, true);
    m_pcInfoWin->CreateText(pcTextMgr, m_iTextLayer);
    sRect.SetPosSize((m_sWindow.GetWidth() - 300) >> 1, m_sWindow.GetHeight() - 100, 300, 30);
    m_pcInfoWin->SetRect(&sRect);
    m_pcInfoWin->SetTextColor(0xff, 0, 0, 0xff);
    m_pcInfoWin->SetAutoHide(true, 3000);
    m_pcInfoWin->Show(false);
    m_cFighterWin.Show(true);
    m_cCtrlWin.Show(false);
}

// FUNCTION: 0x479530 ?SelectFighter@COptionsDisplay@@QAEXPBDH@Z
void COptionsDisplay::SelectFighter(const char* pcName, int iArg)
{
    m_cFighterWin.SelectFighter(pcName, iArg);
}

// FUNCTION: 0x479550 ?ShowMessage@COptionsDisplay@@QAEXPBD@Z
void COptionsDisplay::ShowMessage(const char* pcText)
{
    SetMessage(pcText);
}

// FUNCTION: 0x4795a0 ?ShowControls@COptionsDisplay@@QAEXXZ
void COptionsDisplay::ShowControls()
{
    OpenControls();
}

// FUNCTION: 0x4795d0 ?Update@COptionsDisplay@@QAEXPAK@Z
void COptionsDisplay::Update(DWORD* pdwNow)
{
    if (!m_bVisible)
        return;
    if (m_cFighterWin.m_bVisible)
        m_cFighterWin.Update(pdwNow);
    else if (m_cCtrlWin.m_bVisible)
        m_cCtrlWin.UpdateTables((int)pdwNow);
    g_pDx7Api->m_pTextMgr->SetLayer(m_iTextLayer);
    m_dwNow = *pdwNow;
}

// FUNCTION: 0x479630 ?OnWinShown@COptionsDisplay@@UAEXPAUSWinRef@@_N@Z
void COptionsDisplay::OnWinShown(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == GetId())
    {
        g_cLog.Printf("Debug (COptionsDisplay::WinChangedVisibile) IsVisible(%d)", bOn);
        if (bOn)
        {
            if (g_pTimer)
            {
                SetState(1, g_pTimer->m_dwNow);
                g_pScene->SetUnk1b6(true);
            }
        }
        else if (g_pTimer)
        {
            SetState(3, g_pTimer->m_dwNow);
            g_pScene->SetUnk1b6(!g_sFlightInput.m_bMouse);
        }
    }
    else
    {
        COptionsItem* pcItem = FindItem(pcRef->m_dwTag);
        if (pcItem)
            pcItem->m_bShown = bOn;
    }
}

// FUNCTION: 0x479720 ?OnPress@COptionsDisplay@@UAEXPAVCWinBtn@@_N1@Z
void COptionsDisplay::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    DWORD dwTag = pcBtn->GetTag();
    int iBtn = dwTag & 0xff;
    if ((dwTag & OPTIONSTAG_KIND) != OPTIONSTAG_BUTTON)
        return;
    COptionsItem* pcItem = FindItem(dwTag);
    if (pcItem)
    {
        if (bDown)
        {
            CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line 716
            AOA_ASSERT(pcMesh);
            pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            pcItem->m_cMesh.SetAllColors(SGfxColor(0xff, 0, 0));
        }
        else
        {
            CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line 726
            AOA_ASSERT(pcMesh);
            pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            pcItem->m_cMesh.SetAllColors(SGfxColor(0xff, 0xff, 0xff));
        }
    }
    if (bDown)
        return;
    switch (iBtn)
    {
    case OPTIONSBTN_QUIT:
        if (bInside)
        {
            SetMessage("'Esc' for cockpit.");
            SetInfo("Alt-Q to quit game.");
        }
        break;
    case OPTIONSBTN_CONTROLS:
        OpenControls();
        break;
    case OPTIONSBTN_FIGHTER:
        OpenFighters();
        break;
    case OPTIONSBTN_INFO:
        OpenInfo();
        break;
    }
}

// FUNCTION: 0x4799e0 ?OnWinHover@COptionsDisplay@@UAEXPAUSWinRef@@_N@Z
void COptionsDisplay::OnWinHover(SWinRef* pcRef, bool bOn)
{
    if ((pcRef->m_dwTag & OPTIONSTAG_KIND) != OPTIONSTAG_BUTTON)
        return;
    COptionsItem* pcItem = FindItem(pcRef->m_dwTag);
    if (pcItem)
    {
        CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line 789
        AOA_ASSERT(pcMesh);
        if (bOn)
        {
            pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            pcItem->m_cMesh.SetAllColors(SGfxColor(0x32, 0x80, 0xff));
            pcItem->m_bHover = true;
        }
        else
        {
            pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            pcItem->m_cMesh.SetAllColors(SGfxColor(0xff, 0xff, 0xff));
            pcItem->m_bHover = false;
        }
    }
}

// FUNCTION: 0x479b10 ?OnWinScreenMoved@COptionsDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void COptionsDisplay::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    g_cLog.Printf("OD sp 1 ");
    DWORD dwTag = pcRef->m_dwTag;
    DWORD dwKind = pcRef->m_dwTag;
    dwKind &= OPTIONSTAG_KIND;
    int iId = pcRef->m_iId;
    if (iId == GetId())
        m_cFighterWin.MoveTo(m_sInner.left, m_sInner.top);
    else if (dwKind == OPTIONSTAG_BUTTON)
        FindItem(dwTag);
}

// FUNCTION: 0x479b90 ?OnWinSized@COptionsDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void COptionsDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    DWORD dwTag = pcRef->m_dwTag;
    DWORD dwKind = pcRef->m_dwTag;
    dwKind &= OPTIONSTAG_KIND;
    int iId = pcRef->m_iId;
    if (iId == GetId())
        m_cFighterWin.SetSize(m_sInner.GetWidth(), m_sInner.GetHeight());
    else if (dwKind == OPTIONSTAG_BUTTON)
        FindItem(dwTag);
}

// FUNCTION: 0x479c10 ?Render@COptionsDisplay@@QAEXPAUIDirect3DDevice7@@H@Z
void COptionsDisplay::Render(IDirect3DDevice7* piDevice, int iArg)
{
    if (!m_bVisible || m_iState == 3)
        return;
    bool bScene = (bool&)iArg;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
    g_pDx7Api->GetImageMgr()->Unknown534390();
    pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
    pcStages->Set(0, D3DTSS_COLOROP, 3);
    pcStages->Set(0, D3DTSS_COLORARG2, 0);
    pcStages->Set(0, D3DTSS_ALPHAOP, 3);
    pcStages->Set(0, D3DTSS_ALPHAARG2, 0);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_CLIPPING, FALSE);
    g_pDx7Api->m_c3DSurface.SetProjection(1.5707963705f, 10.0f, 2000.0f, false);
    if (bScene)
        piDevice->BeginScene();
    pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
    m_cBack.Draw(piDevice, 0);
    pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    if (m_cFighterWin.m_bVisible)
        m_cFighterWin.Draw(piDevice, false);
    else if (m_cCtrlWin.m_bVisible)
        m_cCtrlWin.Draw(piDevice, false);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cView.GetView());
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
    g_pDx7Api->GetImageMgr()->SetTexture(m_uTextTextureID, 0, 0);
    for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        COptionsItem* pcItem = pcNode->GetItem();
        if (pcItem->IsShown())
        {
            if (pcItem->GetTextureID())
            {
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            }
            else
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            pcItem->GetMesh().DrawPrimitive(NULL, piDevice, 0);
        }
    }
    m_pcInfoWin->Draw(pcStages, piDevice);
    m_pcMsgWin->Draw(pcStages, piDevice);
    if (bScene)
        piDevice->EndScene();
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
    pcStates->Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

// Compiled from the headers in this file.
// FUNCTION: 0x477eb0 ??_GCOptionsMsgWin@@UAEPAXI@Z
// FUNCTION: 0x477ed0 ??1COptionsMsgWin@@UAE@XZ
// FUNCTION: 0x478050 ??1COptionsItem@@QAE@XZ
// FUNCTION: 0x4784d0 ??1COptionsDisplay@@UAE@XZ
// FUNCTION: 0x4784b0 ??_GCOptionsDisplay@@UAEPAXI@Z
// FUNCTION: 0x466600 ??1CFighterView@@QAE@XZ
// FUNCTION: 0x469ab0 ??1?$CVarArray@VCDxMesh@@@@QAE@XZ
// FUNCTION: 0x47a040 ?GetNode@?$CLinkIDList@VCGfxBoxItem@@I@@QAEPAV?$CLinkIDNode@VCGfxBoxItem@@I@@I@Z
// FUNCTION: 0x47a0a0 ?AddNode@?$CLinkIDList@VCOptionsItem@@I@@QAEPAV?$CLinkIDNode@VCOptionsItem@@I@@XZ
// FUNCTION: 0x47a240 ??_G?$CLinkIDNode@VCOptionsItem@@I@@UAEPAXI@Z
// FUNCTION: 0x47a370 ?FindNode@COptionsDisplay@@QAEPAV?$CLinkIDNode@VCOptionsItem@@I@@KPBD@Z
// FUNCTION: 0x456650 ?Remove@?$CVarArray@USChaseMove@@@@QAEXJJ@Z
