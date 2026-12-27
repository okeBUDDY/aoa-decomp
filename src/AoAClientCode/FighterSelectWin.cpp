// AoAClientCode\FighterSelectWin.cpp: the window that shows the fighters and
// their configurations and changes the player's.
#include "FighterSelectWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#pragma hdrstop
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAScene.h"
#include "ClientComm.h"
#include "Dx3DSurface.hpp"
#include "Dx7Api.hpp"
#include "DxSurface.hpp"
#include "GameWndMgr.hpp"
#include "OptionsDisplay.hpp"
#include "Point.hpp"
#include "ResMgr.hpp"
#line 50 "D:\\dv\\aoa\\src\\AoAClientCode\\FighterSelectWin.cpp"

extern CResMgr g_cResMgr;  // 0x5E4200

D3DMATRIX IdentityMatrix();           // 0x518260
D3DMATRIX ScaleMatrix(float fScale);  // 0x518640
D3DMATRIX MultiplyMatrix(const D3DMATRIX& rsA,
                         const D3DMATRIX& rsB);  // 0x5186B0

// These are here since functions elsewhere depend on how many
// declarations the headers have.
struct SFullColor : public SGfxColor {
  SFullColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) {
    Set(ucRed, ucGreen, ucBlue, ucAlpha);
  }
};

inline unsigned int GetWidth(CDx7Api* pcApi) { return pcApi->m_uWidth; }
inline unsigned int GetHeight(CDx7Api* pcApi) { return pcApi->m_uHeight; }

// makes the vector one long
inline void NormalizeBy(CVector& rvVec) { rvVec.NormalizeLen(); }

// adds a string's text, as CStr::Append does, but by the string's own length
inline void AppendStr(CStr& rcTo, const CStr& rcStr) {
  unsigned int uLen = rcStr.m_uLength;
  if (rcTo.m_uAlloc - rcTo.m_uLength > uLen) {
    strcpy(rcTo.m_pcStr + rcTo.m_uLength, rcStr.Str());
    rcTo.UpdateLength();
  } else {
    const char* pcOld = rcTo.Str();
    rcTo.Format("%s%s", pcOld, rcStr.Str());
  }
}

// sorts names, not minding the case
// the colours of the window
#define FIGHTERCOLOR_NAME 0xFFFFA23E
#define FIGHTERCOLOR_TEXT 0xFFACA493
#define FIGHTERCOLOR_LABEL 0xFF879972
#define FIGHTERCOLOR_CONFIG 0xFFF58500
#define FIGHTERCOLOR_THUMB 0xFF1D1E1F
#define FIGHTERCOLOR_THUMB_HOVER 0xFF8395C6

// Angles in radians
#define HALF_TURN 3.1415927f
#define THREE_QUARTERS 4.712389f  // of a turn
#define EIGHTH_TURN 0.78539819f
#define TENTH_TURN 0.62831855f
#define TEX_SIZE 256        // odtextur.tga
#define GRID_LINE_POINTS 9  // of the floor; the last two are not shown
#define GRID_BRIGHTEST 120
#define EDGE_WAIT_TIME 2000  // ms between the turns
#define FRONT_SHIP_SIZE \
  165.0f  // the radius that the ship in front is shown with
#define FRONT_SHIP_SCALE 1.2f
#define BACK_SHIP_SCALE 0.75f
#define SPOT_DIST \
  512.0f  // ahead of the eye, where the spots on the ship are thrown at
#define SHIPVIEW_NEAREST 10.0f
#define SHIPVIEW_FARTHEST 2000.0f
#define EDGE_VIEW_FOV 0.52359879f  // 30 degrees
#define EDGE_VIEW_DIST 3.7327363f  // times the ship's radius

