// AoAClientCode\FighterSelectWin.cpp: the window that shows the fighters and
// their configurations and changes the player's.
#include "StdAfx.h"
#include <math.h>
#include "FighterSelectWin.hpp"
#include "OptionsDisplay.hpp"
#include "ClientComm.h"
#include "../DirectXCode/Dx3DSurface.hpp"
#include "../DirectXCode/DxSurface.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../GfxCode/GameWndMgr.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAIncludeCode/ResMgr.hpp"

extern CResMgr g_cResMgr;                                               // 0x5e4200

D3DMATRIX IdentityMatrix();                                             // 0x518260
D3DMATRIX ScaleMatrix(float fScale);                                    // 0x518640
D3DMATRIX MultiplyMatrix(const D3DMATRIX& rsA, const D3DMATRIX& rsB);   // 0x5186b0

// These are here since functions elsewhere depend on how many
// declarations the headers have.
struct SFullColor : public SGfxColor
{
    SFullColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) { Set(ucRed, ucGreen, ucBlue, ucAlpha); }
};

inline const CVector& GetMin(const CGfxBox& rcBox) { return *(CVector*)&rcBox.m_vMin; }
inline const CVector& GetMax(const CGfxBox& rcBox) { return *(CVector*)&rcBox.m_vMax; }
inline unsigned int GetWidth(CDx7Api* pcApi) { return pcApi->m_uWidth; }
inline unsigned int GetHeight(CDx7Api* pcApi) { return pcApi->m_uHeight; }

// makes the vector one long, by way of GetLen
inline void NormalizeBy(CVector& rvVec)
{
    float fLen = rvVec.GetLen();
    rvVec.x /= fLen;
    rvVec.y /= fLen;
    rvVec.z /= fLen;
}

inline void PutPos(CMatrix& rcMatrix, float fX, float fY, float fZ)
{
    CVector vPos(fX, fY, fZ);
    rcMatrix.m_vPos.x = vPos.x;
    rcMatrix.m_vPos.y = vPos.y;
    rcMatrix.m_vPos.z = vPos.z;
}

// adds a string's text, as CStr::Append does, but by the string's own length
inline void AppendStr(CStr& rcTo, const CStr& rcStr)
{
    unsigned int uLen = rcStr.m_uLength;
    if (rcTo.m_uAlloc - rcTo.m_uLength > uLen)
    {
        strcpy(rcTo.m_pcStr + rcTo.m_uLength, rcStr.Str());
        rcTo.UpdateLength();
    }
    else
    {
        const char* pcOld = rcTo.Str();
        rcTo.Format("%s%s", pcOld, rcStr.Str());
    }
}

// sorts names, not minding the case
// FUNCTION: 0x465f70 ?SortNames@@YAXAAV?$CVarArray@VCStr@@@@@Z
// Near miss: the original keeps i in the parameter's place on the stack.
void SortNames(CVarArray<CStr>& rcNames)
{
    for (int i = 0; i + 1 < (int)rcNames.GetCount(); i++)
    {
        for (int j = i; j >= 0; j--)
            if (_stricmp(rcNames[i + 1].Str(), rcNames[j].Str()) >= 0)
                break;
        j++;
        if (j != i)
        {
            CStr cTemp(rcNames[j]);
            rcNames[j] = rcNames[i + 1];
            rcNames[i + 1] = cTemp;
        }
    }
}

// FUNCTION: 0x466110 ?CreateWin@CFighterItem@@QAEXHKPAVCFighterSelectWin@@@Z
void CFighterItem::CreateWin(int iKind, DWORD dwTag, CFighterSelectWin* pcParent)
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

// FUNCTION: 0x466280 ??0CFighterSelectWin@@QAE@XZ
// Near miss: the original loads the hit test's flags after the stores before it.
CFighterSelectWin::CFighterSelectWin()
    : CGfxWin(NULL), m_cTexts(true), m_cBlock(0)
{
    SetName("OptionsWin_FighterSelect");
    m_pc3D = NULL;
    m_dwUnk120 = 0;
    m_uTextureID = 0;
    m_pcShowGfxObj = NULL;
    m_pcDxObj = NULL;
    m_iTextLayer = 1;
    m_fScale = 1.0f;
    m_cMeshes.SetSize(2);
    m_cHitTest.m_bUnk10 = true;
    m_iPage = 1;
    m_cHitTest.m_dwUnk0c |= 1;
    m_cBlock.Setup(1, 1, 0, 1);
    m_iTrack = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(m_iTrack, 0xff000000);
    m_iThumb = m_cBlock.AddFrame(4, 0);
    m_cBlock.SetColor(m_iThumb, 0xff1d1e1f);
    SetCanHover(false);
    SetDrag(false, false);
    SetUnk5b(false, false);
    Show(false);
    Attach(this);
    AddChild(&m_cSlider, false);
    m_cSlider.AddListener(this, this);
    m_dwConfig = 0;
}

// FUNCTION: 0x466630 ??1CFighterSelectWin@@UAE@XZ
// Near miss: the original calls Remove for the hits and expands the items' DeleteNode.
CFighterSelectWin::~CFighterSelectWin()
{
}

