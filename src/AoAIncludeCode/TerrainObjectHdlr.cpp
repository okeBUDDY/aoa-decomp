#line 2 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\TerrainObjectHdlr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\TerrainObjectHdlr.cpp"
#endif
// CTerrainObjectHandler: the terrain objects of the arena (original:
// D:\dv\aoa\Src\AoAIncludeCode\TerrainObjectHdlr.cpp, 0x4984B0-0x49AF5F).

// the headers below need these first
#include <stdio.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "ObjectAI.hpp"
#include "Params.hpp"
#include "Random.hpp"
#include "ResMgr.hpp"
#include "StrParser.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"
#include "ZoneHandler.hpp"

// What a placeholder item of a terrain stands for (CGfxDummy::GetCategory).
enum {
  DUMMY_IGNORED_1 = 1,
  DUMMY_TURRET = 3,
  DUMMY_BUOY = 4,
  DUMMY_FLAG = 5,
  DUMMY_WARPGATE = 6,
  DUMMY_CUBE = 7,
  DUMMY_IGNORED_8 = 8,
  DUMMY_OBJECT = 9,
  DUMMY_SHIP_OBJECT = 10  // CDxCapShipMesh::ceDummyObj
};

typedef CLinkIDNode<CGfxDummy, unsigned int> CGfxDummyNode;

#define TERRAIN_NAME_LEN 0x18  // of an object in a terrain file
#if AOA_VERSION >= AOA_2_9_2
#define TERRAIN_OBJECT_NAME "%s%08X"  // database, net id
#else
#define TERRAIN_OBJECT_NAME "%s%08lX"
#endif
// 2.9.2 places turrets and flags otherwise, but the text for them still counts
// for the inliner. Its words are those of 2.8.2, so the variant's name and the
// way in which it is switched off are guesses.
#if AOA_VERSION >= AOA_2_9_2
#define PLACE_TURRETS_AND_FLAGS false
#define DUMMY_VARIANT "Variant"
#else
#define PLACE_TURRETS_AND_FLAGS true
#endif
#define FLAG_SPIN_MIN 20
#define FLAG_SPIN_MAX 60
#define TURRET_SHIELD 10.0f  // the most, and percent of it
#define DEATH_TYPES 5        // DEATH_DESTROYED to DEATH_NEVER
// every change of the terrain by a command is saved to it
#define TERRAIN_SAVE_FILE "temp.trn"
#define LINKED_OBJECTS_MAX 9  // in one packet
#define TERRAIN_CHECK 0xFADE1234u

// An object in a terrain file (0x21C bytes).
struct STerrainRecord {
  char m_szDatabase[OBJECT_NAME_LEN];  // +0x000
  char m_szVessel[OBJECT_NAME_LEN];    // +0x040
  char m_szName[TERRAIN_NAME_LEN];     // +0x080 "---": to be made up
  SShipState m_sState;                 // +0x098
  int m_iType;                         // +0x200
  DWORD m_dwDeathType;                 // +0x204
  DWORD m_adwUnused[2];
  DWORD m_dwTurnRate;  // +0x210
  float m_fMaxShield;  // +0x214
  DWORD m_dwCheck;     // +0x218 TERRAIN_CHECK
};

// Which object belongs to which, in a terrain file after the objects.
struct STerrainLink {
  char m_szChild[TERRAIN_NAME_LEN];   // +0x00
  char m_szParent[TERRAIN_NAME_LEN];  // +0x18
};

// The gates of a terrain follow an entry with the terrain's name.
struct SGateEntry  // 0x58 bytes
{
  float m_fX;                      // +0x00
  float m_fY;                      // +0x04
  float m_fZ;                      // +0x08
  float m_fToX;                    // +0x0C where it leads to
  float m_fToY;                    // +0x10
  float m_fToZ;                    // +0x14
  char m_szName[OBJECT_NAME_LEN];  // +0x18
};

// The same for the docks and the cubes.
struct SDockEntry  // 0x64 bytes
{
  float m_fX;                      // +0x00
  float m_fY;                      // +0x04
  float m_fZ;                      // +0x08
  float m_fDirX;                   // +0x0C
  float m_fDirY;                   // +0x10
  float m_fDirZ;                   // +0x14
  float m_fRightX;                 // +0x18 not used
  float m_fRightY;                 // +0x1C
  float m_fRightZ;                 // +0x20
  char m_szName[OBJECT_NAME_LEN];  // +0x24
};

// GLOBAL: AOA_2_8_0 0x5CF940
static SGateEntry s_asGates[] = {
    {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "arena1a"},
    {10271.0f, 213433.0f, 675483.0f, 1303.0f, 25532.0f, 5248.0f, "Home Rail 1"},
    {855753.0f, 245971.0f, 1032091.0f, 1303.0f, 25532.0f, 5248.0f,
     "Home Rail 2"},
    {861775.0f, -238857.0f, 1023471.0f, 1303.0f, 25532.0f, 5248.0f,
     "Home Rail 3"},
    {396425.0f, 180944.0f, -592626.0f, 1303.0f, 25532.0f, 5248.0f,
     "Home Rail 4"},
    {14081.0f, -150.0f, 2827.0f, 857775.0f, -238857.0f, 1026471.0f, "Base 1"},
    {18081.0f, -150.0f, 2827.0f, 394425.0f, 180944.0f, -592626.0f, "Base 2"},
    {0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, ""},
    {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "outerchange"},
    {448043.0f, -240990.0f, 683049.0f, 1.0f, -3278.0f, 18509.0f, "1 home"},
    {238547.0f, -835513.0f, 1.0f, -3278.0f, 18509.0f, 711798.0f, "2 home"},
    {-441948.0f, 470322.0f, 842402.0f, 1.0f, -3278.0f, 18509.0f, "3 home"},
    {-1221456.0f, -449747.0f, -609073.0f, 1.0f, -3278.0f, 18509.0f, "4 home"},
    {1016254.0f, 484081.0f, 693201.0f, 1.0f, -3278.0f, 18509.0f, "5 home"},
    {500750.0f, 11545.0f, 1665883.0f, 1.0f, -3278.0f, 18509.0f, "6 home"},
    {2031420.0f, 701686.0f, -1165767.0f, 1.0f, -3278.0f, 18509.0f, "7 home"},
    {-2743877.0f, 471442.0f, 1033451.0f, 1.0f, -3278.0f, 18509.0f, "8 home"},
    {447679.0f, -232154.0f, 684642.0f, 1.0f, -3278.0f, 18509.0f, "9 home"},
    {21984.0f, -1174.0f, 360.0f, 1993407.0f, 726580.0f, -1189344.0f,
     "To base[a]"},
    {21616.0f, -1094.0f, -1725.0f, -579597.0f, 458044.0f, 814408.0f,
     "To base[b]"},
    {-44240.0f, 9610.0f, 61955.0f, 1985338.0f, 712859.0f, -1226044.0f,
     "To base[c]"},
    {484324.0f, -253682.0f, 694450.0f, 465733.0f, 2240.0f, 1682603.0f, "[d]"},
    {494836.0f, -259230.0f, 697509.0f, 1060539.0f, 458994.0f, 642806.0f, "[e]"},
    {-11808.0f, -17793.0f, 8795.0f, -1251300.0f, -473426.0f, -754360.0f,
     "To base[f]"},
    {-10402.0f, 7539.0f, -14455.0f, -303786.0f, 451522.0f, 899091.0f,
     "To base[g]"},
    {-335426.0f, 468390.0f, 626221.0f, 730472.0f, 208330.0f, -781791.0f, "[h]"},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, ""},
};

