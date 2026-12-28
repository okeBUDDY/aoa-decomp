// AoAClientCode\FighterSelectWin.cpp: the window that shows the fighters and
// their configurations and changes the player's.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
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
#include "TerrainNames.hpp"

#define NAME_TEXT_SIZE_UNUSED 0x15u
#line 50 "D:\\dv\\aoa\\src\\AoAClientCode\\FighterSelectWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 50 "C:\\dv\\aoa\\src\\AoAClientCode\\FighterSelectWin.cpp"
#endif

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

// the colors of the window
#define FIGHTERCOLOR_NAME 0xFFFFA23Eu
#define FIGHTERCOLOR_TEXT 0xFFACA493u
#define FIGHTERCOLOR_LABEL 0xFF879972u
#define FIGHTERCOLOR_CONFIG 0xFFF58500u
#define FIGHTERCOLOR_THUMB 0xFF1D1E1Fu
#define FIGHTERCOLOR_THUMB_HOVER 0xFF8395C6u
#define FIGHTERCOLOR_TRACK 0xFF000000u
#define FIGHTERCOLOR_WHITE 0xFFFFFFFFu
#define FIGHTERCOLOR_OPAQUE 0xFFu  // alpha of the lines of the floor
// the same as parts
#define WHITE_COLOR 0xFF, 0xFF, 0xFF
#define FIGHTERWIN_BTN_HOVER_COLOR 0xF5, 0x85, 0
#define LABEL_COLOR 0x87, 0x99, 0x72  // also of the outlines and the tables
#define HIDDEN_EDGES_COLOR 0, 0x80, 0x80
#define LIST_BORDER_COLOR 0, 0, 0xFF
#define FIGHTERWIN_LIST_BACK_COLOR 10, 10, 10, 0
#define CONFIGS_BORDER_COLOR 0xFF, 0xFF, 0
#define CONFIGS_BACK_COLOR 10, 12, 17, 0
#define CONFIGS_HEADER_COLOR 0x9B, 0x9B, 0xE1

// Angles in radians
#define HALF_TURN_RADIANS 3.1415927f
#define THREE_QUARTER_TURN 4.712389f
#define EIGHTH_TURN 0.78539819f
#define TENTH_TURN 0.62831855f
#define FIGHTERWIN_TEX_SIZE 256  // odtextur.tga
#define GRID_LINE_POINTS 9       // of the floor; the last two are not shown
#define GRID_SHOWN_POINTS 7
#define GRID_HIDDEN_POINTS 2
#define GRID_FRONT_POINT 41  // where the ship in front stands
#define GRID_BACK_POINT 120
#define GRID_BRIGHTEST 120
#define EDGE_WAIT_TIME 2000u  // ms between the turns
// the radius that the ship in front is shown with
#define FRONT_SHIP_SIZE 165.0f
#define FRONT_SHIP_SCALE 1.2f
#define BACK_SHIP_SCALE 0.75f
// ahead of the eye, where the spots on the ship are thrown at
#define SPOT_DIST 512.0f
#define SHIPVIEW_NEAREST 10.0f
#define SHIPVIEW_FARTHEST 2000.0f
#define EDGE_VIEW_FOV 0.52359879f  // 30 degrees
#define EDGE_VIEW_DIST 3.7327363f  // times the ship's radius
#define SIDE_VIEW_DIST 100.0f
#define FRONT_SHIP_LIFT -0.16666667f  // times the lowest point of its box
#define BACK_SHIP_LIFT -0.33333334f
#define EDGE_TEX_U 0.72265625f
#define EDGE_TEX_V 0.078125f
#define CAMERA_DIST 512.0f  // of the camera that the 3D object was made for
#define VIEW_START_TIME 100u
// the two outlines in m_cMeshes
#define OUTLINE_EDGES 0u
#define OUTLINE_HIDDEN_EDGES 1u
#define OUTLINE_MESHES 2u