inline void ToFrame(CFrame* pcFrame, CVector* pvVec)
{
    float fZ = (pcFrame->m_vDir.x * pvVec->x + pcFrame->m_vDir.y * pvVec->y) + pcFrame->m_vDir.z * pvVec->z;
    float fY = (pcFrame->m_vUp.x * pvVec->x + pcFrame->m_vUp.y * pvVec->y) + pcFrame->m_vUp.z * pvVec->z;
    pvVec->x = (pcFrame->m_vRight.y * pvVec->y + pcFrame->m_vRight.z * pvVec->z) + pcFrame->m_vRight.x * pvVec->x;
    pvVec->y = fY;
    pvVec->z = fZ;
}

// FUNCTION: 0x4668c0 ?Project@CFighterSelectWin@@QAEXPAUSRect@@PAVCGfxItemBase@@PBU_D3DVECTOR@@M@Z
// Near miss: one store comes a place earlier here.
void CFighterSelectWin::Project(SRect* psRect, CGfxItemBase* pcItem, const D3DVECTOR* pvEye, float fScale)
{
    CVector vMin = GetMin(pcItem->m_cBox) - *(CVector*)pvEye;
    CVector vMax = GetMax(pcItem->m_cBox) - *(CVector*)pvEye;
    vMin += pcItem->GetPos();
    vMax += pcItem->GetPos();
    CFighterView* pcView = &m_cView;
    ToFrame(pcView, &vMin);
    ToFrame(pcView, &vMax);
    float fMin = fScale / vMin.z;
    vMin.x *= fMin;
    vMin.y *= fMin;
    float fMax = fScale / vMax.z;
    vMax.x *= fMax;
    vMax.y *= fMax;
    float fMiddleX = (float)(int)(::GetWidth(g_pDx7Api) >> 1);
    float fMiddleY = (float)(int)(::GetHeight(g_pDx7Api) >> 1);
    vMax.x = fMiddleX + vMax.x;
    vMin.x = fMiddleX + vMin.x;
    vMax.y = fMiddleY - vMax.y;
    vMin.y = fMiddleY - vMin.y;
    if (vMax.x < vMin.x)
    {
        psRect->left = (int)vMax.x;
        psRect->right = (int)vMin.x - 1;
    }
    else
    {
        psRect->left = (int)vMin.x;
        psRect->right = (int)vMax.x - 1;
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

inline DWORD MakeColor(int iAlpha, int iRed, int iGreen, int iBlue)
{
    return (((((iAlpha << 8) | iRed) << 8) | iGreen) << 8) | iBlue;
}

// FUNCTION: 0x466b50 ?Setup@CFighterSelectWin@@QAEXPAVCDx3DSurface@@@Z
// Near miss: the original calls GetLengthSq three times; we expand it. The registers of the
// floor's loops and the size of the frame differ too.
void CFighterSelectWin::Setup(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;
    CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load("fighterselect");
#line 243 "D:\\dv\\aoa\\src\\AoAClientCode\\FighterSelectWin.cpp"
    AOA_ASSERT(pcGfxObj);
    m_uTextureID = g_pDx7Api->GetImageMgr()->Load("odtextur.tga", 0, 0, 0);
#line 248
    AOA_ASSERT(m_uTextureID);

    // the camera that the 3D object was made for
    CGfxBoxItem cCamera;
    cCamera.SetPos(0, 0, 512.0f);
    cCamera.m_sData.m_vTarget = CVector(0, 0, 0);
    CGfxBoxItem* pcCamera = &cCamera;
#line 258
    AOA_ASSERT(pcCamera);
    float fDist = ((int)m_pc3D->m_pTarget->m_dwSurfWidth >> 1) / (float)tan(1.5707963705062866 / 2);
    CVector vDir;
    vDir = -pcCamera->GetPos();
    NormalizeBy(vDir);
    CVector vRight;
    vRight.Cross(CVector(0, 1.0f, 0), vDir);
    NormalizeBy(vRight);
    CVector vUp;
    vUp.Cross(vDir, vRight);
    NormalizeBy(vUp);
    m_cView.SetView(&vDir, &vUp, &vRight);
    m_cView.SetEye(pcCamera->GetPos().x, pcCamera->GetPos().y, pcCamera->GetPos().z);
    m_cView.m_vTarget = pcCamera->m_sData.m_vTarget;
    m_cView.Update(100);
    m_fScale = fDist / pcCamera->GetPos().z;

    CDxMesh* pcTextMesh = NULL;
    int iItem = 0;
    for (CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxMesh* pcMesh = pcNode->GetItem();
        CFighterItem* pcItem = AddItem();
        CDxMesh* pcDxMesh = &pcItem->m_cMesh;
        pcDxMesh->m_bUseMatrix = true;
        pcMesh->m_bVisible = true;
        if (pcMesh->m_cName.Compare("grid", false))
        {
            // the lines of the floor, from black in front to grey and back
            pcItem->m_iKind = CFighterItem::ceKindLines;
            pcDxMesh->Setup(false, true, false, 1);
            pcDxMesh->BuildEdges(pcMesh, false);
            int iLines = pcDxMesh->GetVertexCount() / 9 / 2;
            int iVertex = 0;
            for (int i = 0; i < iLines; i++)
            {
                int iColor = i * (120 / iLines);
                pcDxMesh->SetColor(iVertex, 7, MakeColor(0xff, iColor, iColor, iColor));
                pcDxMesh->SetColor(iVertex + 7, 2, 0);
                iVertex += 9;
            }
            for (i = 0; i < iLines; i++)
            {
                int iColor = i * (120 / iLines);
                iColor = 120 - iColor;
                pcDxMesh->SetColor(iVertex, 7, MakeColor(0xff, iColor, iColor, iColor));
                pcDxMesh->SetColor(iVertex + 7, 2, 0);
                iVertex += 9;
            }
            m_vFrontPos = pcMesh->m_cVertices[41].m_vPos;
            m_vFrontPos += pcMesh->GetWorldPosRef();
            m_vBackPos = pcMesh->m_cVertices[120].m_vPos;
            m_vBackPos += pcMesh->GetWorldPosRef();
            *(CModelFrame*)pcItem = pcMesh->m_cNode.m_cFrame;
            pcItem->m_dwTag = FIGHTERTAG_MESH | iItem;
        }
        else if (pcMesh->m_cName.Compare("grid2", false))
        {
        }
        else if (pcMesh->m_cName.Compare("Text-Ftrs", false))
        {
            pcDxMesh->Setup(true, true, false, 1);
            pcDxMesh->Enable(true);
            pcDxMesh->SetColor(0, 4, 0xffffffff);
            pcItem->m_uTextureID = m_uTextureID;
            pcItem->m_iKind = CFighterItem::ceKindMesh;
            pcTextMesh = pcDxMesh;
        }
        else if (pcMesh->m_cName.Compare("ListBox", false))
        {
            SRect sRect;
            Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
            m_sListSize.Set(sRect.GetWidth(), sRect.GetHeight());
            m_cFighters.SetRect((RECT*)&sRect);
            m_sNamePos.Set(m_cFighters.m_rcWin.left + ((SRect*)&m_cFighters.m_rcWin)->GetWidth() + 42, m_cFighters.m_rcWin.top - 21);
        }
        else if (pcMesh->m_cName.Compare("ConfigList", false))
        {
            SRect sRect;
            Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
            m_sConfigSize.Set(sRect.GetWidth(), sRect.GetHeight());
            m_cConfigs.SetRect((RECT*)&sRect);
            pcItem->m_bShown = false;
        }
        else if (pcMesh->m_cName.Compare("SliderRect", false))
        {
            SRect sRect;
            Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
            m_cSlider.SetRect(&sRect);
        }
        else
        {
            pcItem->m_iKind = CFighterItem::ceKindMesh;
            pcDxMesh->Setup(false, true, false, 1);
            pcDxMesh->Build(pcMesh, false);
            pcDxMesh->m_bUseTextures = false;
            CGfxList* pcList = pcDxMesh;
            pcList->SetAllColors(SGfxColor(0xff, 0xff, 0xff));
            *(CModelFrame*)pcItem = pcMesh->m_cNode.m_cFrame;
            pcItem->m_dwTag = FIGHTERTAG_MESH | iItem;
            pcItem->m_uTextureID = m_uTextureID;
        }
        if (pcDxMesh->GetVertexCount())
            pcDxMesh->SetGfxItem(pcMesh);
        iItem++;
    }

    if (pcTextMesh)
    {
        // the heading above the fighters
        SRect sRect;
        sRect.SetPosSize(m_cFighters.m_rcWin.left - (int)(m_fScale * -22.0f), m_cFighters.m_rcWin.top - (int)(m_fScale * 30.0f),
            (int)(m_fScale * 80.0f), (int)(m_fScale * 27.0f));
        pcTextMesh->SetPosition(0, &sRect, 0, 1.0f);
        sRect.SetPosSize(0, 0xbf, 80, 27);
        pcTextMesh->SetTexRect(0, 0, &sRect, 256.0f, 256.0f);
    }

    m_cFighters.SetText("FighterList");
    m_cFighters.SetNotify(this);
    m_cFighters.SetGfxEngine(g_pDx7Api);
    m_cFighters.SetBorder(1, 1, &SGfxColor(0, 0, 0xff));
    m_cFighters.SetPadding(2, 2);
    m_cFighters.SetBackColor(SFullColor(10, 10, 10, 0));
    m_cFighters.ShowHeader(false);
    SGfxTableCol* psCol = m_cFighters.AddColumn(CStr("Fighter"), m_cFighters.m_rcClient.right - m_cFighters.m_rcClient.left + 1);
    int iSize = (int)(m_fScale * 12.0f);
    if (iSize < 9)
        iSize = 9;
    psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
    psCol->m_cFont.SetColor(SFullColor(0x87, 0x99, 0x72, 0));
    psCol->m_bHover = true;

    CVarArray<CStr> cNames;
    g_cResMgr.GetNames(&cNames, "AoAObjects.odb");
    SortNames(cNames);
    for (unsigned int i = 0; i < cNames.GetCount(); i++)
        m_cFighters.AddRow(0, cNames[i], 0);

    SRect sPart;
    sPart.SetPosSize(0xa8, 2, 10, 10);
    m_cBlock.SetTex(m_iTrack, &sPart, 256, 256);
    m_cBlock.SetFrameTex(m_iThumb, &sPart, &sPart, &sPart, &sPart, 256, 256);
    m_cSlider.SetPage(m_iPage);
    m_cSlider.SetRange(0, cNames.GetCount());
    m_cSlider.SetPos(0);
    m_cSlider.SetThumbMargins(2, 2, 2, 2);
    m_cSlider.SetMinThumb(10);
    m_cSlider.SetCanHover(true);

    m_cConfigs.SetText("ConfigList");
    m_cConfigs.SetNotify(this);
    m_cConfigs.SetGfxEngine(g_pDx7Api);
    m_cConfigs.SetBorder(1, 1, &SGfxColor(0xff, 0xff, 0));
    m_cConfigs.SetPadding(0, 0);
    m_cConfigs.SetBackColor(SFullColor(10, 12, 17, 0));
    m_cConfigs.ShowHeader(true);
    psCol = m_cConfigs.AddColumn(CStr("Available Configurations"), m_cConfigs.m_rcClient.right - m_cConfigs.m_rcClient.left + 1);
    iSize = (int)(m_fScale * 12.0f);
    if (iSize < 9)
        iSize = 9;
    psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
    psCol->m_cFont.SetColor(SFullColor(0x87, 0x99, 0x72, 0));
    psCol->m_cHeaderFont.SetColor(SGfxColor(0x9b, 0x9b, 0xe1));
    psCol->m_bHover = true;

    // the button
    CFighterItem* pcItem = m_cItems.AddNode()->GetItem();
    pcItem->CreateWin(CFighterItem::ceKindButton, FIGHTERTAG_BUTTON | FIGHTERBTN_SELECT, this);
    pcItem->m_pcWin->Show(true);
    {
        SRect sRect;
        sRect.SetPosSize(m_cFighters.m_rcWin.left - (int)(m_fScale * -22.0f), m_cFighters.m_rcWin.bottom - (int)(m_fScale * -2.0f),
            (int)(m_fScale * 88.0f), (int)(m_fScale * 36.0f));
        pcItem->m_uTextureID = m_uTextureID;
        pcItem->m_cMesh.Setup(true, true, false, 1);
        pcItem->m_cMesh.Enable(true);
        pcItem->m_cMesh.SetColor(0, 4, 0xffffffff);
        pcItem->m_pcWin->SetRect(&sRect);
        sRect.SetPosSize(0x64, 0xce, 88, 36);
        pcItem->m_cMesh.SetTexRect(0, 0, &sRect, 256.0f, 256.0f);
        pcItem->m_cMesh.m_bUseTextures = false;
    }

    CDxTextMgr* pcText = g_pDx7Api->m_pTextMgr;
    m_iTextLayer = 1;
    m_cTexts.SetSize(FIGHTERTEXT_COUNT);
    m_cTexts[FIGHTERTEXT_NAME] = pcText->CreateText("Fighter", 4, 0, 0xa0);
    m_cTexts[FIGHTERTEXT_TITLE] = pcText->CreateText("Translation", 5, 0, 0x80);
    m_cTexts[FIGHTERTEXT_MODEL] = pcText->CreateText("M-9999", 5, 0, 0);
    m_cTexts[FIGHTERTEXT_TYPE] = pcText->CreateText("Fighter Type", 5, 0, 0x80);
    m_cTexts[FIGHTERTEXT_MAKER] = pcText->CreateText("Place of Construction", 5, 0, 0xd0);
    m_cTexts[FIGHTERTEXT_CONFIG] = pcText->CreateText("Configuration", 5, 0, 0x100);
    m_cTexts[FIGHTERTEXT_NATION] = pcText->CreateText("Nation", 5, 0, 0xc0);
    m_cTexts[FIGHTERTEXT_TAGNATION] = pcText->CreateText("Nation:", 6, 0, 0);
    m_cTexts[FIGHTERTEXT_TAGMAKER] = pcText->CreateText("Place of Construction:", 6, 0, 0);
    m_cTexts[FIGHTERTEXT_TAGCONFIG] = pcText->CreateText("Configuration:", 6, 0, 0);
}

// FUNCTION: 0x467df0 ?OnSelect@CFighterSelectWin@@UAEXKHK@Z
void CFighterSelectWin::OnSelect(unsigned long dwTag, int iRow, unsigned long dwData)
{
    CDxTextMgr* pcTextMgr = g_pDx7Api->m_pTextMgr;
    if (m_cFighters.GetTag() == dwTag)
    {
        SGfxTableCell* psCell = m_cFighters.GetCell(0, iRow);
        g_cLog.Printf("Table item selected (%s)", psCell->m_cText.Str());
        SelectFighter(psCell->m_cText.Str(), 0);
    }
    if (m_cConfigs.GetTag() == dwTag)
    {
        SGfxTableCell* psCell = m_cConfigs.GetCellAt(0, iRow);
        m_dwConfig = psCell->m_dwData;
        if (m_dwConfig != -1)
            pcTextMgr->SetText(m_cTexts[FIGHTERTEXT_CONFIG], psCell->m_cText.Str());
    }
}

// FUNCTION: 0x467f00 ?OnMouse@CFighterSelectWin@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CFighterSelectWin::OnMouse(CGameWndMgr* pcMouse)
{
    if (!m_bVisible)
        return NULL;
    m_cConfigs.Unknown6(pcMouse);
    m_cFighters.Unknown6(pcMouse);
    return CGfxWin::OnMouse(pcMouse);
}

// FUNCTION: 0x467f50 ?Update@CFighterSelectWin@@QAEXPAK@Z
void CFighterSelectWin::Update(DWORD* pdwNow)
{
    if (!m_bVisible)
        return;
    if (m_iPage != m_cFighters.m_iRowsInView)
    {
        m_iPage = m_cFighters.m_iRowsInView;
        m_cSlider.SetPage(m_iPage);
    }
    CDxTextMgr* pcText = g_pDx7Api->m_pTextMgr;
    pcText->SetLayer(m_iTextLayer);
    if (m_cTexts.GetCount())
    {
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NAME], NULL, 0xffffa23e, 0x15, (POINT*)&m_sNamePos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TITLE], NULL, 0xffaca493, 0x10, (POINT*)&m_sTitlePos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MODEL], NULL, 0xffaca493, 0x10, (POINT*)&m_sModelPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TYPE], NULL, 0xffaca493, 0x10, (POINT*)&m_sTypePos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGNATION], NULL, 0xff879972, 0x10, (POINT*)&m_sTagNationPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NATION], NULL, 0xffaca493, 0x10, (POINT*)&m_sNationPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_CONFIG], NULL, 0xfff58500, 0x10, (POINT*)&m_sConfigPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGMAKER], NULL, 0xff879972, 0x10, (POINT*)&m_sTagMakerPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGCONFIG], NULL, 0xff879972, 0x10, (POINT*)&m_sTagConfigPos, false, 0);
        pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MAKER], NULL, 0xffaca493, 0x10, (POINT*)&m_sMakerPos, false, 0);
    }
    m_cFrontFrame.Update(*pdwNow);
    m_cBackFrame.Update(*pdwNow);
    m_cEdgeView.Update(*pdwNow);
    m_cMeshes[0].SetFacingEdges(*(CVector*)m_cEdgeView.m_pvDir);
}