// GLOBAL: AOA_2_8_0 0x5D0288
static SDockEntry s_asDocks[] = {
    {1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, "arena1a"},
    {-151970.0f, -27649.0f, 91429.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "1-DOCK"},
    {157787.0f, -27649.0f, 97662.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "2-DOCK"},
    {908717.0f, -249149.0f, 1095148.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "3-DOCK"},
    {914464.0f, -250850.0f, 1075104.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "4-DOCK"},
    {425191.0f, 202493.0f, -670521.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "5-DOCK"},
    {443061.0f, 202264.0f, -660023.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "6-DOCK"},
    {0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, ""},
    {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "outerchange"},
    {-12945.0f, 200.0f, -10763.0f, 0.996394f, -0.002588f, -0.084811f,
     -0.084805f, 0.002436f, -0.996395f, "New Troy 1"},
    {13170.0f, -122.0f, 10469.0f, -0.996504f, 0.06727f, 0.049533f, 0.049687f,
     0.000608f, 0.998765f, "New Troy 2"},
    {480760.0f, -251890.0f, 684404.0f, -0.270022f, 0.085362f, 0.959063f,
     0.946525f, 0.206199f, 0.248139f, "Dock1"},
    {485693.0f, -253309.0f, 667893.0f, -0.016916f, 0.135629f, 0.990615f,
     0.984142f, 0.177227f, -0.007459f, "Dock2"},
    {485986.0f, -252367.0f, 666405.0f, 0.246684f, 0.207918f, 0.946529f,
     0.956861f, 0.102452f, -0.271882f, "Dock3"},
    {480715.0f, -251741.0f, 684627.0f, -0.268712f, 0.162137f, 0.949477f,
     0.951396f, 0.198657f, 0.235331f, "Dock4"},
    {698633.0f, 200580.0f, -838360.0f, 0.990399f, 0.107313f, 0.08714f,
     0.053094f, 0.286721f, -0.956542f, "Dock5"},
    {705496.0f, 203982.0f, -842051.0f, -0.459514f, -0.383847f, 0.800942f,
     0.86951f, -0.010538f, 0.493803f, "Dock6"},
    {-447564.0f, 450802.0f, 797124.0f, -0.443938f, 0.042247f, 0.895061f,
     0.895819f, -0.002138f, 0.444415f, "Dock7"},
    {-444596.0f, 450832.0f, 816619.0f, -0.459117f, 0.060673f, 0.886302f,
     0.887714f, -0.007183f, 0.46034f, "Dock8"},
    {-1255109.0f, -462407.0f, -608910.0f, 0.995245f, 0.090318f, -0.036473f,
     -0.033939f, -0.029432f, -0.99899f, "Dock9"},
    {1018529.0f, 452689.0f, 656733.0f, -0.792987f, 0.04768f, 0.60737f,
     0.608891f, 0.028355f, 0.792747f, "Dock10"},
    {1003413.0f, 453734.0f, 662954.0f, 0.608482f, 0.066803f, 0.790751f,
     0.788934f, 0.0566f, -0.611866f, "Dock11"},
    {485457.0f, 4496.0f, 1696702.0f, 0.996674f, -0.077996f, 0.023626f,
     0.026852f, 0.040568f, -0.998816f, "Dock12"},
    {2014578.0f, 689847.0f, -1176368.0f, 0.174067f, 0.199777f, -0.964256f,
     -0.982725f, 0.097751f, -0.157149f, "Dock13"},
    {2009969.0f, 690694.0f, -1179987.0f, 0.554373f, 0.211415f, -0.804969f,
     -0.830462f, 0.204211f, -0.518296f, "Dock14"},
    {-2763611.0f, 453038.0f, 1052367.0f, 0.483742f, -0.041348f, -0.874234f,
     -0.875095f, -0.006616f, -0.483906f, "Dock15"},
    {-2783804.0f, 450678.0f, 1052349.0f, 0.889755f, -0.01755f, 0.456101f,
     -0.456389f, -0.019512f, 0.889566f, "Dock16"},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, ""},
};

// GLOBAL: AOA_2_8_0 0x5D0D78
static SDockEntry s_asCubes[] = {
    {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "outerchange"},
    {1011906.0f, 487959.0f, 655120.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "Hyr-1"},
    {722281.0f, 239776.0f, -848398.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "Hyr-2"},
    {-440321.0f, 499246.0f, 806272.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "outpost-2"},
    {-1266715.0f, -461673.0f, -642376.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "outpost-3"},
    {465109.0f, 2921.0f, 1674988.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "outpost-4"},
    {1987464.0f, 702982.0f, -1196985.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "Hyr-3"},
    {-2755840.0f, 454744.0f, 1013828.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "outpost-5"},
    {2072547.0f, -536470.0f, -3169320.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "outpost-6"},
    {2002599.0f, 699227.0f, -1132263.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     "Hyr-4"},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, ""},
};

// FUNCTION: AOA_2_8_0 0x4984B0
// ??0CTerrainObjectHandler@@QAE@XZ
CTerrainObjectHandler::CTerrainObjectHandler() {
  m_pcFirst = NULL;
  m_bOffline = false;
  m_bAllowOnline = false;
  m_dwNextId = NETID_LIST;
  m_bWarpGates = false;
  m_psGroups = NULL;
  g_pcWorld->m_pcParams->GetValue("FLAGPERCENTONTEAM", &m_fFlagPercent);
  g_pcWorld->m_pcParams->GetValue("OBJECTTEAMSTARTAT", &m_lObjectTeamStart);
  m_bLoadReported = false;
}

// FUNCTION: AOA_2_8_0 0x498510
// ??1CTerrainObjectHandler@@QAE@XZ
CTerrainObjectHandler::~CTerrainObjectHandler() { Clear(); }

// FUNCTION: AOA_2_8_0 0x498520
// ?Clear@CTerrainObjectHandler@@QAEXXZ
void CTerrainObjectHandler::Clear() {
  FreeGroups();
  m_dwNextId = NETID_LIST;
  while (m_pcFirst) {
    CGameShip* pcNext = m_pcFirst->m_pcNext;
#if AOA_VERSION >= AOA_2_9_2
    g_cLog.Printf("deleting %s", m_pcFirst->m_szName);
#endif
    g_pcWorld->RemoveObject(m_pcFirst);
    SAFE_DELETE(m_pcFirst);
    m_pcFirst = pcNext;
  }
  for (int i = 0; i < g_pcWorld->m_usMaxObjects; i++)
    if (g_pcWorld->GetShip(i)->m_bTerrain)
      g_pcWorld->GetShip(i)->m_bDead = true;
}