// FUNCTION: AOA_2_8_0 0x465F70
// ?SortNames@@YAXAAV?$CVarArray@VCStr@@@@@Z
void SortNames(CVarArray<CStr>& rcNames) {
  for (int i = 1; i < (int)rcNames.GetCount(); i++) {
    for (int j = i - 1; j >= 0; j--)
      if (stricmp(rcNames[i].Str(), rcNames[j].Str()) >= 0) break;
    j++;
    if (j != i - 1) {
      CStr cTemp(rcNames[j]);
      rcNames[j] = rcNames[i];
      rcNames[i] = cTemp;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x466090
// ??1CFighterItem@@QAE@XZ
CFighterItem::~CFighterItem() { DeleteWin(); }

// FUNCTION: AOA_2_8_0 0x466110
// ?CreateWin@CFighterItem@@QAEXHKPAVCFighterSelectWin@@@Z
void CFighterItem::CreateWin(int iKind, DWORD dwTag,
                             CFighterSelectWin* pcParent) {
  DeleteWin();
  m_iKind = iKind;
  switch (iKind) {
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
  if (m_pcWin) {
    m_pcWin->SetTag(dwTag);
    m_dwTag = dwTag;
    pcParent->AddChild(m_pcWin, false);
    m_pcWin->Attach(pcParent);
    m_pcWin->SetCanHover(true);
    m_pcWin->Show(true);
  }
}

// FUNCTION: AOA_2_8_0 0x466280
// ??0CFighterSelectWin@@QAE@XZ
CFighterSelectWin::CFighterSelectWin()
    : CGfxWin(NULL), m_cTexts(true), m_cBlock(0) {
  SetName("OptionsWin_FighterSelect");
  m_pc3D = NULL;
  m_dwUnk120 = 0;
  m_uTextureID = 0;
  m_pcShowGfxObj = NULL;
  m_pcDxObj = NULL;
  m_iTextLayer = 1;
  m_fScale = 1.0f;
  m_cMeshes.SetSize(2);
  m_cHitTest.m_bFirstOnly = true;
  m_iPage = 1;
  m_cHitTest.SetMeshes(true);
  m_cBlock.Setup(1, 1, 0, 1);
  m_iTrack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iTrack, 0xFF000000);
  m_iThumb = m_cBlock.AddFrame(4, 0);
  m_cBlock.SetColor(m_iThumb, FIGHTERCOLOR_THUMB);
  SetCanHover(false);
  SetDrag(false, false);
  SetSizable(false, false);
  Show(false);
  Attach(this);
  AddChild(&m_cSlider, false);
  m_cSlider.AddListener(this, this);
  m_dwConfig = 0;
}

// FUNCTION: AOA_2_8_0 0x466630
// ??1CFighterSelectWin@@UAE@XZ
CFighterSelectWin::~CFighterSelectWin() {}

// FUNCTION: AOA_2_8_0 0x4668C0
// ?Project@CFighterSelectWin@@QAEXPAUSRect@@PAVCGfxItemBase@@PBU_D3DVECTOR@@M@Z
void CFighterSelectWin::Project(SRect* psRect, CGfxItemBase* pcItem,
                                const D3DVECTOR* pvEye, float fScale) {
  CVector vMin = pcItem->m_cBox.m_vMin - *(CVector*)pvEye;
  CVector vMax = pcItem->m_cBox.m_vMax - *(CVector*)pvEye;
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
  float fMiddleX = (float)(int)(::GetWidth(g_pcGfx) >> 1);
  float fMiddleY = (float)(int)(::GetHeight(g_pcGfx) >> 1);
  vMax.x = fMiddleX + vMax.x;
  vMin.x = fMiddleX + vMin.x;
  vMax.y = fMiddleY - vMax.y;
  vMin.y = fMiddleY - vMin.y;
  if (vMax.x < vMin.x) {
    psRect->left = (int)vMax.x;
    psRect->right = (int)vMin.x - 1;
  } else {
    psRect->left = (int)vMin.x;
    psRect->right = (int)vMax.x - 1;
  }
  if (vMax.y < vMin.y) {
    psRect->top = (int)vMax.y;
    psRect->bottom = (int)vMin.y;
  } else {
    psRect->top = (int)vMin.y;
    psRect->bottom = (int)vMax.y;
  }
}

inline DWORD MakeColor(int iAlpha, int iRed, int iGreen, int iBlue) {
  return (((((iAlpha << 8) | iRed) << 8) | iGreen) << 8) | iBlue;
}

// FUNCTION: AOA_2_8_0 0x466B50
// ?Setup@CFighterSelectWin@@QAEXPAVCDx3DSurface@@@Z
void CFighterSelectWin::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load("fighterselect");
  AOA_ASSERT(pcGfxObj);
  m_uTextureID = g_pcGfx->GetImageMgr()->Load("odtextur.tga", 0, 0, 0);
#line 248
  AOA_ASSERT(m_uTextureID);

  // the camera that the 3D object was made for
  CGfxBoxItem cCamera;
  cCamera.SetPos(0, 0, 512.0f);
  cCamera.m_sData.m_vTarget = CVector(0, 0, 0);
  CGfxBoxItem* pcCamera = &cCamera;
#line 258
  AOA_ASSERT(pcCamera);
  float fDist = ((int)m_pc3D->m_pTarget->GetSurfWidth() >> 1) /
                (float)tan(RIGHT_ANGLE / 2);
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
  m_cView.SetEye(pcCamera->GetPos().x, pcCamera->GetPos().y,
                 pcCamera->GetPos().z);
  m_cView.SetTarget(pcCamera->m_sData.m_vTarget);
  m_cView.Update(100);
  m_fScale = fDist / pcCamera->GetPos().z;

  CDxMesh* pcTextMesh = NULL;
  int iItem = 0;
  for (CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxMesh* pcMesh = pcNode->GetItem();
    CFighterItem* pcItem = AddItem();
    CDxMesh* pcDxMesh = &pcItem->m_cMesh;
    pcDxMesh->m_bUseMatrix = true;
    pcMesh->m_bVisible = true;
    if (pcMesh->m_cName.Compare("grid", false)) {
      // the lines of the floor, from black in front to grey and back
      pcItem->m_iKind = CFighterItem::ceKindLines;
      pcDxMesh->Setup(false, true, false, 1);
      pcDxMesh->BuildEdges(pcMesh, false);
      int iVertex = 0;
      int iLines = pcDxMesh->GetVertexCount() / GRID_LINE_POINTS / 2;
      for (int i = 0; i < iLines; i++) {
        int iColor = i * (GRID_BRIGHTEST / iLines);
        DWORD dwColor = MakeColor(0xFF, iColor, iColor, iColor);
        pcDxMesh->SetColor(iVertex, 7, dwColor);
        pcDxMesh->SetColor(iVertex + 7, 2, 0);
        iVertex += GRID_LINE_POINTS;
      }
      for (i = 0; i < iLines; i++) {
        int iColor = i * (GRID_BRIGHTEST / iLines);
        DWORD dwColor = GRID_BRIGHTEST - iColor;
        dwColor = MakeColor(0xFF, dwColor, dwColor, dwColor);
        pcDxMesh->SetColor(iVertex, 7, dwColor);
        pcDxMesh->SetColor(iVertex + 7, 2, 0);
        iVertex += GRID_LINE_POINTS;
      }
      m_vFrontPos = pcMesh->m_cVertices[41].m_vPos;
      m_vFrontPos += pcMesh->GetWorldPosRef();
      m_vBackPos = pcMesh->m_cVertices[120].m_vPos;
      m_vBackPos += pcMesh->GetWorldPosRef();
      *(CModelFrame*)pcItem = pcMesh->m_cNode.m_cFrame;
      pcItem->m_dwTag = FIGHTERTAG_MESH | iItem;
    } else if (pcMesh->m_cName.Compare("grid2", false)) {
    } else if (pcMesh->m_cName.Compare("Text-Ftrs", false)) {
      pcDxMesh->Setup(true, true, false, 1);
      pcDxMesh->Enable(true);
      pcDxMesh->SetColor(0, 4, 0xFFFFFFFF);
      pcItem->m_uTextureID = m_uTextureID;
      pcItem->m_iKind = CFighterItem::ceKindMesh;
      pcTextMesh = pcDxMesh;
    } else if (pcMesh->m_cName.Compare("ListBox", false)) {
      SRect sRect;
      Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
      m_sListSize.Set(sRect.GetWidth(), sRect.GetHeight());
      m_cFighters.SetRect(&sRect);
      SWinPoint sPos(m_cFighters.m_rcWin.left, m_cFighters.m_rcWin.top);
      sPos.x += m_cFighters.m_rcWin.GetWidth() + 42;
      sPos.y -= 21;
      SetPoint(m_sNamePos, sPos.x, sPos.y);
    } else if (pcMesh->m_cName.Compare("ConfigList", false)) {
      SRect sRect;
      Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
      m_sConfigSize.Set(sRect.GetWidth(), sRect.GetHeight());
      m_cConfigs.SetRect(&sRect);
      pcItem->m_bShown = false;
    } else if (pcMesh->m_cName.Compare("SliderRect", false)) {
      SRect sRect;
      Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
      m_cSlider.SetRect(&sRect);
    } else {
      pcItem->m_iKind = CFighterItem::ceKindMesh;
      pcDxMesh->Setup(false, true, false, 1);
      pcDxMesh->Build(pcMesh, false);
      pcDxMesh->m_bUseTextures = false;
      CGfxList* pcList = pcDxMesh;
      pcList->SetAllColors(SGfxColor(0xFF, 0xFF, 0xFF));
      *(CModelFrame*)pcItem = pcMesh->m_cNode.m_cFrame;
      pcItem->m_dwTag = FIGHTERTAG_MESH | iItem;
      pcItem->m_uTextureID = m_uTextureID;
    }
    if (pcDxMesh->GetVertexCount()) pcDxMesh->SetGfxItem(pcMesh);
    iItem++;
  }

  if (pcTextMesh) {
    // the heading above the fighters
    SRect sRect;
    SWinPoint sPos(m_cFighters.m_rcWin.left, m_cFighters.m_rcWin.top);
    sRect.SetPosSize(sPos.x - (int)(m_fScale * -22.0f),
                     sPos.y - (int)(m_fScale * 30.0f), (int)(m_fScale * 80.0f),
                     (int)(m_fScale * 27.0f));
    pcTextMesh->SetPosition(0, &sRect, 0, 1.0f);
    sRect.SetPosSize(0, 0xBF, 80, 27);
    pcTextMesh->SetTexRect(0, 0, &sRect, TEX_SIZE, TEX_SIZE);
  }

  m_cFighters.SetText("FighterList");
  m_cFighters.SetNotify(this);
  m_cFighters.SetGfxEngine(g_pcGfx);
  m_cFighters.SetBorder(1, 1, &SGfxColor(0, 0, 0xFF));
  m_cFighters.SetPadding(2, 2);
  m_cFighters.SetBackColor(SFullColor(10, 10, 10, 0));
  m_cFighters.ShowHeader(false);
  SGfxTableCol* psCol = m_cFighters.AddColumn(
      CStr("Fighter"),
      m_cFighters.m_rcClient.right - m_cFighters.m_rcClient.left + 1);
  int iSize = (int)(m_fScale * 12.0f);
  if (iSize < 9) iSize = 9;
  psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
  psCol->m_cFont.SetColor(SFullColor(0x87, 0x99, 0x72, 0));
  psCol->m_bHover = true;

  CVarArray<CStr> cNames;
  g_cResMgr.GetNames(&cNames, "AoAObjects.odb");
  SortNames(cNames);
  for (unsigned int i = 0; i < cNames.GetCount(); i++)
    m_cFighters.AddRow(0, cNames[i], 0);

  SRect sPart;
  sPart.SetPosSize(0xA8, 2, 10, 10);
  m_cBlock.SetTex(m_iTrack, &sPart, TEX_SIZE, TEX_SIZE);
  m_cBlock.SetFrameTex(m_iThumb, &sPart, &sPart, &sPart, &sPart, TEX_SIZE,
                       TEX_SIZE);
  m_cSlider.SetPage(m_iPage);
  m_cSlider.SetRange(0, cNames.GetCount());
  m_cSlider.SetPos(0);
  m_cSlider.SetThumbMargins(2, 2, 2, 2);
  m_cSlider.SetMinThumb(10);
  m_cSlider.SetCanHover(true);

  m_cConfigs.SetText("ConfigList");
  m_cConfigs.SetNotify(this);
  m_cConfigs.SetGfxEngine(g_pcGfx);
  m_cConfigs.SetBorder(1, 1, &SGfxColor(0xFF, 0xFF, 0));
  m_cConfigs.SetPadding(0, 0);
  m_cConfigs.SetBackColor(SFullColor(10, 12, 17, 0));
  m_cConfigs.ShowHeader(true);
  psCol = m_cConfigs.AddColumn(
      CStr("Available Configurations"),
      m_cConfigs.m_rcClient.right - m_cConfigs.m_rcClient.left + 1);
  iSize = (int)(m_fScale * 12.0f);
  if (iSize < 9) iSize = 9;
  psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
  psCol->m_cFont.SetColor(SFullColor(0x87, 0x99, 0x72, 0));
  psCol->m_cHeaderFont.SetColor(SGfxColor(0x9B, 0x9B, 0xE1));
  psCol->m_bHover = true;

  // the button
  CFighterItem* pcItem = m_cItems.AddNode()->GetItem();
  pcItem->CreateWin(CFighterItem::ceKindButton,
                    FIGHTERTAG_BUTTON | FIGHTERBTN_SELECT, this);
  pcItem->m_pcWin->Show(true);
  SRect sRect;
  SWinPoint sPos(m_cFighters.m_rcWin.left, m_cFighters.m_rcWin.bottom);
  sRect.SetPosSize(sPos.x - (int)(m_fScale * -22.0f),
                   sPos.y - (int)(m_fScale * -2.0f), (int)(m_fScale * 88.0f),
                   (int)(m_fScale * 36.0f));
  pcItem->m_uTextureID = m_uTextureID;
  pcItem->m_cMesh.Setup(true, true, false, 1);
  pcItem->m_cMesh.Enable(true);
  pcItem->m_cMesh.SetColor(0, 4, 0xFFFFFFFF);
  pcItem->m_pcWin->SetRect(&sRect);
  sRect.SetPosSize(0x64, 0xCE, 88, 36);
  pcItem->m_cMesh.SetTexRect(0, 0, &sRect, TEX_SIZE, TEX_SIZE);
  pcItem->m_cMesh.m_bUseTextures = false;

  CDxTextMgr* pcText = g_pcGfx->m_pTextMgr;
  m_iTextLayer = 1;
  m_cTexts.SetSize(FIGHTERTEXT_COUNT);
  m_cTexts[FIGHTERTEXT_NAME] =
      pcText->CreateText("Fighter", DXFONT_LARGE_SANS, false, 0xA0);
  m_cTexts[FIGHTERTEXT_TITLE] =
      pcText->CreateText("Translation", DXFONT_MEDIUM_SANS, false, 0x80);
  m_cTexts[FIGHTERTEXT_MODEL] =
      pcText->CreateText("M-9999", DXFONT_MEDIUM_SANS, false, 0);
  m_cTexts[FIGHTERTEXT_TYPE] =
      pcText->CreateText("Fighter Type", DXFONT_MEDIUM_SANS, false, 0x80);
  m_cTexts[FIGHTERTEXT_MAKER] = pcText->CreateText(
      "Place of Construction", DXFONT_MEDIUM_SANS, false, 0xD0);
  m_cTexts[FIGHTERTEXT_CONFIG] =
      pcText->CreateText("Configuration", DXFONT_MEDIUM_SANS, false, 0x100);
  m_cTexts[FIGHTERTEXT_NATION] =
      pcText->CreateText("Nation", DXFONT_MEDIUM_SANS, false, 0xC0);
  m_cTexts[FIGHTERTEXT_TAGNATION] =
      pcText->CreateText("Nation:", DXFONT_RUSSELL_SQUARE, false, 0);
  m_cTexts[FIGHTERTEXT_TAGMAKER] = pcText->CreateText(
      "Place of Construction:", DXFONT_RUSSELL_SQUARE, false, 0);
  m_cTexts[FIGHTERTEXT_TAGCONFIG] =
      pcText->CreateText("Configuration:", DXFONT_RUSSELL_SQUARE, false, 0);
}

// FUNCTION: AOA_2_8_0 0x467DF0
// ?OnSelect@CFighterSelectWin@@UAEXKHK@Z
void CFighterSelectWin::OnSelect(unsigned long dwTag, int iRow,
                                 unsigned long dwData) {
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pTextMgr;
  if (m_cFighters.GetTag() == dwTag) {
    SGfxTableCell* psCell = m_cFighters.GetItemCell(0, iRow);
    g_cLog.Printf("Table item selected (%s)", psCell->GetText().Str());
    SelectFighter(psCell->GetText().Str(), 0);
  }
  if (m_cConfigs.GetTag() == dwTag) {
    SGfxTableCell* psCell = m_cConfigs.CellAt(0, iRow);
    m_dwConfig = psCell->GetData();
    if (m_dwConfig != -1)
      pcTextMgr->SetText(m_cTexts[FIGHTERTEXT_CONFIG], psCell->GetText().Str());
  }
}

// FUNCTION: AOA_2_8_0 0x467F00
// ?OnMouse@CFighterSelectWin@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CFighterSelectWin::OnMouse(CGameWndMgr* pcMouse) {
  if (!m_bVisible) return NULL;
  m_cConfigs.MouseHit(pcMouse);
  m_cFighters.MouseHit(pcMouse);
  return CGfxWin::OnMouse(pcMouse);
}

// FUNCTION: AOA_2_8_0 0x467F50
// ?Update@CFighterSelectWin@@QAEXPAUSView@CDx7Api@@@Z
void CFighterSelectWin::Update(CDx7Api::SView* pView) {
  if (!m_bVisible) return;
  if (m_iPage != m_cFighters.m_iRowsInView) {
    m_iPage = m_cFighters.m_iRowsInView;
    m_cSlider.SetPage(m_iPage);
  }
  CDxTextMgr* pcText = g_pcGfx->m_pTextMgr;
  pcText->SetLayer(m_iTextLayer);
  if (m_cTexts.GetCount()) {
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NAME], NULL,
                      FIGHTERCOLOR_NAME, 0x15, &m_sNamePos, false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TITLE], NULL,
                      FIGHTERCOLOR_TEXT, 0x10, &m_sTitlePos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MODEL], NULL,
                      FIGHTERCOLOR_TEXT, 0x10, &m_sModelPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TYPE], NULL,
                      FIGHTERCOLOR_TEXT, 0x10, &m_sTypePos, false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGNATION], NULL,
                      FIGHTERCOLOR_LABEL, 0x10, &m_sTagNationPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NATION], NULL,
                      FIGHTERCOLOR_TEXT, 0x10, &m_sNationPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_CONFIG], NULL,
                      FIGHTERCOLOR_CONFIG, 0x10, &m_sConfigPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGMAKER], NULL,
                      FIGHTERCOLOR_LABEL, 0x10, &m_sTagMakerPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGCONFIG], NULL,
                      FIGHTERCOLOR_LABEL, 0x10, &m_sTagConfigPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MAKER], NULL,
                      FIGHTERCOLOR_TEXT, 0x10, &m_sMakerPos, false,
                      DXTEXT_LEFT);
  }
  m_cFrontFrame.Update(pView->m_dwTime);
  m_cBackFrame.Update(pView->m_dwTime);
  m_cEdgeView.Update(pView->m_dwTime);
  m_cMeshes[0].SetFacingEdges(*(CVector*)m_cEdgeView.m_pvDir);
}