// FUNCTION: 0x4681b0 ?Draw@CFighterSelectWin@@QAEXPAUIDirect3DDevice7@@_N@Z
// Near miss: the original calls CVector::Set for the light's place and one more Dot; we expand
// them.
void CFighterSelectWin::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_bVisible)
        return;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    g_pDx7Api->GetImageMgr()->Unknown534390();
    pcStages->Set(0, D3DTSS_COLOROP, 3);
    pcStages->Set(0, D3DTSS_COLORARG2, 0);
    pcStages->Set(0, D3DTSS_ALPHAOP, 3);
    pcStages->Set(0, D3DTSS_ALPHAARG2, 0);
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
    g_pDx7Api->m_c3DSurface.SetProjection(1.5707963705f, 10.0f, 2000.0f, false);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cView.GetView());
    if (bScene)
        piDevice->BeginScene();
    pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    g_pDx7Api->GetImageMgr()->SetTexture(m_uTextureID, 0, 0);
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

    if (m_pcDxObj)
    {
        bool bSpots = ((CGfxList*)m_pcDxObj->m_cMeshes[0])->m_uVertexUVCount > 1;
        if (bSpots)
        {
            CVector vEye(m_cView.m_vPos.x, m_cView.m_vPos.y, m_cView.m_vPos.z);
            vEye -= *(CVector*)&m_cFrontFrame.m_vPos;
            m_cFrontFrame.TransformBack(&vEye);
            CVector vDir = *(CVector*)m_cView.m_pvDir;
            m_cFrontFrame.TransformBack(&vDir);
            float fDist = vEye.GetLength();
            vDir *= 512.0f;
            vDir -= vEye;
            NormalizeBy(vDir);
            vEye = -vDir * fDist;
            for (int i = 0; i < (int)m_pcDxObj->m_cMeshes.GetCount(); i++)
                m_pcDxObj->m_cMeshes[i]->ProjectTexture(1, vEye, vDir, (CVector*)m_cView.m_pvRight);
        }
        float fScale = 165.0f / m_pcShowGfxObj->m_fRadius;
        D3DMATRIX sMatrix;
        CDxMesh::ToD3DMatrix(&sMatrix, &m_cFrontFrame);
        sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(fScale * 1.2f));
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
        m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0);
        if (bSpots)
        {
            CVector vEye(m_cView.m_vPos.x, m_cView.m_vPos.y, m_cView.m_vPos.z);
            vEye -= *(CVector*)&m_cBackFrame.m_vPos;
            m_cBackFrame.TransformBack(&vEye);
            CVector vDir = *(CVector*)m_cView.m_pvDir;
            m_cBackFrame.TransformBack(&vDir);
            float fDist = vEye.GetLength();
            vDir *= 512.0f;
            vDir -= vEye;
            NormalizeBy(vDir);
            vEye = -vDir * fDist;
            for (int i = 0; i < (int)m_pcDxObj->m_cMeshes.GetCount(); i++)
                m_pcDxObj->m_cMeshes[i]->ProjectTexture(1, vEye, vDir, (CVector*)m_cView.m_pvRight);
        }
        CDxMesh::ToD3DMatrix(&sMatrix, &m_cBackFrame);
        sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(0.75f));
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
        m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0);
    }

    // the outlines, in a small view of their own below the texts
    D3DVIEWPORT7 sOldView;
    piDevice->GetViewport(&sOldView);
    D3DVIEWPORT7 sView = sOldView;
    sView.dwX = m_sNamePos.x - (int)(m_fScale * -50.0f);
    sView.dwY = m_sTagMakerPos.y + 25;
    sView.dwWidth = sView.dwHeight = (int)(m_fScale * 180.0f);
    sView.dvMinZ = 0;
    sView.dvMaxZ = 1.0f;
    piDevice->SetViewport(&sView);
    m_pc3D->SetSize(sView.dwWidth, sView.dwHeight, false);
    m_pc3D->SetFov(0.52359879f);
    g_pDx7Api->GetImageMgr()->Unknown534390();
    pcStages->Set(0, D3DTSS_COLOROP, 3);
    pcStages->Set(0, D3DTSS_ALPHAOP, 3);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cEdgeView.GetView());
    m_cMeshes[0].DrawPrimitive(NULL, piDevice, 0);
    piDevice->SetViewport(&sOldView);
    m_pc3D->SetSize(m_pc3D->m_pTarget->m_dwSurfWidth, m_pc3D->m_pTarget->m_dwSurfHeight, false);
    g_pDx7Api->m_c3DSurface.SetFov(1.5707963705f);
    if (bScene)
        piDevice->EndScene();
    m_cFighters.Draw((DWORD)m_pc3D->m_pTarget);
    m_cConfigs.Draw((DWORD)m_pc3D->m_pTarget);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: 0x468c50 ?SelectFighter@CFighterSelectWin@@QAEXPBDH@Z