// Whether ships may fly through the place that a dummy marks.
static inline bool IsPassable(const CGfxDummy* pcDummy) {
  return pcDummy->m_sFlags.m_bPassable;
}
// Which kind of node an item of a model is.
static inline CGfxItemBase::EType GetItemType(const CGfxItemBase* pcItem) {
  return pcItem->m_eType;
}
static inline CStr& GetItemName(CGfxDummy* pcDummy) { return pcDummy->m_cName; }
// What a dummy stands for, and which kind of turret it is.
#if AOA_VERSION >= AOA_2_9_2
#define GetDummyKind(pcDummy) (pcDummy)->GetValue(DUMMY_CATEGORY)
static inline DWORD GetVariant(CGfxDummy* pcDummy) {
  return pcDummy->GetValue(DUMMY_VARIANT);
}
#else
#define GetDummyKind(pcDummy) (pcDummy)->GetCategory()
static inline DWORD GetVariant(CGfxDummy* pcDummy) {
  return pcDummy->m_dwVariant;
}
#endif
// Cuts off the number at the end of a name.
static inline void CutNumber(CStr& rcName) {
  if (rcName.GetLength()) {
    for (int i = rcName.GetLength() - 1u; i >= 0; i--) {
      BYTE byDigit = rcName.m_pcStr[i];
      if (byDigit < '0' || byDigit > '9') {
        rcName.m_pcStr[i + 1] = '\0';
        rcName.UpdateLength();
        break;
      }
    }
  }
}

// Makes the arena's objects from the dummies in its model; pcMatrix places a
// model that stands inside another one.
// FUNCTION: AOA_2_8_0 0x498630
// ?CreateTerrainFromGfxInfo@CTerrainObjectHandler@@QAEXPAVCGfxItemBase@@PBVCMatrix@@@Z
void CTerrainObjectHandler::CreateTerrainFromGfxInfo(CGfxItemBase* pcGfx,
                                                     const CMatrix* pcMatrix) {
  if (!pcGfx) return;
  g_cLog.Printf("CTerrainObjectHandler::CreateTerrainFromGfxInfo Loading[%s]",
                pcGfx->m_cName.Str());
  // the function calls itself for models inside models; only the outermost call
  // stops and starts the repeating of packets
  bool bFirst = true;
  if (m_bLoadReported)
    bFirst = false;
  else {
    m_bLoadReported = true;
    g_pcComm->SendToggleRetryInterface(false);
  }

  CStrParser cParser;
  CStr cName((unsigned int)OBJECT_NAME_LEN);
  CStr cText((unsigned int)NAME_LEN);
  CPtrIDList<CGameShip, CGfxDummy*> cShips;
  CGfxDummyNode* pcNode;
  for (pcNode = ((CGfxObj*)pcGfx)->m_cDummies.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CGameShip* pcShip = NULL;
    CGfxDummy* pcDummy = pcNode->GetItem();
    STerrainExtraInfo sInfo;
    memset(&sInfo, 0, sizeof(sInfo));
    CMatrix* pcWorld = pcDummy->GetWorldMatrix();
    CVector vDir(pcWorld->m_vDir.x, pcWorld->m_vDir.y, pcWorld->m_vDir.z);
    CVector vRight(pcWorld->m_vRight.x, pcWorld->m_vRight.y,
                   pcWorld->m_vRight.z);
    CVector vPos = pcDummy->GetWorldPosRef();
    if (pcMatrix) {
      pcMatrix->TurnVec(&vDir);
      pcMatrix->TurnVec(&vRight);
      pcMatrix->TurnAndMove(&vPos);
    }
    sInfo.m_vPos.x = vPos.x;
    sInfo.m_vPos.y = vPos.y;
    sInfo.m_vPos.z = vPos.z;
    sInfo.m_vDir = vDir;
    sInfo.m_vRight = vRight;
    // each dummy of the model stands for an object of the arena; its name says
    // which and what it is called
    switch (GetDummyKind(pcDummy)) {
#if AOA_VERSION >= AOA_2_9_2
      case DUMMY_SHIP_OBJECT:
#endif
      case DUMMY_IGNORED_1:
      case DUMMY_IGNORED_8:
        break;
      case DUMMY_OBJECT:
        sInfo.m_iType = IsPassable(pcDummy) ? TERRAIN_PASSABLE : TERRAIN_SOLID;
        cParser.SetText(GetItemName(pcDummy).Str());
        cParser.GetWord(cName, 0u);
#if AOA_VERSION >= AOA_2_9_2
        CutNumber(cName);
#else
        if (cName.GetLength()) {
          // cut off the number at the end of the name
          for (int i = cName.GetLength() - 1u; i >= 0; i--) {
            BYTE byDigit = cName.m_pcStr[i];
            if (byDigit < '0' || byDigit > '9') {
              cName.m_pcStr[i + 1] = '\0';
              cName.UpdateLength();
              break;
            }
          }
        }
#endif
        pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, cName.GetBuffer(),
                                  &sInfo, false);
        if (pcShip) {
          if (cParser.GetWordCount() > 1u)
            pcShip->SetName(GetItemName(pcDummy).Str() + cParser.GetWordPos(1u),
                            SETNAME_TELL_VIEWS);
          else
            pcShip->SetName(GetItemName(pcDummy).GetBuffer(),
                            SETNAME_TELL_VIEWS);
          cName.MakeLower();
#if AOA_VERSION >= AOA_2_9_2
          cName.Contains("astr");
#else
          cName.Find("astr");
#endif
          CGfxObj* pcObj = pcShip->GetGfxObj();
          if ((WORD)pcObj->m_cDummies.GetCount())
            CreateTerrainFromGfxInfo(pcObj, NULL);
        } else {
          // no such object: maybe a model with dummies of its own
          CGfxItemBase* pcObj =
              (CGfxItemBase*)g_cResMgr.FindGfxObj(cName.GetBuffer());
          if (pcObj) CreateTerrainFromGfxInfo(pcObj, pcDummy->GetWorldMatrix());
        }
        break;
      case DUMMY_BUOY:
        sInfo.m_iType = TERRAIN_PASSABLE;
        pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, "Buoy", &sInfo, false);
        if (pcShip)
          pcShip->SetName(GetItemName(pcDummy).GetBuffer(), SETNAME_TELL_VIEWS);
        break;
      case DUMMY_TURRET:
        if (!PLACE_TURRETS_AND_FLAGS) break;
        sInfo.m_iType = TERRAIN_TURRET;
        switch (GetVariant(pcDummy)) {
          case 0u:
            cName.Set("TurretA");
            break;
          case 1u:
            cName.Set("hy_tur_a");
            break;
          default:
            continue;
        }
        pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, cName.GetBuffer(),
                                  &sInfo, false);
        if (pcShip)
          pcShip->SetName(GetItemName(pcDummy).GetBuffer(), SETNAME_TELL_VIEWS);
        break;
      case DUMMY_FLAG:
        if (!PLACE_TURRETS_AND_FLAGS) break;
        sInfo.m_iType = TERRAIN_FLAG;
        pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, "Flag", &sInfo, false);
        if (pcShip) {
          pcShip->SetName(GetItemName(pcDummy).GetBuffer(), SETNAME_TELL_VIEWS);
          pcShip->m_sState.m_fTargetYaw =
              (float)g_pcRandom->RandInt(FLAG_SPIN_MIN, FLAG_SPIN_MAX);
        }
        break;
      case DUMMY_WARPGATE:
        if (HasWarpGates()) {
          CGfxItemBase* pcTo =
              (CGfxItemBase*)pcDummy->GetLinkByData(ceLinkItemParent);
          if (pcTo) {
            sInfo.SetGateExit(*pcTo->GetWorldPos());
            sInfo.m_iType = TERRAIN_WARPGATE;
            pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, "WarpGate", &sInfo,
                                      false);
            cParser.SetText(GetItemName(pcDummy).Str());
            if (cParser.GetWordCount() > 1u)
              pcShip->SetName(
                  GetItemName(pcDummy).Str() + cParser.GetWordPos(1u),
                  SETNAME_TELL_VIEWS);
            else
              pcShip->SetName("RailHead", SETNAME_TELL_VIEWS);
          }
        }
        break;
      case DUMMY_CUBE:
        sInfo.m_iType = TERRAIN_SAFE_ZONE;
        sInfo.m_fSize = pcDummy->m_cBox.m_vMax.x;
        pcShip = AddTerrainObject(OBJECT_DATABASE_FILE, "Cube", &sInfo, false);
        break;
      default:
        g_cLog.Printf(
            "CTerrainObjectHandler::CreateTerrainFromGfxInfo Unhandled [%d]",
            GetDummyKind(pcDummy));
        break;
    }
    if (pcShip) cShips.Add(pcShip, false)->SetNodeID(pcDummy);
  }

  // objects whose dummies belong together belong together too
  for (pcNode = ((CGfxObj*)pcGfx)->m_cDummies.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CGfxDummy* pcDummy = pcNode->GetItem();
    CGfxItemBase* pcParent =
        (CGfxItemBase*)pcDummy->GetLinkByData(ceLinkItemParent);
    if (pcParent && GetItemType(pcParent) == CGfxItemBase::ceTypeDummy) {
      CGameShip* pcShip = cShips.FindItemByID(pcDummy);
      CGameShip* pcParentShip = cShips.FindItemByID((CGfxDummy*)pcParent);
      if (pcShip && pcParentShip) pcShip->m_pcParent = pcParentShip;
    }
  }

  if (bFirst) {
    AddArenaObjects();
    BuildGroups();
    m_bLoadReported = false;
    if (!g_pcWorld->IsServer()) g_pcComm->SendToggleRetryInterface(true);
  }
}