// Places in the window, the ones with F to be scaled by m_fScale
#define HEADING_LEFT_F -22.0f  // to the left
#define HEADING_TOP_F 30.0f    // above the list
#define HEADING_WIDTH_F 80.0f
#define HEADING_HEIGHT_F 27.0f
#define SELECT_LEFT_F -22.0f
#define SELECT_TOP_F -2.0f
#define SELECT_WIDTH_F 88.0f
#define SELECT_HEIGHT_F 36.0f
#define OUTLINES_LEFT_F -50.0f
#define OUTLINES_SIZE_F 180.0f
#define OUTLINES_TOP_GAP 25
#define THUMB_CORNER_F 5.0f
#define NAME_LEFT_GAP 42  // from the list
#define NAME_ABOVE 21
#define FIGHTERWIN_LINE_HEIGHT 25  // of the texts about the ship
#define TITLE_HEIGHT 35
#define TAG_GAP 10    // between a tag and its value
#define MODEL_DOWN 5  // below the top of the name
#define LIST_FONT_SIZE_F 12.0f
#define LIST_FONT_SMALLEST 9
#define LIST_BORDER 1
#define LIST_PADDING 2
#define THUMB_MARGIN 2
#define FIGHTERWIN_THUMB_SMALLEST 10
// room for the texts; 0: as wide as they are
#define FIGHTERWIN_NAME_WIDTH 0xA0
#define FIGHTERWIN_TITLE_WIDTH 0x80
#define TYPE_WIDTH 0x80
#define MAKER_WIDTH 0xD0
#define CONFIG_WIDTH 0x100
#define NATION_WIDTH 0xC0
#define TITLE_LEN 0x80u
#define NO_CONFIG 0xFFFFFFFFu    // m_dwConfig when the ship can't be had
#define FIGHTERBTN_NUMBER 0xFFu  // of a button's tag

// Places in odtextur.tga
#define TEX_HEADING 0, 0xBF, 80, 27
#define TEX_SELECT 0x64, 0xCE, 88, 36
#define TEX_SLIDER 0xA8, 2, 10, 10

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
  m_dwUnused = 0u;
  m_uTextureID = 0u;
  m_pcShowGfxObj = NULL;
  m_pcDxObj = NULL;
  m_iTextLayer = 1;
  m_fScale = 1.0f;
  m_cMeshes.SetSize(OUTLINE_MESHES);
  m_cHitTest.m_bFirstOnly = true;
  m_iPage = 1;
  m_cHitTest.SetMeshes(true);
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_iTrack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iTrack, FIGHTERCOLOR_TRACK);
  m_iThumb = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  m_cBlock.SetColor(m_iThumb, FIGHTERCOLOR_THUMB);
  SetCanHover(false);
  SetDrag(false, false);
  SetSizable(false, false);
  Show(false);
  Attach(this);
  AddChild(&m_cSlider, false);
  m_cSlider.AddListener(this, this);
  m_dwConfig = 0u;
}

// FUNCTION: AOA_2_8_0 0x466630
// ??1CFighterSelectWin@@UAE@XZ
CFighterSelectWin::~CFighterSelectWin() {}

// The rectangle on the screen that an object's box covers, seen from pvEye.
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

// Builds the page from the 3D object "fighterselect": its meshes are drawn, and
// some only show, by their name, where the lists and the slider go.
// FUNCTION: AOA_2_8_0 0x466B50
// ?Setup@CFighterSelectWin@@QAEXPAVCDx3DSurface@@@Z
void CFighterSelectWin::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj("fighterselect");
#line 243
  AOA_ASSERT(pcGfxObj);
  m_uTextureID =
      g_pcGfx->GetImageMgr()->Load("odtextur.tga", false, false, false);
#line 248
  AOA_ASSERT(m_uTextureID);

  // the camera that the 3D object was made for
  CGfxCam cCamera;
  cCamera.SetPos(0, 0, CAMERA_DIST);
  cCamera.m_sData.m_vTarget = CVector(0, 0, 0);
  CGfxCam* pcCamera = &cCamera;