// Near miss: with PutPos as a member of CMatrix only 110 bytes differ (loads in
// another order), but then the store page's functions no longer match.
void CFighterSelectWin::SelectFighter(const char* pcName, int iArg)
{
    if (!g_pDx7Api || !g_pDx7Api->IsActive())
        return;
    CDxObjMgr* pcObjMgr = g_pDx7Api->m_pcObjMgr;
    SObjTypeRec* psType = g_cResMgr.FindObjType(pcName);
    if (!psType)
        return;

    m_cConfigs.RemoveRows();
    if (g_pGame->m_acSelf[0].IsChatEnabled())
    {
        if (g_pGame->m_bAllArenas)
        {
            m_dwConfig = 0;
            m_cConfigs.AddRow(0, "default", 0);
        }
        else
        {
            CVarArray<SArenaListEntry>* pcList = g_pGame->FindArenas(CStr(pcName));
            if (pcList)
            {
                for (int i = 0; i < pcList->GetCount(); i++)
                    m_cConfigs.AddRow(0, (*pcList)[i].m_szName, (*pcList)[i].m_dwId);
                m_dwConfig = 0;
            }
            else
            {
                m_cConfigs.AddRow(0, "Ship Not Available", 0xffffffff);
                m_dwConfig = 0xffffffff;
            }
        }
    }
    else
        m_cConfigs.AddRow(0, "Custom Configs Not Available Offline", 0);

    if (m_cName == psType->m_cName)
        return;
    m_cName = psType->m_cName;
    if (m_pcDxObj)
        pcObjMgr->Remove(m_pcDxObj);
    m_pcShowGfxObj = (CGfxObj*)g_cResMgr.Load(psType->m_cModel.Str());
#line 962
    AOA_ASSERT(m_pcShowGfxObj);
    m_pcDxObj = pcObjMgr->AddRef(m_pcShowGfxObj, true);
    m_pcDxObj->m_bUseMatrix = false;
    m_pcDxObj->Show(false);
    m_pcDxObj->m_bCheckDrawn = false;
    m_pcDxObj->m_bHideBoxes = true;

    m_cFrontFrame.SetIdentity();
    float fFrontLift = m_pcShowGfxObj->m_cBox.m_vMin.y * -0.166667f;
    PutPos(m_cFrontFrame, m_vFrontPos.x, fFrontLift + m_vFrontPos.y, m_vFrontPos.z);
    m_cFrontFrame.m_vSpeed.y = -0.62831855f;
    m_cBackFrame.SetIdentity();
    float fBackLift = m_pcShowGfxObj->m_cBox.m_vMin.y * -0.333333f;
    PutPos(m_cBackFrame, m_vBackPos.x, fBackLift + m_vBackPos.y, m_vBackPos.z);
    m_cBackFrame.RotateUp(3.1415927f);
    m_cBackFrame.Update(0);
    m_cBackFrame.m_vSpeed.y = -0.62831855f;

    CDxMesh* pcEdges = &m_cMeshes[0];
    pcEdges->Clear();
    pcEdges->Setup(false, true, false, 1);
    pcEdges->BuildEdges(m_pcShowGfxObj->m_cMeshes.m_pcFirstNode->m_pcItem, false);
    pcEdges->SetAllColors(SGfxColor(0x87, 0x99, 0x72));
    pcEdges->m_bUseMatrix = false;
    pcEdges->m_bUseTextures = false;
    for (int i = 0; i < pcEdges->GetVertexCount(); i++)
        pcEdges->SetVertexUV(i, 0, 0.72265625f, 0.078125f);
    pcEdges = &m_cMeshes[1];
    pcEdges->Clear();
    pcEdges->Setup(false, true, false, 0);
    pcEdges->BuildEdges(m_pcShowGfxObj->m_cMeshes.m_pcFirstNode->m_pcItem, false);
    pcEdges->SetAllColors(SGfxColor(0, 0x80, 0x80));
    pcEdges->m_bUseMatrix = false;

    m_cEdgeView.Reset();
    m_cEdgeView.RotateUp(3.1415927f);
    m_cEdgeView.SetDist(m_pcShowGfxObj->m_fRadius * 3.7327363f, true);
    m_cEdgeView.AddMove(0, -0.78539819f, 4.712389f, 2000);
    m_cEdgeView.AddMove(1, -0.78539819f, 4.712389f, 2000);
    m_cEdgeView.AddMove(2, 0.78539819f, 4.712389f, 2000);
    m_cEdgeView.AddMove(1, 0.78539819f, 4.712389f, 2000);
    m_cSideView.SetIdentity();
    m_cSideView.RotateUp(1.5707963705f);
    m_cSideView.SetEye(0, 100.0f, 0);
    m_cSideView.Update(0);

    CDxTextMgr* pcText = g_pDx7Api->m_pTextMgr;
    pcText->SetText(m_cTexts[FIGHTERTEXT_NAME], psType->m_cName.Str());
    CStr cText(0x80u);
    cText.Append('"');
    AppendStr(cText, psType->m_cTitle);
    cText.Append('"');
    pcText->SetText(m_cTexts[FIGHTERTEXT_TITLE], cText);
    pcText->SetText(m_cTexts[FIGHTERTEXT_MODEL], psType->m_cName2.Str());
    if (!psType->m_cName2.IsEmpty())
    {
        switch (psType->m_cName2.Str()[0])
        {
        case 'A':
            pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], "Attack Fighter");
            break;
        case 'M':
            pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], "Multi-Role Fighter");
            break;
        case 'S':
            pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], "Superiority Fighter");
            break;
        default:
            pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], "Unknown");
            break;
        }
    }
    else
        pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], " ");
    pcText->SetText(m_cTexts[FIGHTERTEXT_NATION], psType->m_cNation.Str());
    switch (psType->m_iMaker)
    {
    case 1:
        cText = "Nsatye Shipping Yards";
        break;
    case 2:
        cText = "Tehrkn Industries";
        break;
    case 3:
        cText = "Chr'sk Group";
        break;
    case 4:
        cText = "Ilya-Kaute Consortium";
        break;
    case 5:
        cText = "Lasadi Shipyards";
        break;
    case 6:
        cText = "Imperium Royal Engineers";
        break;
    case 7:
        cText = "Iliat Shipyards";
        break;
    case 8:
        cText = "Sulamsatt Industries";
        break;
    case 9:
        cText = "Kalome Corp.";
        break;
    case 10:
        cText = "Ilya-Kaute and Kalomue Corp.";
        break;
    case 11:
        cText = "Tch'gral Group";
        break;
    case 12:
        cText = "Byatt Shipyards";
        break;
    case 13:
        cText = "Kumyat Shipyards";
        break;
    case 14:
        cText = "American Aerospace";
        break;
    case 15:
        cText = "Tau One Industries";
        break;
    case 16:
        cText = "Mynx Corporation";
        break;
    case 17:
        cText = "Quinlynn Zerefutomm";
        break;
    case 18:
        cText = "Katoka-Chyl Xmat";
        break;
    case 19:
        cText = "Renaldi Industries";
        break;
    case 20:
        cText = "Solma Corporation";
        break;
    default:
        cText = "Unknown Place of Construction";
        break;
    }
    pcText->SetText(m_cTexts[FIGHTERTEXT_MAKER], cText);
    pcText->SetText(m_cTexts[FIGHTERTEXT_CONFIG], "");

    // the values stand in a column right of the widest tag
    int* pcNameSize = (int*)pcText->GetInfo(m_cTexts[FIGHTERTEXT_NAME]);