// Reads the terrain file that WriteOutTerrain makes: the objects and which of
// them belong together.
// FUNCTION: AOA_2_8_0 0x499030
// ?ReadInTerrain@CTerrainObjectHandler@@QAEXPBD@Z
void CTerrainObjectHandler::ReadInTerrain(const char* pcFile) {
  FILE* pFile = fopen(pcFile, "rb");
  if (!pFile) {
    g_cLog.Printf("Terrain file [%s] not found", pcFile);
    return;
  }
  g_cLog.Printf("Reading terrain file [%s]", pcFile);
  STerrainRecord sRecord;
  memset(&sRecord, 0, sizeof(sRecord));
  unsigned int uCount = 0u;
  if (fread(&uCount, sizeof(uCount), 1u, pFile) <= 0u) {
    g_cLog.Printf("PANIC ::ReadInTerrain first read failed");
    return;
  }
  // the objects
  while (uCount) {
    if (fread(&sRecord, sizeof(sRecord), 1u, pFile) <= 0u) {
      g_cLog.Printf("PANIC ::ReadInTerrain premature EOF {1}");
      return;
    }
    if (sRecord.m_dwCheck != TERRAIN_CHECK) {
      g_cLog.Printf(
          "CTerrainObjectHandler::ReadInTerrain : bad checksum, aborting load");
      fclose(pFile);
      return;
    }
    sRecord.m_sState.m_dwTime = g_pcTime->m_dwNow;
    STerrainExtraInfo sInfo;
    sInfo.m_vPos.x = sRecord.m_sState.m_vPos.x;
    sInfo.m_vPos.y = sRecord.m_sState.m_vPos.y;
    sInfo.m_vPos.z = sRecord.m_sState.m_vPos.z;
    sInfo.m_vDir.x = sRecord.m_sState.m_vDir.x;
    sInfo.m_vDir.y = sRecord.m_sState.m_vDir.y;
    sInfo.m_vDir.z = sRecord.m_sState.m_vDir.z;
    sInfo.m_vRight.x = sRecord.m_sState.m_vRight.x;
    sInfo.m_vRight.y = sRecord.m_sState.m_vRight.y;
    sInfo.m_vRight.z = sRecord.m_sState.m_vRight.z;
    // the size is stored in the place of the server's position
    sInfo.m_fSize = sRecord.m_sState.m_vTargetPos.x;
    sInfo.m_iType = sRecord.m_iType;
    sInfo.m_dwPowerupType = sRecord.m_sState.m_dwTurretStatus;
    CGameShip* pcShip = AddTerrainObject(sRecord.m_szDatabase,
                                         sRecord.m_szVessel, &sInfo, false);
    if (pcShip) {
      // an object without a name gets one from its net id
      if (strcmp(sRecord.m_szName, "---") == 0) {
        char acName[OBJECT_NAME_LEN];
        sprintf(acName, TERRAIN_OBJECT_NAME, sRecord.m_szDatabase,
                pcShip->m_dwNetId);
        pcShip->SetName(acName, SETNAME_TELL_VIEWS);
      } else
        pcShip->SetName(sRecord.m_szName, SETNAME_TELL_VIEWS);
    }
    uCount--;
  }
  // then pairs of names: which object belongs to which
  STerrainLink sLink;
  memset(&sLink, 0, sizeof(sLink));
  while (fread(&sLink, sizeof(sLink), 1u, pFile)) {
    int iLimit = g_pcWorld->m_usMaxObjects;
    for (int i = 0; i < iLimit; i++) {
      if (strcmp(g_pcWorld->GetShip(i)->m_szName, sLink.m_szChild) == 0) {
        for (int j = 0; j < g_pcWorld->m_usMaxObjects; j++) {
          if (strcmp(g_pcWorld->GetShip(j)->m_szName, sLink.m_szParent) == 0) {
            g_pcWorld->GetShip(i)->m_pcParent = g_pcWorld->GetShip(j);
            break;
          }
        }
        break;
      }
    }
  }
  fclose(pFile);
  BuildGroups();
}

// Writes one object as a record of a terrain file.
static inline void WriteObject(CGameShip* pcShip, FILE* pFile) {
  STerrainRecord sRecord;
  memset(&sRecord, 0, sizeof(sRecord));
  strcpy(sRecord.m_szDatabase, pcShip->m_cDatabaseName.Str());
  strcpy(sRecord.m_szVessel, pcShip->m_cVesselName.Str());
  strcpy(sRecord.m_szName, pcShip->m_szName);
  sRecord.m_sState = pcShip->m_sState;
  sRecord.m_iType = pcShip->m_iTerrainType;
  sRecord.m_dwDeathType = pcShip->m_dwDeathType;
  sRecord.m_dwTurnRate = pcShip->m_sState.m_sLimits.m_usMaxYawAccel;
  sRecord.m_fMaxShield = pcShip->GetMaxShield();
  sRecord.m_dwCheck = TERRAIN_CHECK;
  fwrite(&sRecord, sizeof(sRecord), 1u, pFile);
}