// turns a vector from the world into the frame's own axes
inline void TurnIntoFrame(CModelFrame& rcFrame, CVector* pvVec) {
  pvVec->Set(
      (rcFrame.m_vRight.x * pvVec->x) +
          ((rcFrame.m_vRight.y * pvVec->y) + (rcFrame.m_vRight.z * pvVec->z)),
      ((rcFrame.m_vUp.x * pvVec->x) + rcFrame.m_vUp.z * pvVec->z) +
          (rcFrame.m_vUp.y * pvVec->y),
      rcFrame.m_vDir.y * pvVec->y + (rcFrame.m_vDir.x * pvVec->x) +
          rcFrame.m_vDir.z * pvVec->z);
}

// how far away the eye is
inline float GetEyeDistance(const CVector& rvEye) {
  return sqrtf((float)(rvEye.x * rvEye.x) + rvEye.y * rvEye.y +
               rvEye.z * rvEye.z);
}

// FUNCTION: AOA_2_8_0 0x4681B0
// ?Draw@CFighterSelectWin@@QAEXPAUIDirect3DDevice7@@_N@Z
void CFighterSelectWin::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_bVisible) return;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0, D3DTSS_COLOROP, 3);
  pcStages->Set(0, D3DTSS_COLORARG2, 0);
  pcStages->Set(0, D3DTSS_ALPHAOP, 3);
  pcStages->Set(0, D3DTSS_ALPHAARG2, 0);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
  g_pcGfx->m_c3DSurface.SetProjection(RIGHT_ANGLE, SHIPVIEW_NEAREST,
                                      SHIPVIEW_FARTHEST, false);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cView.GetView());
  if (bScene) piDevice->BeginScene();
  DrawItems(piDevice, pcStates, pcStages);

  if (m_pcDxObj) {
    float fDist;
    int i;
    bool bSpots = ((CGfxList*)m_pcDxObj->m_cMeshes[0])->m_uVertexUVCount > 1;
    if (bSpots) {
      CVector vEye;
      vEye.x = m_cView.m_vPos.x;
      vEye.y = m_cView.m_vPos.y;
      vEye.z = m_cView.m_vPos.z;
      vEye.SetDiff(vEye, (CVector&)m_cFrontFrame.m_vPos);
      CVector vDir = *(CVector*)m_cView.m_pvDir;
      TurnIntoFrame(m_cFrontFrame, &vEye);
      TurnIntoFrame(m_cFrontFrame, &vDir);
      fDist = vEye.GetLenRoot();
      vDir *= SPOT_DIST;
      vDir -= vEye;
      vDir.Normalize();
      vEye = -vDir * fDist;
      for (i = 0; i < (int)m_pcDxObj->m_cMeshes.m_uCount; i++)
        m_pcDxObj->m_cMeshes[i]->ProjectTexture(1, vEye, vDir,
                                                (CVector*)m_cView.m_pvRight);
    }
    float fRadius = m_pcShowGfxObj->m_fRadius;
    float fScale = FRONT_SHIP_SIZE / fRadius;
    D3DMATRIX sMatrix;
    CDxMesh::ToD3DMatrix(&sMatrix, &m_cFrontFrame);
    sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(fScale * FRONT_SHIP_SCALE));
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0);
    if (bSpots) {
      CVector vEye;
      vEye.x = m_cView.m_vPos.x;
      vEye.y = m_cView.m_vPos.y;
      vEye.z = m_cView.m_vPos.z;
      vEye.SetDiff(vEye, (CVector&)m_cBackFrame.m_vPos);
      CVector vDir = *(CVector*)m_cView.m_pvDir;
      TurnIntoFrame(m_cBackFrame, &vEye);
      TurnIntoFrame(m_cBackFrame, &vDir);
      fDist = GetEyeDistance(vEye);
      vDir *= SPOT_DIST;
      vDir -= vEye;
      vDir.Normalize();
      vEye = -vDir * fDist;
      for (i = 0; i < (int)m_pcDxObj->m_cMeshes.GetCount(); i++)
        m_pcDxObj->m_cMeshes.m_pacList[i]->ProjectTexture(
            1, vEye, vDir, (CVector*)m_cView.m_pvRight);
    }
    CDxMesh::ToD3DMatrix(&sMatrix, &m_cBackFrame);
    sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(BACK_SHIP_SCALE));
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0);
  }

  // the outlines, in a small view of their own below the texts
  D3DVIEWPORT7 sOldView;
  piDevice->GetViewport(&sOldView);
  D3DVIEWPORT7 sView = sOldView;
  sView.dwX = m_sNamePos.x - (int)(m_fScale * -50.0f);
  sView.dwY = m_sTagMakerPos.y + 25;
  int iSize = (int)(m_fScale * 180.0f);
  sView.dwWidth = iSize;
  sView.dwHeight = iSize;
  sView.dvMinZ = 0;
  sView.dvMaxZ = 1.0f;
  piDevice->SetViewport(&sView);
  m_pc3D->SetSize(sView.dwWidth, sView.dwHeight, false);
  m_pc3D->SetFov(EDGE_VIEW_FOV);
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0, D3DTSS_COLOROP, 3);
  pcStages->Set(0, D3DTSS_ALPHAOP, 3);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cEdgeView.GetView());
  m_cMeshes[0].DrawPrimitive(NULL, piDevice, 0);
  piDevice->SetViewport(&sOldView);
  m_pc3D->SetSize(m_pc3D->m_pTarget->m_dwSurfWidth,
                  m_pc3D->m_pTarget->m_dwSurfHeight, false);
  g_pcGfx->m_c3DSurface.SetFov(RIGHT_ANGLE);
  if (bScene) piDevice->EndScene();
  m_cFighters.Draw((DWORD)m_pc3D->m_pTarget);
  m_cConfigs.Draw((DWORD)m_pc3D->m_pTarget);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: AOA_2_8_0 0x468C50