#line 1081
    AOA_ASSERT(pcNameSize);
    int* pcTagNationSize = (int*)pcText->GetInfo(m_cTexts[FIGHTERTEXT_TAGNATION]);
    AOA_ASSERT(pcTagNationSize);
    int* pcTagPOCSize = (int*)pcText->GetInfo(m_cTexts[FIGHTERTEXT_TAGMAKER]);
    AOA_ASSERT(pcTagPOCSize);
    int* pcTagConfigSize = (int*)pcText->GetInfo(m_cTexts[FIGHTERTEXT_TAGCONFIG]);
    AOA_ASSERT(pcTagConfigSize);
    int iX = pcNameSize[0];
    if (iX < pcTagNationSize[0])
        iX = pcTagNationSize[0];
    if (iX < pcTagPOCSize[0])
        iX = pcTagPOCSize[0];
    if (iX < pcTagConfigSize[0])
        iX = pcTagConfigSize[0];
    int iY = m_sNamePos.y + 25;
    iX = m_sNamePos.x + iX + 10;
    m_sTitlePos.Set(m_sNamePos.x, iY);
    iY += 35;
    m_sTagNationPos.Set(m_sNamePos.x, iY);
    iY += 25;
    m_sTagMakerPos.Set(m_sNamePos.x, iY);
    iY += 25;
    m_sTagConfigPos.Set(m_sNamePos.x, iY);
    m_sNationPos.Set(m_sNamePos.x + pcTagNationSize[0] + 10, m_sTagNationPos.y);
    m_sMakerPos.Set(iX, m_sTagMakerPos.y);
    m_sConfigPos.Set(m_sNamePos.x + pcTagConfigSize[0] + 10, m_sTagConfigPos.y);
    m_sModelPos.Set(iX, m_sNamePos.y + 5);
    m_sTypePos.Set(iX, m_sTitlePos.y);
}