// FUNCTION: AOA_2_8_0 0x499490
// ?WriteOutTerrain@CTerrainObjectHandler@@QAEXPBD@Z
void CTerrainObjectHandler::WriteOutTerrain(const char* pcFile) {
  FILE* pFile = fopen(pcFile, "wb");
  if (!pFile) {
    g_cLog.Printf("[%s] could not be opened for write", pcFile);
    return;
  }
  unsigned int uCount = 0u;
  CGameShip* pcShip;
  for (pcShip = m_pcFirst; pcShip; pcShip = pcShip->m_pcNext) {
    if (pcShip->m_bDead)
      g_cLog.Printf("Skipping count (pending destruction)");
    else
      uCount++;
  }
  g_cLog.Printf("%ld entries after counting linked list", uCount);
  unsigned int i;
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++)
    if (g_pcWorld->GetShip(i)->m_bTerrain && g_pcWorld->GetShip(i)->m_bActive)
      uCount++;
  g_cLog.Printf("%ld entries after counting world list", uCount);
  fwrite(&uCount, sizeof(uCount), 1u, pFile);
  unsigned int uWritten = 0u;
  for (pcShip = m_pcFirst; pcShip; pcShip = pcShip->m_pcNext) {
    if (pcShip->m_bDead) {
      g_cLog.Printf("Skipping %s (destroying)", pcShip->m_szName);
      continue;
    }
    WriteObject(pcShip, pFile);
    uWritten++;
  }
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    if (g_pcWorld->GetShip(i)->m_bTerrain && g_pcWorld->GetShip(i)->m_bActive) {
      WriteObject(g_pcWorld->GetShip(i), pFile);
      uWritten++;
    }
  }
  if (uCount != uWritten)
    g_cLog.Printf("PANIC ::WriteOutTerrain %d != %d", uCount, uWritten);
  STerrainLink sLink;
  memset(&sLink, 0, sizeof(sLink));
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    if (g_pcWorld->GetShip(i)->m_pcParent) {
      sprintf(sLink.m_szChild, g_pcWorld->GetShip(i)->m_szName);
      sprintf(sLink.m_szParent, g_pcWorld->GetShip(i)->m_pcParent->m_szName);
      fwrite(&sLink, sizeof(sLink), 1u, pFile);
    }
  }
  fclose(pFile);
  g_cLog.Printf("Terrain written to [%s]", pcFile);
}

// Adds an object of a given kind to the arena; bSave also writes the terrain
// file. Returns NULL for zones, which are not objects, and online for what only
// the server makes.
// FUNCTION: AOA_2_8_0 0x499A50
// ?AddTerrainObject@CTerrainObjectHandler@@QAEPAVCGameShip@@PBD0PAUSTerrainExtraInfo@@_N@Z
CGameShip* CTerrainObjectHandler::AddTerrainObject(const char* pcDatabase,
                                                   const char* pcName,
                                                   STerrainExtraInfo* psInfo,
                                                   bool bSave) {
  CGameShip* pcShip;
  unsigned int uSize;
  if (!g_cResMgr.FindObjType(pcName)) return NULL;
  // Zones have no model: they are added to the list of zones and nothing is
  // returned
  switch (psInfo->m_iType) {
    case TERRAIN_SOLID:
      pcShip = Add(pcName);
      pcShip->m_dwDeathType = DEATH_NEVER;
      break;
    case TERRAIN_TURRET: {
      // Turrets and the kinds below are objects of the server. They are made
      // here only offline or for a new terrain file.
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      pcShip->m_dwDeathType = DEATH_DISABLED_TIMED;
      pcShip->m_iBlipType = BLIP_TURRET;
      pcShip->m_fMaxShield = TURRET_SHIELD;
      pcShip->SetShieldPercent(TURRET_SHIELD);
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
      pcShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
      CTurretAI* pcAI = new CTurretAI;
      if (!g_pcWorld->m_pcScripts->ObjectToAI(pcShip, NULL, pcAI, TURRET_SCRIPT,
                                              SCRIPT_FILE)) {
        delete pcAI;
        return NULL;
      }
      break;
    }
    case TERRAIN_SAFE_ZONE: {
      pcShip = Add(NULL);
      pcShip->SetTerrainType(psInfo->m_iType);
      pcShip->m_sState.m_vTargetPos.x = psInfo->m_fSize;
      g_pcWorld->m_pcParams->GetValue("SAFEZONESIZE", &uSize);
      g_pcWorld->m_pcZones->AddSafeZone(pcShip, psInfo->m_vPos.x,
                                        psInfo->m_vPos.y, psInfo->m_vPos.z,
                                        psInfo->m_fSize);
      pcShip->m_dwDeathType = DEATH_NEVER;
      if (bSave) WriteOutTerrain(TERRAIN_SAVE_FILE);
      return NULL;
    }
    case TERRAIN_PASSABLE:
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      pcShip->m_dwDeathType = DEATH_NEVER;
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_NEUTRAL;
      pcShip->m_iOtherTeamSlot = DISPSLOT_NEUTRAL;
      break;
    case TERRAIN_RADIATION_ZONE:
      pcShip = Add(NULL);
      pcShip->m_sState.m_vTargetPos.x = psInfo->m_fSize;
      g_pcWorld->m_pcZones->AddRadiationZone(pcShip, psInfo->m_vPos.x,
                                             psInfo->m_vPos.y, psInfo->m_vPos.z,
                                             psInfo->m_fSize);
      pcShip->m_dwDeathType = DEATH_NEVER;
      if (bSave) WriteOutTerrain(TERRAIN_SAVE_FILE);
      return NULL;
    case TERRAIN_HEAT_ZONE:
      pcShip = Add(NULL);
      pcShip->m_sState.m_vTargetPos.x = psInfo->m_fSize;
      g_pcWorld->m_pcZones->AddHeatZone(pcShip, psInfo->m_vPos.x,
                                        psInfo->m_vPos.y, psInfo->m_vPos.z,
                                        psInfo->m_fSize);
      pcShip->m_dwDeathType = DEATH_NEVER;
      if (bSave) WriteOutTerrain(TERRAIN_SAVE_FILE);
      return NULL;
    case TERRAIN_POWERUP_ZONE:
      pcShip = Add(NULL);
      pcShip->m_sState.SetPos(psInfo->m_vPos.x, psInfo->m_vPos.y,
                              psInfo->m_vPos.z);
      pcShip->m_sState.SetDirRight(psInfo->m_vDir.x, psInfo->m_vDir.y,
                                   psInfo->m_vDir.z, psInfo->m_vRight.x,
                                   psInfo->m_vRight.y, psInfo->m_vRight.z);
      g_pcFlightEngine->UpdateAxes(&pcShip->m_sState);
      g_pcFlightEngine->UpdateTargetAxes(&pcShip->m_sState);
      pcShip->m_sState.m_vTargetPos.x = psInfo->m_fSize;
      pcShip->m_sState.m_dwTurretStatus = psInfo->m_dwPowerupType;
      pcShip->SetTerrainType(psInfo->m_iType);
      pcShip->m_bFollowsTeam = false;
      g_pcWorld->m_pcZones->AddPowerupZone(
          pcShip, psInfo->m_vPos.x, psInfo->m_vPos.y, psInfo->m_vPos.z,
          psInfo->m_fSize, (char)psInfo->m_dwPowerupType, psInfo->m_fDensity);
      return NULL;
    case TERRAIN_WARPGATE:
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      if (!pcShip) {
        g_cLog.Printf("WARNING ::AddTerrainObject 0");
        return NULL;
      }
      pcShip->m_dwDeathType = DEATH_NEVER;
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_NEUTRAL;
      pcShip->m_iOtherTeamSlot = DISPSLOT_NEUTRAL;
      pcShip->m_bFollowsTeam = false;
      break;
    case TERRAIN_FLAG:
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      if (!pcShip) {
        g_cLog.Printf("WARNING ::AddTerrainObject 1");
        return NULL;
      }
      pcShip->m_dwDeathType = DEATH_NEVER;
      pcShip->m_iBlipType = BLIP_FLAG;
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
      pcShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
      break;
    case TERRAIN_DOCK:
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      if (!pcShip) {
        g_cLog.Printf("WARNING ::AddTerrainObject 2");
        return NULL;
      }
      pcShip->m_dwDeathType = DEATH_NEVER;
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
      pcShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
      break;
    case TERRAIN_CUBE:
      if (!m_bOffline && !bSave && !m_bAllowOnline) return NULL;
      pcShip =
          g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
      if (!pcShip) {
        g_cLog.Printf("WARNING ::AddTerrainObject 3");
        return NULL;
      }
      pcShip->m_dwDeathType = DEATH_NEVER;
      g_pcWorld->SetObjectToNumberTeam(pcShip, m_lObjectTeamStart);
      pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
      pcShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
      break;
    default:
      g_cLog.Printf("WARNING ::AddTerrainObject unknown type of terrain [%d]",
                    psInfo->m_iType);
      return NULL;
  }
  // what all objects have in common: place, attitude, name and model
  pcShip->m_sState.SetPos(psInfo->m_vPos.x, psInfo->m_vPos.y, psInfo->m_vPos.z);
  pcShip->m_sState.SetDirRight(psInfo->m_vDir.x, psInfo->m_vDir.y,
                               psInfo->m_vDir.z, psInfo->m_vRight.x,
                               psInfo->m_vRight.y, psInfo->m_vRight.z);
  if (psInfo->m_iType == TERRAIN_WARPGATE) {
    pcShip->m_sState.m_vTargetPos.x = psInfo->m_vGateExit.x;
    pcShip->m_sState.m_vTargetPos.y = psInfo->m_vGateExit.y;
    pcShip->m_sState.m_vTargetPos.z = psInfo->m_vGateExit.z;
  }
  g_pcFlightEngine->UpdateAxes(&pcShip->m_sState);
  g_pcFlightEngine->UpdateTargetAxes(&pcShip->m_sState);
#if AOA_VERSION < AOA_2_9_2
  pcShip->m_bTerrain = true;
#endif
  pcShip->m_bUnusedB = false;
  pcShip->SetTerrainType(psInfo->m_iType);
  pcShip->SetTerrainExtraInfo(psInfo);
  pcShip->SetAttitudeByTeam(g_pcWorld->GetSelf()->m_pcTeam);
  pcShip->Activate();
  pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
  g_pcWorld->ChangeObjectVessel(pcShip, pcName, pcDatabase);
#if AOA_VERSION >= AOA_2_8_2
  pcShip->SyncModel(1u);
#else
  pcShip->SyncModel(0u);
#endif
  g_pcWorld->UpdateWarnings(1);
  if (bSave) WriteOutTerrain(TERRAIN_SAVE_FILE);
#if AOA_VERSION >= AOA_2_9_2
  g_pcWorld->SetObjectToRedTeam(pcShip);
#endif
  return pcShip;
}