#line 258
  AOA_ASSERT(pcCamera);
  float fDist = ((int)m_pc3D->m_pcTarget->GetSurfWidth() >> 1) /
                (float)tan(RIGHT_ANGLE_RADIANS / 2);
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
  m_cView.Update(VIEW_START_TIME);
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
      pcDxMesh->Setup(VERTEX_WORLD_COLOR_PICTURE);
      pcDxMesh->BuildEdges(pcMesh, false);
      int iVertex = 0;
      int iLines = pcDxMesh->GetVertexCount() / GRID_LINE_POINTS / 2u;
      for (int i = 0; i < iLines; i++) {
        int iColor = i * (GRID_BRIGHTEST / iLines);
        DWORD dwColor = MakeColor(FIGHTERCOLOR_OPAQUE, iColor, iColor, iColor);
        pcDxMesh->SetColor(iVertex, GRID_SHOWN_POINTS, dwColor);
        pcDxMesh->SetColor(iVertex + GRID_SHOWN_POINTS, GRID_HIDDEN_POINTS, 0u);
        iVertex += GRID_LINE_POINTS;
      }
      for (i = 0; i < iLines; i++) {
        int iColor = i * (GRID_BRIGHTEST / iLines);
        DWORD dwColor = GRID_BRIGHTEST - iColor;
        dwColor = MakeColor(FIGHTERCOLOR_OPAQUE, dwColor, dwColor, dwColor);
        pcDxMesh->SetColor(iVertex, GRID_SHOWN_POINTS, dwColor);
        pcDxMesh->SetColor(iVertex + GRID_SHOWN_POINTS, GRID_HIDDEN_POINTS, 0u);
        iVertex += GRID_LINE_POINTS;
      }
      m_vFrontPos = pcMesh->m_cVertices[GRID_FRONT_POINT].m_vPos;
      m_vFrontPos += pcMesh->GetWorldPosRef();
      m_vBackPos = pcMesh->m_cVertices[GRID_BACK_POINT].m_vPos;
      m_vBackPos += pcMesh->GetWorldPosRef();
      *(CModelFrame*)pcItem = pcMesh->m_cNode.m_cFrame;
      pcItem->m_dwTag = FIGHTERTAG_MESH | iItem;
    } else if (pcMesh->m_cName.Compare("grid2", false)) {
    } else if (pcMesh->m_cName.Compare("Text-Ftrs", false)) {
      pcDxMesh->Setup(VERTEX_SCREEN_COLOR_PICTURE);
      pcDxMesh->AddRect(true);
      pcDxMesh->SetColor(0, RECT_CORNERS, FIGHTERCOLOR_WHITE);
      pcItem->m_uTextureID = m_uTextureID;
      pcItem->m_iKind = CFighterItem::ceKindMesh;
      pcTextMesh = pcDxMesh;
    } else if (pcMesh->m_cName.Compare("ListBox", false)) {
      SRect sRect;
      Project(&sRect, pcMesh, &pcCamera->GetPos(), fDist);
      m_sListSize.Set(sRect.GetWidth(), sRect.GetHeight());
      m_cFighters.SetRect(&sRect);
      SWinPoint sPos(m_cFighters.m_rcWin.left, m_cFighters.m_rcWin.top);
      sPos.x += m_cFighters.m_rcWin.GetWidth() + NAME_LEFT_GAP;
      sPos.y -= NAME_ABOVE;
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
      pcDxMesh->Setup(VERTEX_WORLD_COLOR_PICTURE);
      pcDxMesh->Build(pcMesh, false);
      pcDxMesh->m_bUseTextures = false;
      CGfxList* pcList = pcDxMesh;
      pcList->SetAllColors(SGfxColor(WHITE_COLOR));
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
    sRect.SetPosSize(sPos.x - (int)(m_fScale * HEADING_LEFT_F),
                     sPos.y - (int)(m_fScale * HEADING_TOP_F),
                     (int)(m_fScale * HEADING_WIDTH_F),
                     (int)(m_fScale * HEADING_HEIGHT_F));
    pcTextMesh->SetPosition(0, &sRect, 0, 1.0f);
    sRect.SetPosSize(TEX_HEADING);
    pcTextMesh->SetTexRect(0, 0, &sRect, FIGHTERWIN_TEX_SIZE,
                           FIGHTERWIN_TEX_SIZE);
  }

  m_cFighters.SetText("FighterList");
  m_cFighters.SetNotify(this);
  m_cFighters.SetGfxEngine(g_pcGfx);
  m_cFighters.SetBorder(LIST_BORDER, LIST_BORDER,
                        &SGfxColor(LIST_BORDER_COLOR));
  m_cFighters.SetPadding(LIST_PADDING, LIST_PADDING);
  m_cFighters.SetBackColor(SFullColor(FIGHTERWIN_LIST_BACK_COLOR));
  m_cFighters.ShowHeader(false);
  SGfxTableCol* psCol = m_cFighters.AddColumn(
      CStr("Fighter"),
      m_cFighters.m_rcClient.right - m_cFighters.m_rcClient.left + 1);
  int iSize = (int)(m_fScale * LIST_FONT_SIZE_F);
  if (iSize < LIST_FONT_SMALLEST) iSize = LIST_FONT_SMALLEST;
  psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
  psCol->m_cFont.SetColor(SFullColor(LABEL_COLOR, 0u));
  psCol->m_bHover = true;

  CVarArray<CStr> cNames;
  g_cResMgr.GetFighterNames(&cNames, OBJECT_DATABASE_FILE);
  SortNames(cNames);
  for (unsigned int i = 0u; i < cNames.GetCount(); i++)
    m_cFighters.AddRow(0, cNames[i], 0u);

  SRect sPart;
  sPart.SetPosSize(TEX_SLIDER);
  m_cBlock.SetTex(m_iTrack, &sPart, FIGHTERWIN_TEX_SIZE, FIGHTERWIN_TEX_SIZE);
  m_cBlock.SetFrameTex(m_iThumb, &sPart, &sPart, &sPart, &sPart,
                       FIGHTERWIN_TEX_SIZE, FIGHTERWIN_TEX_SIZE);
  m_cSlider.SetPage(m_iPage);
  m_cSlider.SetRange(0, cNames.GetCount());
  m_cSlider.SetPos(0);
  m_cSlider.SetThumbMargins(THUMB_MARGIN, THUMB_MARGIN, THUMB_MARGIN,
                            THUMB_MARGIN);
  m_cSlider.SetMinThumb(FIGHTERWIN_THUMB_SMALLEST);
  m_cSlider.SetCanHover(true);

  m_cConfigs.SetText("ConfigList");
  m_cConfigs.SetNotify(this);
  m_cConfigs.SetGfxEngine(g_pcGfx);
  m_cConfigs.SetBorder(LIST_BORDER, LIST_BORDER,
                       &SGfxColor(CONFIGS_BORDER_COLOR));
  m_cConfigs.SetPadding(0, 0);
  m_cConfigs.SetBackColor(SFullColor(CONFIGS_BACK_COLOR));
  m_cConfigs.ShowHeader(true);
  psCol = m_cConfigs.AddColumn(
      CStr("Available Configurations"),
      m_cConfigs.m_rcClient.right - m_cConfigs.m_rcClient.left + 1);
  iSize = (int)(m_fScale * LIST_FONT_SIZE_F);
  if (iSize < LIST_FONT_SMALLEST) iSize = LIST_FONT_SMALLEST;
  psCol->m_cFont.Create(CStr("Verdana"), iSize, 0);
  psCol->m_cFont.SetColor(SFullColor(LABEL_COLOR, 0u));
  psCol->m_cHeaderFont.SetColor(SGfxColor(CONFIGS_HEADER_COLOR));
  psCol->m_bHover = true;

  // the button
  CFighterItem* pcItem = m_cItems.AddNode()->GetItem();
  pcItem->CreateWin(CFighterItem::ceKindButton,
                    FIGHTERTAG_BUTTON | FIGHTERBTN_SELECT, this);
  pcItem->m_pcWin->Show(true);
  SRect sRect;
  SWinPoint sPos(m_cFighters.m_rcWin.left, m_cFighters.m_rcWin.bottom);
  sRect.SetPosSize(sPos.x - (int)(m_fScale * SELECT_LEFT_F),
                   sPos.y - (int)(m_fScale * SELECT_TOP_F),
                   (int)(m_fScale * SELECT_WIDTH_F),
                   (int)(m_fScale * SELECT_HEIGHT_F));
  pcItem->m_uTextureID = m_uTextureID;
  pcItem->m_cMesh.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  pcItem->m_cMesh.AddRect(true);
  pcItem->m_cMesh.SetColor(0, RECT_CORNERS, FIGHTERCOLOR_WHITE);
  pcItem->m_pcWin->SetRect(&sRect);
  sRect.SetPosSize(TEX_SELECT);
  pcItem->m_cMesh.SetTexRect(0, 0, &sRect, FIGHTERWIN_TEX_SIZE,
                             FIGHTERWIN_TEX_SIZE);
  pcItem->m_cMesh.m_bUseTextures = false;

  CDxTextMgr* pcText = g_pcGfx->m_pcTextMgr;
  m_iTextLayer = 1;
  m_cTexts.SetSize(FIGHTERTEXT_COUNT);
  m_cTexts[FIGHTERTEXT_NAME] = pcText->CreateText("Fighter", DXFONT_LARGE_SANS,
                                                  false, FIGHTERWIN_NAME_WIDTH);
  m_cTexts[FIGHTERTEXT_TITLE] = pcText->CreateText(
      "Translation", DXFONT_MEDIUM_SANS, false, FIGHTERWIN_TITLE_WIDTH);
  m_cTexts[FIGHTERTEXT_MODEL] =
      pcText->CreateText("M-9999", DXFONT_MEDIUM_SANS, false, 0);
  m_cTexts[FIGHTERTEXT_TYPE] =
      pcText->CreateText("Fighter Type", DXFONT_MEDIUM_SANS, false, TYPE_WIDTH);
  m_cTexts[FIGHTERTEXT_MAKER] = pcText->CreateText(
      "Place of Construction", DXFONT_MEDIUM_SANS, false, MAKER_WIDTH);
  m_cTexts[FIGHTERTEXT_CONFIG] = pcText->CreateText(
      "Configuration", DXFONT_MEDIUM_SANS, false, CONFIG_WIDTH);
  m_cTexts[FIGHTERTEXT_NATION] =
      pcText->CreateText("Nation", DXFONT_MEDIUM_SANS, false, NATION_WIDTH);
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
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  if (m_cFighters.GetTag() == dwTag) {
    SGfxTableCell* psCell = m_cFighters.GetItemCell(0, iRow);
    g_cLog.Printf("Table item selected (%s)", psCell->GetText().Str());
    SelectFighter(psCell->GetText().Str(), 0);
  }
  if (m_cConfigs.GetTag() == dwTag) {
    SGfxTableCell* psCell = m_cConfigs.CellAt(0, iRow);
    m_dwConfig = psCell->GetData();
    if (m_dwConfig != NO_CONFIG)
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

// Places the texts about the fighter and turns its pictures.
// FUNCTION: AOA_2_8_0 0x467F50
// ?Update@CFighterSelectWin@@QAEXPAUSView@CDx7Api@@@Z
void CFighterSelectWin::Update(CDx7Api::SView* pView) {
  if (!m_bVisible) return;
  if (m_iPage != m_cFighters.m_iRowsInView) {
    m_iPage = m_cFighters.m_iRowsInView;
    m_cSlider.SetPage(m_iPage);
  }
  CDxTextMgr* pcText = g_pcGfx->m_pcTextMgr;
  pcText->SetLayer(m_iTextLayer);
  if (m_cTexts.GetCount()) {
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NAME], NULL,
                      FIGHTERCOLOR_NAME, NAME_TEXT_SIZE_UNUSED, &m_sNamePos,
                      false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TITLE], NULL,
                      FIGHTERCOLOR_TEXT, TEXT_SIZE_UNUSED, &m_sTitlePos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MODEL], NULL,
                      FIGHTERCOLOR_TEXT, TEXT_SIZE_UNUSED, &m_sModelPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TYPE], NULL,
                      FIGHTERCOLOR_TEXT, TEXT_SIZE_UNUSED, &m_sTypePos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGNATION], NULL,
                      FIGHTERCOLOR_LABEL, TEXT_SIZE_UNUSED, &m_sTagNationPos,
                      false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_NATION], NULL,
                      FIGHTERCOLOR_TEXT, TEXT_SIZE_UNUSED, &m_sNationPos, false,
                      DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_CONFIG], NULL,
                      FIGHTERCOLOR_CONFIG, TEXT_SIZE_UNUSED, &m_sConfigPos,
                      false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGMAKER], NULL,
                      FIGHTERCOLOR_LABEL, TEXT_SIZE_UNUSED, &m_sTagMakerPos,
                      false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_TAGCONFIG], NULL,
                      FIGHTERCOLOR_LABEL, TEXT_SIZE_UNUSED, &m_sTagConfigPos,
                      false, DXTEXT_LEFT);
    pcText->PlaceText(m_iTextLayer, m_cTexts[FIGHTERTEXT_MAKER], NULL,
                      FIGHTERCOLOR_TEXT, TEXT_SIZE_UNUSED, &m_sMakerPos, false,
                      DXTEXT_LEFT);
  }
  m_cFrontFrame.Update(pView->m_dwTime);
  m_cBackFrame.Update(pView->m_dwTime);
  m_cEdgeView.Update(pView->m_dwTime);
  m_cMeshes[OUTLINE_EDGES].SetFacingEdges(m_cEdgeView.GetViewDir());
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