// ?SelectFighter@CFighterSelectWin@@QAEXPBDH@Z
void CFighterSelectWin::SelectFighter(const char* pcName, int iArg) {
  if (!g_pcGfx || !g_pcGfx->IsActive()) return;
  CDxObjMgr* pcObjMgr = g_pcGfx->m_pcObjMgr;
  CSceneObj* psType = g_cResMgr.FindObjType(pcName);
  if (!psType) return;

  m_cConfigs.RemoveRows();
  if (g_pcWorld->m_acSelf[0].IsChatEnabled()) {
    if (g_pcWorld->m_bAllArenas) {
      m_dwConfig = 0;
      m_cConfigs.AddRow(0, "default", 0);
    } else {
      CVarArray<SArenaListEntry>* pcList = g_pcWorld->FindArenas(CStr(pcName));
      if (pcList) {
        for (int i = 0; i < pcList->GetCount(); i++)
          m_cConfigs.AddRow(0, (*pcList)[i].m_szName, (*pcList)[i].m_dwId);
        m_dwConfig = 0;
      } else {
        m_cConfigs.AddRow(0, "Ship Not Available", 0xFFFFFFFF);
        m_dwConfig = 0xFFFFFFFF;
      }
    }
  } else
    m_cConfigs.AddRow(0, "Custom Configs Not Available Offline", 0);

  if (m_cName == psType->m_cTypeName) return;
  m_cName = psType->m_cTypeName;
  if (m_pcDxObj) pcObjMgr->Remove(m_pcDxObj);
  const char* pcModel = psType->m_cGfxName.Str();
  m_pcShowGfxObj = (CGfxObj*)g_cResMgr.Load(pcModel);
#line 962
  AOA_ASSERT(m_pcShowGfxObj);
  m_pcDxObj = pcObjMgr->AddRef(m_pcShowGfxObj, true);
  m_pcDxObj->m_bUseMatrix = false;
  m_pcDxObj->Show(false);
  m_pcDxObj->SetCheckDrawn(false);
  m_pcDxObj->SetHideBoxes(true);

  m_cFrontFrame.SetIdentity();
  float fFrontLift = m_pcShowGfxObj->m_cBox.m_vMin.y * -0.16666667f;
  m_cFrontFrame.PlaceAt(m_vFrontPos.x, fFrontLift + m_vFrontPos.y,
                        m_vFrontPos.z);
  m_cFrontFrame.m_vSpeed.y = -TENTH_TURN;
  m_cBackFrame.SetIdentity();
  float fBackLift = m_pcShowGfxObj->m_cBox.m_vMin.y * -0.33333334f;
  m_cBackFrame.PlaceAt(m_vBackPos.x, fBackLift + m_vBackPos.y, m_vBackPos.z);
  m_cBackFrame.RotateUp(HALF_TURN);
  m_cBackFrame.Update(0);
  m_cBackFrame.m_vSpeed.y = -TENTH_TURN;

  CDxMesh* pcEdges = &m_cMeshes[0];
  pcEdges->Clear();
  pcEdges->Setup(false, true, false, 1);
  pcEdges->BuildEdges(m_pcShowGfxObj->m_cMeshes.GetFirstNode()->GetItem(),
                      false);
  pcEdges->SetAllColors(SGfxColor(0x87, 0x99, 0x72));
  pcEdges->m_bUseMatrix = false;
  pcEdges->m_bUseTextures = false;
  for (int i = 0; i < pcEdges->GetVertexCount(); i++)
    pcEdges->SetVertexUV(i, 0, 0.72265625f, 0.078125f);
  CDxMesh* pcInner = &m_cMeshes[1];
  pcInner->Clear();
  pcInner->Setup(false, true, false, 0);
  pcInner->BuildEdges(m_pcShowGfxObj->m_cMeshes.GetFirstNode()->GetItem(),
                      false);
  pcInner->SetAllColors(SGfxColor(0, 0x80, 0x80));
  pcInner->m_bUseMatrix = false;

  m_cEdgeView.Reset();
  m_cEdgeView.RotateUp(HALF_TURN);
  m_cEdgeView.SetDist(m_pcShowGfxObj->m_fRadius * EDGE_VIEW_DIST, true);
  m_cEdgeView.AddMove(CHASE_AXIS_UP, -EIGHTH_TURN, THREE_QUARTERS,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_RIGHT, -EIGHTH_TURN, THREE_QUARTERS,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_DIR, EIGHTH_TURN, THREE_QUARTERS,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_RIGHT, EIGHTH_TURN, THREE_QUARTERS,
                      EDGE_WAIT_TIME);
  m_cSideView.SetIdentity();
  m_cSideView.RotateUp(RIGHT_ANGLE);
  m_cSideView.SetEye(0, 100.0f, 0);
  m_cSideView.Update(0);

  CDxTextMgr* pcText = g_pcGfx->m_pTextMgr;
  pcText->SetText(m_cTexts[FIGHTERTEXT_NAME], psType->m_cTypeName.Str());
  CStr cText(0x80u);
  cText.Append('"');
  AppendStr(cText, psType->m_cTitle);
  cText.Append('"');
  pcText->SetText(m_cTexts[FIGHTERTEXT_TITLE], cText);
  pcText->SetText(m_cTexts[FIGHTERTEXT_MODEL], psType->m_cModel.Str());
  if (!psType->m_cModel.IsEmpty()) {
    char cClass = psType->m_cModel.Str()[0];
    switch (cClass) {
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
  } else
    pcText->SetText(m_cTexts[FIGHTERTEXT_TYPE], " ");
  pcText->SetText(m_cTexts[FIGHTERTEXT_NATION], psType->m_cNation.Str());
  switch (psType->m_iMaker) {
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
  SIZE* pcNameSize = pcText->GetTextSize(m_cTexts[FIGHTERTEXT_NAME]);
#line 1081
  AOA_ASSERT(pcNameSize);
  SIZE* pcTagNationSize = pcText->GetTextSize(m_cTexts[FIGHTERTEXT_TAGNATION]);
  AOA_ASSERT(pcTagNationSize);
  SIZE* pcTagPOCSize = pcText->GetTextSize(m_cTexts[FIGHTERTEXT_TAGMAKER]);
  AOA_ASSERT(pcTagPOCSize);
  SIZE* pcTagConfigSize = pcText->GetTextSize(m_cTexts[FIGHTERTEXT_TAGCONFIG]);
  AOA_ASSERT(pcTagConfigSize);
  int iWide = pcNameSize->cx;
  if (iWide < pcTagNationSize->cx) iWide = pcTagNationSize->cx;
  if (iWide < pcTagPOCSize->cx) iWide = pcTagPOCSize->cx;
  if (iWide < pcTagConfigSize->cx) iWide = pcTagConfigSize->cx;
  int iX = m_sNamePos.x + iWide + 10;
  SetPoint(m_sTitlePos, m_sNamePos.x, m_sNamePos.y + 25);
  SetPoint(m_sTagNationPos, m_sNamePos.x, m_sTitlePos.y + 35);
  SetPoint(m_sTagMakerPos, m_sNamePos.x, m_sTagNationPos.y + 25);
  SetPoint(m_sTagConfigPos, m_sNamePos.x, m_sTagMakerPos.y + 25);
  SetPoint(m_sNationPos, m_sNamePos.x + pcTagNationSize->cx + 10,
           m_sTagNationPos.y);
  SetPoint(m_sMakerPos, iX, m_sTagMakerPos.y);
  SetPoint(m_sConfigPos, m_sNamePos.x + pcTagConfigSize->cx + 10,
           m_sTagConfigPos.y);
  SetPoint(m_sModelPos, iX, m_sNamePos.y + 5);
  SetPoint(m_sTypePos, iX, m_sTitlePos.y);
}

// FUNCTION: AOA_2_8_0 0x469760
// ?OnWinSized@CFighterSelectWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CFighterSelectWin::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                                   SRect* psScreen) {
  if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON) {
    CFighterItemNode* pcNode = m_cItems.m_pcFirstNode;
    while (pcNode) {
      if (pcNode->m_pcItem->m_dwTag == pcRef->m_dwTag) {
        pcNode->m_pcItem->m_cMesh.SetPosition(0, psScreen, 0, 1.0f);
        break;
      }
      pcNode = pcNode->m_pcNext;
    }
  } else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
    m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x4697F0
// ?OnWinScreenMoved@CFighterSelectWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CFighterSelectWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON) {
    CFighterItemNode* pcNode = m_cItems.m_pcFirstNode;
    while (pcNode) {
      if (pcNode->m_pcItem->m_dwTag == pcRef->m_dwTag) {
        pcNode->m_pcItem->m_cMesh.SetPosition(0, psScreen, 0, 1.0f);
        break;
      }
      pcNode = pcNode->m_pcNext;
    }
  } else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
    m_cBlock.SetRect(m_iTrack, psScreen);
}