// FUNCTION: 0x469760 ?OnWinSized@CFighterSelectWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CFighterSelectWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON)
    {
        CFighterItemNode* pcNode = m_cItems.m_pcFirstNode;
        while (pcNode)
        {
            if (pcNode->m_pcItem->m_dwTag == pcRef->m_dwTag)
            {
                pcNode->m_pcItem->m_cMesh.SetPosition(0, psScreen, 0, 1.0f);
                break;
            }
            pcNode = pcNode->m_pcNext;
        }
    }
    else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: 0x4697f0 ?OnWinScreenMoved@CFighterSelectWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CFighterSelectWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON)
    {
        CFighterItemNode* pcNode = m_cItems.m_pcFirstNode;
        while (pcNode)
        {
            if (pcNode->m_pcItem->m_dwTag == pcRef->m_dwTag)
            {
                pcNode->m_pcItem->m_cMesh.SetPosition(0, psScreen, 0, 1.0f);
                break;
            }
            pcNode = pcNode->m_pcNext;
        }
    }
    else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: 0x469880 ?OnWinHover@CFighterSelectWin@@UAEXPAUSWinRef@@_N@Z
void CFighterSelectWin::OnWinHover(SWinRef* pcRef, bool bOn)
{
    if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON)
    {
        CFighterItem* pcItem = FindItem(pcRef->m_dwTag);
        if (pcItem)
        {
            if (bOn)
            {
                pcItem->m_cMesh.SetAllColors(SGfxColor(0xf5, 0x85, 0));
                pcItem->m_bHover = true;
            }
            else
            {
                pcItem->m_cMesh.SetAllColors(SGfxColor(0xff, 0xff, 0xff));
                pcItem->m_bHover = false;
            }
        }
    }
    else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
        m_cBlock.SetColor(m_iThumb, bOn ? 0xff8395c6 : 0xff1d1e1f);
}