// Draws the texts and labels, the chosen ship twice, large in front and small
// behind, and its turning outlines in a view of their own.
// FUNCTION: AOA_2_8_0 0x4681B0
// ?Draw@CFighterSelectWin@@QAEXPAUIDirect3DDevice7@@_N@Z
void CFighterSelectWin::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_bVisible) return;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
  g_pcGfx->m_c3DSurface.SetProjection(RIGHT_ANGLE_RADIANS, SHIPVIEW_NEAREST,
                                      SHIPVIEW_FARTHEST, false);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cView.GetView());
  if (bScene) piDevice->BeginScene();
  DrawItems(piDevice, pcStates, pcStages);

  if (m_pcDxObj) {
    float fDist;
    int i;
    bool bSpots = ((CGfxList*)m_pcDxObj->m_cMeshes[0u])->m_uVertexUVCount > 1u;
    if (bSpots) {
      CVector vEye;
      vEye.x = m_cView.m_vPos.x;
      vEye.y = m_cView.m_vPos.y;
      vEye.z = m_cView.m_vPos.z;
      vEye.SetDiff(vEye, (CVector&)m_cFrontFrame.m_vPos);
      CVector vDir = m_cView.GetViewDir();
      TurnIntoFrame(m_cFrontFrame, &vEye);
      TurnIntoFrame(m_cFrontFrame, &vDir);
      fDist = vEye.GetLenRoot();
      vDir *= SPOT_DIST;
      vDir -= vEye;
      vDir.Normalize();
      vEye = -vDir * fDist;
      for (i = 0; i < (int)m_pcDxObj->m_cMeshes.m_uCount; i++)
        m_pcDxObj->m_cMeshes[i]->ProjectTexture(1u, vEye, vDir,
                                                &m_cView.GetViewRight());
    }
    float fRadius = m_pcShowGfxObj->m_fRadius;
    float fScale = FRONT_SHIP_SIZE / fRadius;
    D3DMATRIX sMatrix;
    CDxMesh::ToD3DMatrix(&sMatrix, &m_cFrontFrame);
    sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(fScale * FRONT_SHIP_SCALE));
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0u);
    if (bSpots) {
      CVector vEye;
      vEye.x = m_cView.m_vPos.x;
      vEye.y = m_cView.m_vPos.y;
      vEye.z = m_cView.m_vPos.z;
      vEye.SetDiff(vEye, (CVector&)m_cBackFrame.m_vPos);
      CVector vDir = m_cView.GetViewDir();
      TurnIntoFrame(m_cBackFrame, &vEye);
      TurnIntoFrame(m_cBackFrame, &vDir);
      fDist = GetEyeDistance(vEye);
      vDir *= SPOT_DIST;
      vDir -= vEye;
      vDir.Normalize();
      vEye = -vDir * fDist;
      for (i = 0; i < (int)m_pcDxObj->m_cMeshes.GetCount(); i++)
        m_pcDxObj->m_cMeshes.m_pacList[i]->ProjectTexture(
            1u, vEye, vDir, &m_cView.GetViewRight());
    }
    CDxMesh::ToD3DMatrix(&sMatrix, &m_cBackFrame);
    sMatrix = MultiplyMatrix(sMatrix, ScaleMatrix(BACK_SHIP_SCALE));
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    m_pcDxObj->Draw(piDevice, m_pcShowGfxObj, 0u);
  }

  // the outlines, in a small view of their own below the texts
  D3DVIEWPORT7 sOldView;
  piDevice->GetViewport(&sOldView);
  D3DVIEWPORT7 sView = sOldView;
  sView.dwX = m_sNamePos.x - (int)(m_fScale * OUTLINES_LEFT_F);
  sView.dwY = m_sTagMakerPos.y + OUTLINES_TOP_GAP;
  int iSize = (int)(m_fScale * OUTLINES_SIZE_F);
  sView.dwWidth = iSize;
  sView.dwHeight = iSize;
  sView.dvMinZ = 0;
  sView.dvMaxZ = 1.0f;
  piDevice->SetViewport(&sView);
  m_pc3D->SetSize(sView.dwWidth, sView.dwHeight, false);
  m_pc3D->SetFov(EDGE_VIEW_FOV);
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, m_cEdgeView.GetView());
  m_cMeshes[OUTLINE_EDGES].DrawPrimitive(NULL, piDevice, 0u);
  piDevice->SetViewport(&sOldView);
  m_pc3D->SetSize(m_pc3D->m_pcTarget->m_dwSurfWidth,
                  m_pc3D->m_pcTarget->m_dwSurfHeight, false);
  g_pcGfx->m_c3DSurface.SetFov(RIGHT_ANGLE_RADIANS);
  if (bScene) piDevice->EndScene();
  m_cFighters.Draw((DWORD)m_pc3D->m_pcTarget);
  m_cConfigs.Draw((DWORD)m_pc3D->m_pcTarget);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