void CFighterSelectWin::WinChangedVisibile(SWinRef* pcRef, bool bOn) {}

// FUNCTION: AOA_2_8_0 0x469880
// ?OnWinHover@CFighterSelectWin@@UAEXPAUSWinRef@@_N@Z
void CFighterSelectWin::OnWinHover(SWinRef* pcRef, bool bOn) {
  if ((pcRef->m_dwTag & FIGHTERTAG_KIND) == FIGHTERTAG_BUTTON) {
    CFighterItem* pcItem = FindItem(pcRef->m_dwTag);
    if (pcItem) {
      if (bOn) {
        pcItem->m_cMesh.SetAllColors(SGfxColor(0xF5, 0x85, 0));
        pcItem->m_bHover = true;
      } else {
        pcItem->m_cMesh.SetAllColors(SGfxColor(0xFF, 0xFF, 0xFF));
        pcItem->m_bHover = false;
      }
    }
  } else if (pcRef->m_iId == m_cSlider.GetId() && m_iThumb)
    m_cBlock.SetColor(m_iThumb,
                      bOn ? FIGHTERCOLOR_THUMB_HOVER : FIGHTERCOLOR_THUMB);
}

// FUNCTION: AOA_2_8_0 0x469970
// ?OnPress@CFighterSelectWin@@UAEXPAVCWinBtn@@_N1@Z
void CFighterSelectWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if (bDown) return;
  DWORD dwTag = pcBtn->GetTag();
  COptionsDisplay* pcOD = (COptionsDisplay*)m_pcParent;