// FUNCTION: AOA_2_8_0 0x49A100
// ?AddObjectAt@CTerrainObjectHandler@@QAEPAVCGameShip@@PBD0PAUSShipState@@H_N@Z
CGameShip* CTerrainObjectHandler::AddObjectAt(const char* pcDatabase,
                                              const char* pcName,
                                              SShipState* psState, int iType,
                                              bool bSave) {
  STerrainExtraInfo sInfo;
  sInfo.m_vPos.x = psState->m_vPos.x;
  sInfo.m_vPos.y = psState->m_vPos.y;
  sInfo.m_vPos.z = psState->m_vPos.z;
  sInfo.m_vDir.x = psState->m_vDir.x;
  sInfo.m_vDir.y = psState->m_vDir.y;
  sInfo.m_vDir.z = psState->m_vDir.z;
  sInfo.m_vRight.x = psState->m_vRight.x;
  sInfo.m_vRight.y = psState->m_vRight.y;
  sInfo.m_vRight.z = psState->m_vRight.z;
  sInfo.m_fSize = psState->m_vTargetPos.x;
  sInfo.m_iType = iType;
  sInfo.m_dwPowerupType = psState->m_dwTurretStatus;
  return AddTerrainObject(pcDatabase, pcName, &sInfo, bSave);
}

// FUNCTION: AOA_2_8_0 0x49A1A0
// ?Destroy@CTerrainObjectHandler@@QAEXPAUSShipState@@@Z
void CTerrainObjectHandler::Destroy(SShipState* psState) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    pcShip->m_bDead = true;
    g_cLog.Printf("[%s] set for destruction", pcShip->m_szName);
  } else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x49A1F0
// ?Align@CTerrainObjectHandler@@QAEXPAUSShipState@@@Z
void CTerrainObjectHandler::Align(SShipState* psState) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    g_cLog.Printf("%s Terrain Aligned", pcShip->m_szName);
    pcShip->m_sState = *psState;
  } else
    g_cLog.Printf("No terrain selected");
}