// FUNCTION: 0x469970 ?OnPress@CFighterSelectWin@@UAEXPAVCWinBtn@@_N1@Z
void CFighterSelectWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if (bDown)
        return;
    DWORD dwTag = pcBtn->GetTag();
    COptionsDisplay* pcOD = (COptionsDisplay*)m_pcParent;
#line 1225 "D:\\dv\\aoa\\src\\AoAClientCode\\FighterSelectWin.cpp"
    AOA_ASSERT(pcOD);
    switch (dwTag & 0xff)
    {
    case FIGHTERBTN_CLOSE:
        pcOD->Show(false);
        break;
    case FIGHTERBTN_SELECT:
        if (g_pGame->m_acSelf[0].IsChatEnabled())
        {
            if (m_dwConfig == -1)
                pcOD->ShowMessage("Fighter Not Available");
            else
            {
                g_pClientComm->SendRequestCustomConfig(0, m_dwConfig, m_cName);
                pcOD->ShowMessage("Requesting fighter...");
            }
        }
        else
        {
            g_pGame->ChangeObjectVessel((CGameObj*)&g_pGame->m_acSelf[0], m_cName, "AoAObjects.odb");
            pcOD->ShowMessage("Fighter changed");
        }
        break;
    }
}

// FUNCTION: 0x469a60 ?OnSlide@CFighterSelectWin@@UAEXHHPAUSRect@@@Z
void CFighterSelectWin::OnSlide(int iId, int iPos, SRect* psThumb)
{
    int iWidth = (int)(m_fScale * 5.0f);
    SWinPoint sWidth;
    sWidth.x = iWidth;
    sWidth.y = iWidth;
    m_cBlock.SetFrame(m_iThumb, psThumb, &sWidth);
    m_cFighters.ScrollToRow(iPos);
}

// FUNCTION: 0x469db0 ?Update@CFighterView@@UAEXK@Z
void CFighterView::Update(DWORD dwNow)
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

// FUNCTION: 0x466090 ??1CFighterItem@@QAE@XZ
// FUNCTION: 0x469ae0 ?AddNode@?$CLinkIDList@VCFighterItem@@I@@QAEPAV?$CLinkIDNode@VCFighterItem@@I@@XZ
// FUNCTION: 0x469c80 ??_G?$CLinkIDNode@VCFighterItem@@I@@UAEPAXI@Z
// FUNCTION: 0x469e50 ??0?$CLinkIDNode@VCFighterItem@@I@@QAE@PAV?$CLinkIDList@VCFighterItem@@I@@@Z
// FUNCTION: 0x46a090 ?Add@?$CVarArray@VCDxMesh@@@@QAEIIPBVCDxMesh@@@Z
// FUNCTION: 0x46a270 ??_ECDxMesh@@UAEPAXI@Z
// FUNCTION: 0x466570 ??_GCFighterSelectWin@@UAEPAXI@Z