static inline void SetUseMatrix(CDxObj* pcObj, bool bOn) {
  pcObj->m_bUseMatrix = bOn;
}

// Lists the configurations of a ship type and, if it is another one than
// before, takes its model for the two ships and the outlines.
// FUNCTION: AOA_2_8_0 0x468C50
// ?SelectFighter@CFighterSelectWin@@QAEXPBDH@Z
void CFighterSelectWin::SelectFighter(const char* pcName, int iUnused) {
  if (!g_pcGfx || !g_pcGfx->IsActive()) return;
  CDxObjMgr* pcObjMgr = g_pcGfx->m_pcObjMgr;
  CSceneObj* pcType = g_cResMgr.FindObjType(pcName);
  if (!pcType) return;

  m_cConfigs.RemoveRows();
  if (g_pcWorld->m_acSelf[0].IsOnline()) {
    if (g_pcWorld->m_bAllArenas) {
      m_dwConfig = 0u;
      m_cConfigs.AddRow(0, "default", 0u);
    } else {
      CVarArray<SArenaListEntry>* pcList = g_pcWorld->FindArenas(CStr(pcName));
      if (pcList) {
        for (int i = 0; i < pcList->GetCount(); i++)
          m_cConfigs.AddRow(0, (*pcList)[i].m_szName, (*pcList)[i].m_dwId);
        m_dwConfig = 0u;
      } else {
        m_cConfigs.AddRow(0, "Ship Not Available", NO_CONFIG);
        m_dwConfig = NO_CONFIG;
      }
    }
  } else
    m_cConfigs.AddRow(0, "Custom Configs Not Available Offline", 0u);

  if (m_cName == pcType->m_cTypeName) return;
  m_cName = pcType->m_cTypeName;
  if (m_pcDxObj) pcObjMgr->Remove(m_pcDxObj);
  const char* pcModel = pcType->m_cGfxName.Str();
  m_pcShowGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj(pcModel);
#line 962
  AOA_ASSERT(m_pcShowGfxObj);
  m_pcDxObj = pcObjMgr->AddRef(m_pcShowGfxObj, true);
#if AOA_VERSION >= AOA_2_8_2
  m_pcDxObj->m_bHideMeshes = false;
  SetUseMatrix(m_pcDxObj, false);
#else
  m_pcDxObj->m_bUseMatrix = false;
#endif
  m_pcDxObj->Show(false);
  m_pcDxObj->SetCheckDrawn(false);
  m_pcDxObj->SetHideBoxes(true);

  m_cFrontFrame.SetIdentity();
  float fFrontLift = m_pcShowGfxObj->m_cBox.m_vMin.y * FRONT_SHIP_LIFT;
  m_cFrontFrame.PlaceAt(m_vFrontPos.x, fFrontLift + m_vFrontPos.y,
                        m_vFrontPos.z);
  m_cFrontFrame.m_vSpeed.y = -TENTH_TURN;
  m_cBackFrame.SetIdentity();
  float fBackLift = m_pcShowGfxObj->m_cBox.m_vMin.y * BACK_SHIP_LIFT;
  m_cBackFrame.PlaceAt(m_vBackPos.x, fBackLift + m_vBackPos.y, m_vBackPos.z);
  m_cBackFrame.RotateUp(HALF_TURN_RADIANS);
  m_cBackFrame.Update(0u);
  m_cBackFrame.m_vSpeed.y = -TENTH_TURN;

  CDxMesh* pcEdges = &m_cMeshes[OUTLINE_EDGES];
  pcEdges->Clear();
  pcEdges->Setup(VERTEX_WORLD_COLOR_PICTURE);
  pcEdges->BuildEdges(m_pcShowGfxObj->m_cMeshes.GetFirstNode()->GetItem(),
                      false);
  pcEdges->SetAllColors(SGfxColor(LABEL_COLOR));
  pcEdges->m_bUseMatrix = false;
  pcEdges->m_bUseTextures = false;
  for (int i = 0; i < pcEdges->GetVertexCount(); i++)
    pcEdges->SetVertexUV(i, 0u, EDGE_TEX_U, EDGE_TEX_V);
  CDxMesh* pcHidden = &m_cMeshes[OUTLINE_HIDDEN_EDGES];
  pcHidden->Clear();
  pcHidden->Setup(VERTEX_WORLD_COLOR);
  pcHidden->BuildEdges(m_pcShowGfxObj->m_cMeshes.GetFirstNode()->GetItem(),
                       false);
  pcHidden->SetAllColors(SGfxColor(HIDDEN_EDGES_COLOR));
  pcHidden->m_bUseMatrix = false;

  m_cEdgeView.Reset();
  m_cEdgeView.RotateUp(HALF_TURN_RADIANS);
  m_cEdgeView.SetDist(m_pcShowGfxObj->m_fRadius * EDGE_VIEW_DIST, true);
  m_cEdgeView.AddMove(CHASE_AXIS_UP, -EIGHTH_TURN, THREE_QUARTER_TURN,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_RIGHT, -EIGHTH_TURN, THREE_QUARTER_TURN,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_DIR, EIGHTH_TURN, THREE_QUARTER_TURN,
                      EDGE_WAIT_TIME);
  m_cEdgeView.AddMove(CHASE_AXIS_RIGHT, EIGHTH_TURN, THREE_QUARTER_TURN,
                      EDGE_WAIT_TIME);
  m_cSideView.SetIdentity();
  m_cSideView.RotateUp(RIGHT_ANGLE_RADIANS);
  m_cSideView.SetEye(0, SIDE_VIEW_DIST, 0);
  m_cSideView.Update(0u);

  CDxTextMgr* pcText = g_pcGfx->m_pcTextMgr;
  pcText->SetText(m_cTexts[FIGHTERTEXT_NAME], pcType->m_cTypeName.Str());
  CStr cText(TITLE_LEN);
  cText.Append('"');
  AppendStr(cText, pcType->m_cTitle);
  cText.Append('"');
  pcText->SetText(m_cTexts[FIGHTERTEXT_TITLE], cText);
  pcText->SetText(m_cTexts[FIGHTERTEXT_MODEL], pcType->m_cModel.Str());
  if (!pcType->m_cModel.IsEmpty()) {
    char cClass = pcType->m_cModel.Str()[0];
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
  pcText->SetText(m_cTexts[FIGHTERTEXT_NATION], pcType->m_cNation.Str());
  switch (pcType->m_iMaker) {
    case MAKER_NSATYE:
      cText = "Nsatye Shipping Yards";
      break;
    case MAKER_TEHRKN:
      cText = "Tehrkn Industries";
      break;
    case MAKER_CHRSK:
      cText = "Chr'sk Group";
      break;
    case MAKER_ILYA_KAUTE:
      cText = "Ilya-Kaute Consortium";
      break;
    case MAKER_LASADI:
      cText = "Lasadi Shipyards";
      break;
    case MAKER_IMPERIUM:
      cText = "Imperium Royal Engineers";
      break;
    case MAKER_ILIAT:
      cText = "Iliat Shipyards";
      break;
    case MAKER_SULAMSATT:
      cText = "Sulamsatt Industries";
      break;
    case MAKER_KALOME:
      cText = "Kalome Corp.";
      break;
    case MAKER_ILYA_KALOMUE:
      cText = "Ilya-Kaute and Kalomue Corp.";
      break;
    case MAKER_TCHGRAL:
      cText = "Tch'gral Group";
      break;
    case MAKER_BYATT:
      cText = "Byatt Shipyards";
      break;
    case MAKER_KUMYAT:
      cText = "Kumyat Shipyards";
      break;
    case MAKER_AMERICAN:
      cText = "American Aerospace";
      break;
    case MAKER_TAU_ONE:
      cText = "Tau One Industries";
      break;
    case MAKER_MYNX:
      cText = "Mynx Corporation";
      break;
    case MAKER_QUINLYNN:
      cText = "Quinlynn Zerefutomm";
      break;
    case MAKER_KATOKA_CHYL:
      cText = "Katoka-Chyl Xmat";
      break;
    case MAKER_RENALDI:
      cText = "Renaldi Industries";
      break;
    case MAKER_SOLMA:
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
#line LINE_IN(1081, 1082, 1082)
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
  int iX = m_sNamePos.x + iWide + TAG_GAP;
  SetPoint(m_sTitlePos, m_sNamePos.x, m_sNamePos.y + FIGHTERWIN_LINE_HEIGHT);
  SetPoint(m_sTagNationPos, m_sNamePos.x, m_sTitlePos.y + TITLE_HEIGHT);
  SetPoint(m_sTagMakerPos, m_sNamePos.x,
           m_sTagNationPos.y + FIGHTERWIN_LINE_HEIGHT);
  SetPoint(m_sTagConfigPos, m_sNamePos.x,
           m_sTagMakerPos.y + FIGHTERWIN_LINE_HEIGHT);
  SetPoint(m_sNationPos, m_sNamePos.x + pcTagNationSize->cx + TAG_GAP,
           m_sTagNationPos.y);
  SetPoint(m_sMakerPos, iX, m_sTagMakerPos.y);
  SetPoint(m_sConfigPos, m_sNamePos.x + pcTagConfigSize->cx + TAG_GAP,
           m_sTagConfigPos.y);
  SetPoint(m_sModelPos, iX, m_sNamePos.y + MODEL_DOWN);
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
        pcItem->m_cMesh.SetAllColors(SGfxColor(FIGHTERWIN_BTN_HOVER_COLOR));
        pcItem->m_bHover = true;
      } else {
        pcItem->m_cMesh.SetAllColors(SGfxColor(WHITE_COLOR));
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
#line LINE_IN(1225, 1226, 1226)
  AOA_ASSERT(pcOD);
  switch (dwTag & FIGHTERBTN_NUMBER) {
    case FIGHTERBTN_CLOSE:
      pcOD->Show(false);
      break;
    case FIGHTERBTN_SELECT:
      if (g_pcWorld->m_acSelf[0].IsOnline()) {
        if (m_dwConfig == NO_CONFIG)
          pcOD->ShowMessage("Fighter Not Available");
        else {
          g_pcComm->SendRequestCustomConfig(0u, m_dwConfig, m_cName);
          pcOD->ShowMessage("Requesting fighter...");
        }
      } else {
        g_pcWorld->ChangeObjectVessel(&g_pcWorld->m_acSelf[0], m_cName,
                                      OBJECT_DATABASE_FILE);
        pcOD->ShowMessage("Fighter changed");
      }
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x469A60
// ?OnSlide@CFighterSelectWin@@UAEXHHPAUSRect@@@Z
void CFighterSelectWin::OnSlide(int iId, int iPos, SRect* psThumb) {
  int iWidth = (int)(m_fScale * THUMB_CORNER_F);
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

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x4635C0
// ??_GCFighterSelectWin@@UAEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x466FC0
// ?Remove@?$CVarArray@USGfxHit@@@@QAEXJJ@Z

#if AOA_VERSION >= AOA_2_9_2
typedef char
    CheckFighterSelectWin[sizeof(CFighterSelectWin) == 0x1F94u ? 1 : -1];
typedef char CheckFighterItem[sizeof(CFighterItem) == 0x2E0u ? 1 : -1];
#else
typedef char
    CheckFighterSelectWin[sizeof(CFighterSelectWin) == 0x1F80u ? 1 : -1];
typedef char CheckFighterItem[sizeof(CFighterItem) == 0x2A4u ? 1 : -1];
#endif