#line 1225
  AOA_ASSERT(pcOD);
  switch (dwTag & 0xFF) {
    case FIGHTERBTN_CLOSE:
      pcOD->Show(false);
      break;
    case FIGHTERBTN_SELECT:
      if (g_pcWorld->m_acSelf[0].IsChatEnabled()) {
        if (m_dwConfig == -1)
          pcOD->ShowMessage("Fighter Not Available");
        else {
          g_pcComm->SendRequestCustomConfig(0, m_dwConfig, m_cName);
          pcOD->ShowMessage("Requesting fighter...");
        }
      } else {
        g_pcWorld->ChangeObjectVessel(&g_pcWorld->m_acSelf[0], m_cName,
                                      "AoAObjects.odb");
        pcOD->ShowMessage("Fighter changed");
      }
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x469A60
// ?OnSlide@CFighterSelectWin@@UAEXHHPAUSRect@@@Z
void CFighterSelectWin::OnSlide(int iId, int iPos, SRect* psThumb) {
  int iWidth = (int)(m_fScale * 5.0f);
  SWinPoint sWidth;
  sWidth.x = iWidth;
  sWidth.y = iWidth;
  m_cBlock.SetFrame(m_iThumb, psThumb, &sWidth);
  m_cFighters.ScrollToRow(iPos);
}

// FUNCTION: AOA_2_8_0 0x469DB0
// ?Update@CFighterView@@UAEXK@Z
// TEMPLATE: AOA_2_8_0 0x469AE0
// ?AddNode@?$CLinkIDList@VCFighterItem@@I@@QAEPAV?$CLinkIDNode@VCFighterItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x469C80
// ??_G?$CLinkIDNode@VCFighterItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595864
// class CLinkIDNode<CFighterItem, unsigned int>
// TEMPLATE: AOA_2_8_0 0x469E50
// ??0?$CLinkIDNode@VCFighterItem@@I@@QAE@PAV?$CLinkIDList@VCFighterItem@@I@@@Z
// TEMPLATE: AOA_2_8_0 0x46A090
// ?Add@?$CVarArray@VCDxMesh@@@@QAEIIPBVCDxMesh@@@Z
// SYNTHETIC: AOA_2_8_0 0x46A270
// ??_ECDxMesh@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x466570
// ??_GCFighterSelectWin@@UAEPAXI@Z