// Gives the turrets and docks of each group to the team that holds its flags
// and tells the players about it.
// FUNCTION: AOA_2_8_0 0x49A250
// ?UpdateTurretGroups@CTerrainObjectHandler@@QAEXXZ
void CTerrainObjectHandler::UpdateTurretGroups() {
  CTeam* pcTeam = NULL;
  bool bAnnounce = true;
  for (STerrainGroup* psGroup = m_psGroups; psGroup;
       psGroup = psGroup->m_psNext) {
    // A team that holds enough of the group's flags owns its turrets
    STerrainChild* psChild;
    for (psChild = psGroup->m_psChildren; psChild;
         psChild = psChild->m_psNext) {
      if (psChild->m_pcShip->m_iTerrainType == TERRAIN_FLAG) {
        pcTeam = psChild->m_pcShip->m_pcTeam;
        if (psGroup->m_fFlags == 1.0f) {
          psGroup->m_bNowActive = true;
          psGroup->m_bActive = false;
          if (psGroup->m_pcTeam == pcTeam) bAnnounce = false;
          psGroup->m_pcTeam = pcTeam;
          break;
        }
        float fCount = 0.0f;
        for (STerrainChild* psOther = psChild; psOther;
             psOther = psOther->m_psNext)
          if (psOther->m_pcShip->m_iTerrainType == TERRAIN_FLAG &&
              psOther->m_pcShip->m_pcTeam == pcTeam)
            fCount += 1.0f;
        psGroup->m_bNowActive = false;
        if (psGroup->m_fFlags != 0.0f &&
            fCount / psGroup->m_fFlags >= m_fFlagPercent) {
          psGroup->m_bNowActive = true;
          psGroup->m_pcTeam = pcTeam;
          break;
        }
      }
    }
    // on a change tell every player which turrets and docks work now
    if (psGroup->m_bNowActive != psGroup->m_bActive) {
      char acText[TEXT_LEN];
      DWORD adwTurrets[GROUP_TURRETS];
      int iTurrets;
      psGroup->m_bActive = psGroup->m_bNowActive;
      for (iTurrets = 0; iTurrets < GROUP_TURRETS; iTurrets++)
        adwTurrets[iTurrets] = 0u;
      iTurrets = 0;
      for (psChild = psGroup->m_psChildren; psChild;
           psChild = psChild->m_psNext)
        if (psChild->m_pcShip->m_iTerrainType == TERRAIN_TURRET ||
            psChild->m_pcShip->m_iTerrainType == TERRAIN_DOCK)
          adwTurrets[iTurrets++] = psChild->m_pcShip->m_dwNetId;
      if (psGroup->m_bNowActive) {
        if (pcTeam) {
          sprintf(acText, "%s Turrets have become active for team %s",
                  psGroup->m_pcParent->m_szName, pcTeam->m_szName);
          if (bAnnounce) {
            g_pcWorld->WriteArenaMessage(acText);
            g_cLog.Printf(acText);
          }
          for (int i = 1; i <= g_pcWorld->m_ucMaxPlayers; i++) {
            if (bAnnounce) g_pcComm->AttentionMessage(acText, i);
            g_pcComm->SendTurretStatus(i, adwTurrets, true, pcTeam);
          }
        }
      } else if (pcTeam) {
        sprintf(acText, "%s Turrets have become inactive",
                psGroup->m_pcParent->m_szName);
        if (bAnnounce) {
          g_pcWorld->WriteArenaMessage(acText);
          g_cLog.Printf(acText);
        }
        for (int i = 1; i <= g_pcWorld->m_ucMaxPlayers; i++) {
          g_pcComm->SendTurretStatus(i, adwTurrets, false, pcTeam);
          if (bAnnounce) g_pcComm->AttentionMessage(acText, i);
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x49A4D0
// ?SetTurnRate@CTerrainObjectHandler@@QAEXPAUSShipState@@H@Z
void CTerrainObjectHandler::SetTurnRate(SShipState* psState, int iRate) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    g_cLog.Printf("[%s] set turnrate to [%d]", pcShip->m_szName, iRate);
    pcShip->m_sState.m_sLimits.m_usMaxYawAccel = iRate;
    pcShip->m_sState.m_sLimits.m_usMaxRollAccel = iRate;
    pcShip->m_sState.m_sLimits.m_usMaxPitchAccel = iRate;
    // the top rate is one and a half times the acceleration
    pcShip->m_sState.m_sLimits.m_usMaxYawRate = iRate * 3 / 2;
    pcShip->m_sState.m_sLimits.m_usMaxRollRate = iRate * 3 / 2;
    pcShip->m_sState.m_sLimits.m_usMaxPitchRate = iRate * 3 / 2;
  } else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x49A550
// ?SetName@CTerrainObjectHandler@@QAEXPAUSShipState@@PBD@Z
void CTerrainObjectHandler::SetName(SShipState* psState, const char* pcName) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
    g_cLog.Printf("setting name to [%s]", pcShip->m_szName);
  } else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x49A5B0
// ?SetDamage@CTerrainObjectHandler@@QAEXPAUSShipState@@K@Z
void CTerrainObjectHandler::SetDamage(SShipState* psState, DWORD dwDamage) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    float fDamage = (float)dwDamage;
    pcShip->SetShieldPercent(fDamage);
    pcShip->m_fMaxShield = fDamage;
    g_cLog.Printf("setting damage to [%.2f]", pcShip->GetShield());
  } else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x49A630
// ?SetDeathType@CTerrainObjectHandler@@QAEXPAUSShipState@@H@Z
void CTerrainObjectHandler::SetDeathType(SShipState* psState, int iType) {
  CGameShip* pcShip = FindTerrain(psState);
  if (pcShip) {
    if (iType < DEATH_TYPES) {
      pcShip->m_dwDeathType = iType;
      g_cLog.Printf("setting death type to [%.2f]", iType);
    } else
      g_cLog.Printf("Bad Death Type [%d]", iType);
  } else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x49A690
// ?SetKineticsByPacket@CTerrainObjectHandler@@QAEXPBE@Z
void CTerrainObjectHandler::SetKineticsByPacket(const BYTE* pbMsg) {
  g_cLog.Printf("CTerrainObjectHandler::SetKineticsByPacket");
  STerrainKinetics* psData = (STerrainKinetics*)pbMsg;
  for (int i = 0; psData[i].m_dwNetId && i < LINKED_OBJECTS_MAX; i++) {
    for (CGameShip* pcShip = m_pcFirst; pcShip; pcShip = pcShip->m_pcNext) {
      if (pcShip->m_dwNetId == psData[i].m_dwNetId) {
        SShipState* psState = &pcShip->m_sState;
        psState->SetPos(psData[i].m_vPos.x, psData[i].m_vPos.y,
                        psData[i].m_vPos.z);
        psState->SetSteadyTurn(psData[i].m_fTargetRoll,
                               psData[i].m_fTargetPitch,
                               psData[i].m_fTargetYaw);
        psState->SetDirRight(psData[i].m_vDir.x, psData[i].m_vDir.y,
                             psData[i].m_vDir.z, psData[i].m_vRight.x,
                             psData[i].m_vRight.y, psData[i].m_vRight.z);
        g_pcFlightEngine->UpdateAxes(psState);
        g_pcFlightEngine->UpdateTargetAxes(psState);
        break;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x49A7C0
// ?BuildGroups@CTerrainObjectHandler@@QAEXXZ
void CTerrainObjectHandler::BuildGroups() {
  FreeGroups();
  for (WORD i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_pcParent) {
      while (pcShip->m_pcParent->m_pcParent)
        pcShip->m_pcParent = pcShip->m_pcParent->m_pcParent;
      STerrainGroup* psGroup;
      for (psGroup = m_psGroups; psGroup; psGroup = psGroup->m_psNext)
        if (psGroup->m_pcParent == pcShip->m_pcParent) break;
      if (!psGroup) {
        psGroup = new STerrainGroup;
        psGroup->m_pcParent = pcShip->m_pcParent;
        psGroup->m_psNext = m_psGroups;
        m_psGroups = psGroup;
      }
      STerrainChild* psChild = new STerrainChild;
      psChild->m_pcShip = pcShip;
      psChild->m_psNext = psGroup->m_psChildren;
      psGroup->m_psChildren = psChild;
    }
  }
  for (STerrainGroup* psGroup = m_psGroups; psGroup;
       psGroup = psGroup->m_psNext) {
    STerrainChild* psChild;
    for (psChild = psGroup->m_psChildren; psChild;
         psChild = psChild->m_psNext) {
      if (psChild->m_pcShip->m_iTerrainType == TERRAIN_FLAG)
        psGroup->m_fFlags += 1.0f;
      else
        g_pcWorld->SetObjectToBotTeam(psChild->m_pcShip);
    }
    for (psChild = psGroup->m_psChildren; psChild; psChild = psChild->m_psNext)
      if (psChild->m_pcShip->m_iTerrainType == TERRAIN_FLAG)
        g_pcWorld->SetObjectToBotTeam(psChild->m_pcShip);
  }
}

// FUNCTION: AOA_2_8_0 0x49A990
// ?GetLast@CTerrainObjectHandler@@QAEPAVCGameShip@@XZ
CGameShip* CTerrainObjectHandler::GetLast() {
  CGameShip* pcLast = NULL;
  for (CGameShip* pcShip = m_pcFirst; pcShip; pcShip = pcShip->m_pcNext)
    pcLast = pcShip;
  return pcLast;
}

// FUNCTION: AOA_2_8_0 0x49A9B0
// ?Add@CTerrainObjectHandler@@QAEPAVCGameShip@@PBD@Z
CGameShip* CTerrainObjectHandler::Add(const char* pcName) {
  CGameShip* pcShip = new CGameShip;
  if (pcName) pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
  pcShip->Reset();
  pcShip->m_bLogHits = false;
#if AOA_VERSION < AOA_2_9_2
  pcShip->m_bTerrain = true;
#endif
  pcShip->SetTerrainType(TERRAIN_SOLID);
  pcShip->m_pcNext = m_pcFirst;
  m_pcFirst = pcShip;
  pcShip->m_pcUnused = NULL;
  pcShip->m_dwNetId = NewId();
#line LINE_IN(1755, 1755, 1753)
  AOA_ASSERT(g_pcWorld);
  g_pcWorld->OnObjectCreated(pcShip);
  return pcShip;
}

// Whether psState is in the box around pcShip.
static inline bool IsInBox(CGameShip* pcShip, SShipState* psState) {
  return pcShip->GetGfxObj()->m_cBox.Contains(
      pcShip->m_sState.m_vPos.x - psState->m_vPos.x,
      pcShip->m_sState.m_vPos.y - psState->m_vPos.y,
      pcShip->m_sState.m_vPos.z - psState->m_vPos.z);
}

// FUNCTION: AOA_2_8_0 0x49AAA0
// ?FindTerrain@CTerrainObjectHandler@@QAEPAVCGameShip@@PAUSShipState@@@Z
CGameShip* CTerrainObjectHandler::FindTerrain(SShipState* psState) {
  for (CGameShip* pcShip = m_pcFirst; pcShip; pcShip = pcShip->m_pcNext)
    if (pcShip->m_pcGfxObj && IsInBox(pcShip, psState)) return pcShip;
  for (int i = 0; i < g_pcWorld->m_usMaxObjects; i++) {
    pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_bTerrain && IsInBox(pcShip, psState)) return pcShip;
  }
  SZone* psZone;
  for (psZone = g_pcWorld->m_pcZones->m_psSafe; psZone;
       psZone = psZone->m_psNext)
    if (psZone->m_pcBox->Contains(psState->m_vPos.x, psState->m_vPos.y,
                                  psState->m_vPos.z))
      return psZone->m_pcObj;
  for (psZone = g_pcWorld->m_pcZones->m_psHeat; psZone;
       psZone = psZone->m_psNext)
    if (psZone->m_pcBox->Contains(psState->m_vPos.x, psState->m_vPos.y,
                                  psState->m_vPos.z))
      return psZone->m_pcObj;
  for (psZone = g_pcWorld->m_pcZones->m_psRadiation; psZone;
       psZone = psZone->m_psNext)
    if (psZone->m_pcBox->Contains(psState->m_vPos.x, psState->m_vPos.y,
                                  psState->m_vPos.z))
      return psZone->m_pcObj;
  return NULL;
}

// Adds the gates, docks and cubes that stand in tables here and not in the
// model of the arena.
// FUNCTION: AOA_2_8_0 0x49AC30
// ?AddArenaObjects@CTerrainObjectHandler@@QAEXXZ
void CTerrainObjectHandler::AddArenaObjects() {
  STerrainExtraInfo sInfo;
  sInfo.m_vDir.x = 1.0f;
  sInfo.m_vDir.y = 0.0f;
  sInfo.m_vDir.z = 0.0f;
  sInfo.m_vRight.x = 0.0f;
  sInfo.m_vRight.y = 0.0f;
  sInfo.m_vRight.z = 1.0f;
  sInfo.m_iType = TERRAIN_WARPGATE;
  // In each table a line with the arena's name stands in front of its objects,
  // a line of zeros behind them
  int i;
  for (i = 0; s_asGates[i].m_fY != 0.0f; i++) {
    if (g_pcWorld->m_cTerrain.Compare(s_asGates[i].m_szName, true)) {
      for (i++; s_asGates[i].m_fX != 0.0f; i++) {
        sInfo.m_vPos.x = s_asGates[i].m_fX;
        sInfo.m_vPos.y = s_asGates[i].m_fY;
        sInfo.m_vPos.z = s_asGates[i].m_fZ;
        sInfo.m_vGateExit.x = s_asGates[i].m_fToX;
        sInfo.m_vGateExit.y = s_asGates[i].m_fToY;
        sInfo.m_vGateExit.z = s_asGates[i].m_fToZ;
        CGameShip* pcShip =
            AddTerrainObject(OBJECT_DATABASE_FILE, "WarpGate", &sInfo, false);
        pcShip->SetName(s_asGates[i].m_szName, SETNAME_TELL_VIEWS);
      }
      break;
    }
  }
  sInfo.m_iType = TERRAIN_DOCK;
  for (i = 0; s_asDocks[i].m_fY != 0.0f; i++) {
    if (g_pcWorld->m_cTerrain.Compare(s_asDocks[i].m_szName, true)) {
      for (i++; s_asDocks[i].m_fX != 0.0f; i++) {
        sInfo.m_vPos.x = s_asDocks[i].m_fX;
        sInfo.m_vPos.y = s_asDocks[i].m_fY;
        sInfo.m_vPos.z = s_asDocks[i].m_fZ;
        sInfo.m_vDir.x = s_asDocks[i].m_fDirX;
        sInfo.m_vDir.y = s_asDocks[i].m_fDirY;
        sInfo.m_vDir.z = s_asDocks[i].m_fDirZ;
        sInfo.m_vRight.x = s_asDocks[i].m_fDirX;
        sInfo.m_vRight.y = s_asDocks[i].m_fDirY;
        sInfo.m_vRight.z = s_asDocks[i].m_fDirZ;
        CGameShip* pcShip =
            AddTerrainObject(OBJECT_DATABASE_FILE, "Dock01", &sInfo, false);
        pcShip->SetName(s_asDocks[i].m_szName, SETNAME_TELL_VIEWS);
      }
    }
  }
  sInfo.m_iType = TERRAIN_CUBE;
  for (i = 0; s_asCubes[i].m_fY != 0.0f; i++) {
    if (g_pcWorld->m_cTerrain.Compare(s_asCubes[i].m_szName, true)) {
      for (i++; s_asCubes[i].m_fX != 0.0f; i++) {
        sInfo.m_vPos.x = s_asCubes[i].m_fX;
        sInfo.m_vPos.y = s_asCubes[i].m_fY;
        sInfo.m_vPos.z = s_asCubes[i].m_fZ;
        sInfo.m_vDir.x = s_asCubes[i].m_fDirX;
        sInfo.m_vDir.y = s_asCubes[i].m_fDirY;
        sInfo.m_vDir.z = s_asCubes[i].m_fDirZ;
        sInfo.m_vRight.x = s_asCubes[i].m_fDirX;
        sInfo.m_vRight.y = s_asCubes[i].m_fDirY;
        sInfo.m_vRight.z = s_asCubes[i].m_fDirZ;
        CGameShip* pcShip =
            AddTerrainObject(OBJECT_DATABASE_FILE, "Cube", &sInfo, false);
        pcShip->SetName(s_asCubes[i].m_szName, SETNAME_TELL_VIEWS);
      }
    }
  }
}

// The nodes of CreateTerrainFromGfxInfo's list of ships.
// TEMPLATE: AOA_2_8_0 0x49AF60
// ??0?$CPtrIDNode@VCGameShip@@PAVCGfxDummy@@@@QAE@PAV?$CPtrDList@V?$CPtrIDNode@VCGameShip@@PAVCGfxDummy@@@@@@PAVCGameShip@@PBQAVCGfxDummy@@@Z
// SYNTHETIC: AOA_2_8_0 0x49B010
// ??_G?$CPtrIDNode@VCGameShip@@PAVCGfxDummy@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59D39C
// class CPtrIDNode<CGameShip, class CGfxDummy *>

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4967C0
// ??0CStr@@QAE@PBD@Z
// TEMPLATE: AOA_2_9_2 0x4988F0
// ?find@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE?AViterator@12@ABVCStr@@@Z

#if AOA_VERSION >= AOA_2_9_2
DWORD g_dwUnused14;  // nothing in the exe refers to it
#endif
