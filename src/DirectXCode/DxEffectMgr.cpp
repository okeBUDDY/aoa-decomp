// The manager of the .sfx effects (DirectXCode, 0x527340-0x52A5EF; no assert
// names the file, which lies between DxEditBox.cpp and DxFVF.cpp).
#include <d3d.h>
#include <math.h>
#include "AoA_Notify.hpp"
#include "DxSmokeEmitter.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#if AOA_VERSION >= AOA_2_9_2
#define DEFAULT_EFFECT_SCALE 1.0f
#define SORT_STEPS 100.0f  // of the emitters' distances, in one unit
#define FILE_NAME_ROOM 128u
#else
#define DEFAULT_EFFECT_SCALE 10.0f
#endif
#define FILES_STEP 100u  // how the lists grow

// GLOBAL: AOA_2_8_0 0x607818
CGfxSfxMgr* CGfxSfxMgr::s_pcLast;
// GLOBAL: AOA_2_8_0 0x5DD8C8
unsigned int CGfxSfxMgr::s_uNextGroup = 1u;
#if AOA_VERSION >= AOA_2_9_2
int g_iUpAxis = 0;                              // for new smoke emitters
static unsigned int s_uUnusedNextEmitter = 1u;  // nothing uses it any more
#else
// GLOBAL: AOA_2_8_0 0x5DD8CC
unsigned int CGfxSfxMgr::s_uNextEmitter = 1u;
#endif

// A random number from 0 to 1. Nothing calls it and the linker dropped it from
// 2.8.0 on; build 2.7.1 has it at 0x5A7090.
float GetRandomPart() { return rand() * (1.0f / RAND_MAX); }

#if AOA_VERSION >= AOA_2_9_2
// The list of the emitters' free places copies with memcpy from the start.
inline CVarArray<CIndexList<CDxSmokeEmitter>::SFree>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}
#endif

// FUNCTION: AOA_2_8_0 0x527340
// ??0CGfxSfxMgr@@QAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CGfxSfxMgr::CGfxSfxMgr() : m_cEmitters(true) {
  srand(GetTickCount());
  m_bUnsorted = true;
  m_vViewer.Set(0.0f, 0.0f, 0.0f);
  m_fFade = 1.0f;
  m_bUnused = true;
  m_bThermal = false;
  m_pcCurGroup = NULL;
  m_fScale = DEFAULT_EFFECT_SCALE;
  s_pcLast = this;
  m_cFiles.SetGrowBy(FILES_STEP);
  m_cUnusedFiles.SetGrowBy(FILES_STEP);
}
#else
CGfxSfxMgr::CGfxSfxMgr() {
  srand(GetTickCount());
  m_fFade = 1.0f;
  m_bUnused = true;
  m_bThermal = false;
  m_pcCurEmitter = NULL;
  m_pcCurGroup = NULL;
  m_fScale = DEFAULT_EFFECT_SCALE;
  m_iUpAxis = FX_UP_AXIS_Y;
  s_pcLast = this;
  m_cFiles.SetGrowBy(FILES_STEP);
  m_cUnusedFiles.SetGrowBy(FILES_STEP);
}
#endif

// FUNCTION: AOA_2_8_0 0x527430
// ?MoveSphere@CFxSphereHdlr@@UAEXKKMMM@Z

// FUNCTION: AOA_2_8_0 0x527440
// ??1CGfxSfxMgr@@QAE@XZ
CGfxSfxMgr::~CGfxSfxMgr() {}

// FUNCTION: AOA_2_8_0 0x527740
// ?AddEmitter@CGfxSfxMgr@@QAEPAVCDxSmokeEmitter@@I@Z
#if AOA_VERSION >= AOA_2_9_2
CDxSmokeEmitter* CGfxSfxMgr::AddEmitter(unsigned int uGroup) {
  unsigned int uId = 0u;
  CDxSmokeEmitter* pcEmitter = m_cEmitters.AddNew(&uId);
  pcEmitter->SetId(uId);
  m_cOrder.SetKey(0u, uId);
  m_bUnsorted = true;
  CStr cName;
  cName.Format("Emitter-%d", pcEmitter->GetId());
  pcEmitter->SetName(cName);
  pcEmitter->SetMgr(this);
  if (uGroup) {
    CGfxSfx* pcGroup = Find(NULL, uGroup);
    if (!pcGroup) {
      cName.Format("Group-%d", uGroup);
      pcGroup = AddGroup(cName, uGroup);
    }
    if (pcGroup) pcGroup->AddEmitter(pcEmitter);
  }
  pcEmitter->Restart();
  return pcEmitter;
}
#else
CDxSmokeEmitter* CGfxSfxMgr::AddEmitter(unsigned int uGroup) {
  CDxSmokeEmitter* pcEmitter =
      m_cEmitters.Add(new CDxSmokeEmitter(m_iUpAxis), true)->GetItem();
  pcEmitter->SetId(s_uNextEmitter++);
  CStr cName;
  cName.Format("Emitter-%d", pcEmitter->GetId());
  pcEmitter->SetName(cName);
  pcEmitter->SetMgr(this);
  if (uGroup) {
    CGfxSfx* pcGroup = FindGroup(uGroup);
    if (!pcGroup) {
      cName.Format("Group-%d", uGroup);
      pcGroup = AddGroup(cName, uGroup);
    }
    if (pcGroup) pcGroup->AddEmitter(pcEmitter);
  }
  pcEmitter->Restart();
  return pcEmitter;
}
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56A590
// ?RemoveEmitter@CGfxSfxMgr@@QAEXI@Z
void CGfxSfxMgr::RemoveEmitter(unsigned int uId) {
  if (uId && m_cEmitters.IsUsed(uId)) {
    unsigned int uGroup = m_cEmitters[uId]->m_uGroup;
    CGfxSfx* pcGroup = Find(NULL, uGroup);
    if (pcGroup) pcGroup->RemoveEmitter(uId, false);
    m_cOrder.RemoveItem(uId);
    m_cEmitters.Release(uId);
    m_bUnsorted = true;
  }
}

// FUNCTION: AOA_2_9_2 0x56A620
// ?AddGroup@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDI@Z
CGfxSfx* CGfxSfxMgr::AddGroup(const char* pcName, unsigned int uId) {
  CGfxSfx* pcGroup = m_cGroups.AddItem();
  pcGroup->SetName(pcName);
  pcGroup->SetId(uId ? uId : s_uNextGroup++);
  pcGroup->SetMgr(this);
  return pcGroup;
}
#else
// FUNCTION: AOA_2_8_0 0x5279A0
// ?RemoveEmitter@CGfxSfxMgr@@QAEXPBDI@Z
void CGfxSfxMgr::RemoveEmitter(const char* pcName, unsigned int uId) {
  CPtrDNode<CDxSmokeEmitter>* pcNode = NULL;
  if (pcName)
    pcNode = FindEmitterNode(pcName);
  else if (uId)
    pcNode = FindEmitterNode(uId);
  if (pcNode) delete pcNode;
}
#endif

// FUNCTION: AOA_2_8_0 0x527A10
// ?Find@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDI@Z
CGfxSfx* CGfxSfxMgr::Find(const char* pcName, unsigned int uId) {
  for (CLinkIDNode<CGfxSfx, unsigned int>* pcNode = m_cGroups.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGfxSfx* pcGroup = pcNode->m_pcItem;
    if (pcName) {
      if (pcGroup->m_cName.Compare(pcName, false)) return pcNode->m_pcItem;
    } else if (pcGroup->m_uId == uId)
      return pcNode->m_pcItem;
  }
  return NULL;
}

// loads the picture of a puff while the graphics run
static inline void LoadSmokeImage(const char* pcFile) {
#if AOA_VERSION >= AOA_2_9_2
  CDx7Api* pcGfx = g_pcGfx;
  if (pcGfx && pcGfx->m_bActive) {
    CDxImageMgr* pcMgr = pcGfx->m_pcImageMgr;
    pcMgr->Load(pcFile, false, false, false);
  }
#else
  if (g_pcGfx && g_pcGfx->m_bActive)
    g_pcGfx->m_pcImageMgr->Load(pcFile, false, false, false);
#endif
}

// the contents of an open data file
static inline CDataStream* GetData(CDataFile& rcFile) {
  return &rcFile.m_cData;
}
#if AOA_VERSION < AOA_2_9_2
// empties the record for a search through a folder
static inline void ClearFindData(WIN32_FIND_DATA& rsFind) {
  memset(&rsFind, 0, sizeof(rsFind));
}

// a new entry with a name; its index goes to *puIndex
static inline SFxFile* AddFile(CGfxSfxMgr* pcMgr, const char* pcName,
                               unsigned int* puIndex) {
  *puIndex = pcMgr->m_cFiles.Add(1u, NULL);
  SFxFile* psFile = &pcMgr->m_cFiles[*puIndex];
  psFile->m_cName = pcName;
  return psFile;
}

// drops a smoke file from the list
static inline void RemoveFile(CGfxSfxMgr* pcMgr, unsigned int uIndex) {
  pcMgr->m_cFiles.Remove(uIndex, uIndex);
}

// reads an entry of the archive; false if it is empty
static inline bool ReadEntry(CDataHandler& rcArchive, SDataEntry* psEntry,
                             unsigned int* puSize, char** ppcData) {
  char* pcData = rcArchive.GetEntry(psEntry->m_acName, puSize);
  *ppcData = pcData;
  if (pcData == NULL) return false;
  return true;
}
#endif

// Reads every effect in the archive pcFile.
// FUNCTION: AOA_2_8_0 0x527A60
// ?LoadArchive@CGfxSfxMgr@@QAE_NPBD@Z
bool CGfxSfxMgr::LoadArchive(const char* pcFile) {
  CDataHandler cArchive;
  if (!cArchive.ReadIn(pcFile, false)) return false;
  const WORD& rwEntries = cArchive.m_wEntries;
  unsigned int uNum = rwEntries;
  for (unsigned int i = 0u; i < uNum; i++) {
    SDataEntry sEntry;
    if (cArchive.GetEntryInfo(i, &sEntry)) {
      unsigned int uSize;
#if AOA_VERSION >= AOA_2_9_2
      char* pcData = cArchive.GetEntry(sEntry.m_acName, &uSize);
      if (pcData) {
#else
      char* pcData;
      if (ReadEntry(cArchive, &sEntry, &uSize, &pcData)) {
#endif
        CDataStream cData;
        cData.Attach(pcData, uSize);
        unsigned int uIndex;
#if AOA_VERSION >= AOA_2_9_2
        SFxFile* psFile = FindFile(sEntry.m_acName, &uIndex);
#else
        unsigned int* puIndex = &uIndex;
        SFxFile* psFile = FindFile(sEntry.m_acName, puIndex);
#endif
        if (!psFile) {
          uIndex = m_cFiles.Add(1u, NULL);
          psFile = &m_cFiles[uIndex];
          psFile->m_cName = sEntry.m_acName;
        }
        if (!Load(psFile, &cData, false)) m_cFiles.Remove(uIndex, uIndex);
      }
    }
  }
  CStr cDir;
  {
    CStr cFile(pcFile);
    SplitPath(cFile, &cDir, NULL);
  }
  cDir += "fx\\";
#if AOA_VERSION >= AOA_2_9_2
  return LoadDir(cDir) > 0u;
#else
  return LoadDir(cDir);
#endif
}

// reads a file of a folder; false if there is nothing in it
static inline bool LoadFxFile(CDataFile& rcFile, const CStr& rcDir,
                              const CStr& rcName) {
  rcFile.Load(rcDir + rcName.m_pcStr, FILE_READ | FILE_BINARY);
  return rcFile.IsLoaded();
}

// whether a search found a folder other than "." and ".."
static inline bool IsSubDir(const WIN32_FIND_DATA& rsFind, const CStr& rcName) {
  return (rsFind.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
         rcName.GetLength() && rcName.Str()[0] != '.';
}

// FUNCTION: AOA_2_8_0 0x527E20
// ?LoadDir@CGfxSfxMgr@@QAE_NPBD@Z
#if AOA_VERSION >= AOA_2_9_2
// whether a folder's name has its last slash
static inline bool EndsInSlash(const CStr& rcDir) {
  const char* pcDir = rcDir.Str();
  char cLast = pcDir[rcDir.GetLength() - 1u];
  return cLast == '\\' || cLast == '/';
}

// Reads the effect files of a folder and the folders in it, and for each the
// version for the thermal view from its folder "thermal". Returns how many
// there are.
// FUNCTION: AOA_2_9_2 0x56AA80
// ?LoadDir@CGfxSfxMgr@@QAEIPBD@Z
unsigned int CGfxSfxMgr::LoadDir(const char* pcDir) {
  unsigned int uLoaded = 0u;
  LoadSmokeImage("SmokeFx3b.tga");
  CStr cDir(pcDir);
  if (cDir.GetLength() && !EndsInSlash(cDir)) cDir += '\\';
  WIN32_FIND_DATA sFind;
  memset(&sFind, 0, sizeof(sFind));
  CDataFile cFile;
  CStr cName(FILE_NAME_ROOM);
  HANDLE hFind = FindFirstFile(cDir + "*", &sFind);
  BOOL bMore = hFind != INVALID_HANDLE_VALUE;
  while (bMore) {
    cName = sFind.cFileName;
    cName.MakeLower();
    if (IsSubDir(sFind, cName)) {
      uLoaded += LoadDir(cDir + cName.m_pcStr);
    } else if (cName.Contains(".sfx")) {
      if (LoadFxFile(cFile, cDir, cName)) {
        unsigned int uIndex;
        SFxFile* psFile = FindFile(sFind.cFileName, &uIndex);
        if (!psFile) {
          uIndex = m_cFiles.Add(1u, NULL);
          psFile = &m_cFiles[uIndex];
          psFile->m_cName = cName;
        }
        if (Load(psFile, GetData(cFile), false)) {
          uLoaded++;
          cFile.Load(cDir + "thermal\\" + cName.m_pcStr,
                     FILE_READ | FILE_BINARY);
          if (cFile.IsLoaded()) Load(psFile, GetData(cFile), true);
        } else {
          m_cFiles.Remove(uIndex, uIndex);
        }
      }
    }
    bMore = FindNextFile(hFind, &sFind);
  }
  FindClose(hFind);
  return uLoaded;
}
#else
bool CGfxSfxMgr::LoadDir(const char* pcDir) {
  LoadSmokeImage("SmokeFx3b.tga");
  CStr cDir(pcDir);
  if (cDir.GetLength()) {
    char cLast = cDir.Str()[cDir.GetLength() - 1u];
    if (cLast != '\\' && cLast != '/') cDir += '\\';
  }
  WIN32_FIND_DATA sFind;
  ClearFindData(sFind);
  CDataFile cFile;
  HANDLE hFind = FindFirstFile(cDir + "*.sfx", &sFind);
  BOOL bMore = (bool)(hFind != INVALID_HANDLE_VALUE);
  while (bMore) {
    cFile.Load(cDir + sFind.cFileName, FILE_READ | FILE_BINARY);
    if (cFile.IsLoaded()) {
      unsigned int uIndex;
      SFxFile* psFile = FindFile(sFind.cFileName, &uIndex);
      if (!psFile) psFile = AddFile(this, sFind.cFileName, &uIndex);
      if (Load(psFile, GetData(cFile), false)) {
        cFile.Load(cDir + "thermal\\" + sFind.cFileName,
                   FILE_READ | FILE_BINARY);
        if (cFile.IsLoaded()) Load(psFile, GetData(cFile), true);
      } else
        RemoveFile(this, uIndex);
    }
    bMore = FindNextFile(hFind, &sFind);
  }
  FindClose(hFind);
  return true;
}
#endif

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x528160
// ??H@YA?AVCStr@@ABV0@PBD@Z
CStr operator+(const CStr& rcLeft, const char* pcRight) {
  unsigned int uLeft = rcLeft.m_uLength;
  unsigned int uRight = pcRight ? strlen(pcRight) : 0u;
  CStr cResult(uLeft + uRight + 1u, CStr::RAW_BUFFER);
  if (uLeft) memcpy(cResult.m_pcStr, rcLeft.Str(), uLeft);
  if (uRight) memcpy(cResult.m_pcStr + uLeft, pcRight, uRight + 1u);
  cResult.m_uLength = cResult.m_pcStr == NULL ? 0u : strlen(cResult.m_pcStr);
  return cResult;
}
#endif

// FUNCTION: AOA_2_8_0 0x528280
// ?Load@CGfxSfxMgr@@QAE_NPAUSFxFile@@PAVCDataStream@@_N@Z
#if AOA_VERSION >= AOA_2_9_2
bool CGfxSfxMgr::Load(SFxFile* psFile, CDataStream* pcStream, bool bThermal) {
  CGfxSfxMgr cMgr;
  psFile->m_cEmitters.Remove(-1, -1);
  unsigned int uCount = 0u;
  if (cMgr.Read(pcStream)) {
    for (CDxSmokeEmitter* pcEmitter = cMgr.m_cEmitters.GetFirst(); pcEmitter;
         pcEmitter = cMgr.m_cEmitters.GetNext(), uCount++) {
      unsigned int uNew = psFile->m_cEmitters.Add(1u, NULL);
      CDxSmokeEmitter& rcEmitter = psFile->m_cEmitters[uNew];
      rcEmitter = *pcEmitter;
      if (bThermal) rcEmitter.m_uThermal = 1u;
      float fScale = m_fScale;
      if (fScale != 1.0f) rcEmitter.Scale(fScale);
      if (IsStrEmpty(rcEmitter.m_cTexture))
        g_cLog.Printf("Cache effect(%s) emitter(%s) has no texture defined",
                      psFile->m_cName.Str(), rcEmitter.m_cName.Str());
      if (!IsStrEmpty(rcEmitter.m_cTexture)) {
        if (!g_pcGfx->m_pcImageMgr->GetTexture(0u, rcEmitter.m_cTexture.Str()))
          g_pcGfx->m_pcImageMgr->Load(rcEmitter.m_cTexture.Str(), false, false,
                                      false);
      }
    }
  }
  return uCount != 0u;
}
#else
bool CGfxSfxMgr::Load(SFxFile* psFile, CDataStream* pcStream, bool bThermal) {
  CGfxSfxMgr cMgr;
  psFile->m_cEmitters.Remove(-1, -1);
  unsigned int uCount = 0u;
  if (cMgr.Read(pcStream)) {
    uCount = cMgr.m_cEmitters.GetCount();
    if (uCount) {
      CVarArray<CDxSmokeEmitter>& rcList = psFile->m_cEmitters;
      unsigned int i = rcList.Add(uCount, NULL);
      for (CDxSmokeEmitter* pcEmitter = cMgr.GetFirstEmitter(); pcEmitter;
           pcEmitter = cMgr.GetNextEmitter(), i++) {
        CDxSmokeEmitter& rcEmitter = rcList[i];
        rcEmitter = *pcEmitter;
        if (bThermal) rcEmitter.m_uThermal = 1u;
        float fScale = m_fScale;
        if (fScale != 1.0f) rcEmitter.Scale(fScale);
        if (IsStrEmpty(pcEmitter->m_cTexture))
          g_cLog.Printf("Cache effect(%s) has no texture defined",
                        psFile->m_cName.Str());
        if (!IsStrEmpty(pcEmitter->m_cTexture)) {
          if (!g_pcGfx->m_pcImageMgr->GetTexture(0u,
                                                 pcEmitter->m_cTexture.Str()))
            g_pcGfx->m_pcImageMgr->Load(pcEmitter->m_cTexture.Str(), false,
                                        false, false);
        }
      }
    }
  }
  return uCount != 0u;
}
#endif

// Helpers of CGfxSfxMgr::Add.
static inline void SetAxesOf(CMatrix& rcMatrix, const CVector& rvRight,
                             const D3DVECTOR& rvUp, const D3DVECTOR& rvDir) {
  rcMatrix.m_vRight.x = rvRight.x;
  rcMatrix.m_vRight.y = rvRight.y;
  rcMatrix.m_vRight.z = rvRight.z;
  rcMatrix.m_vUp = rvUp;
  rcMatrix.m_vDir = rvDir;
}

// moves the place where smoke comes out
static inline void MoveEmitter(CDxSmokeEmitter* pcEmitter,
                               const CVector& rvMove) {
  pcEmitter->m_cShape.SetPos(rvMove + pcEmitter->m_cShape.GetPos());
}

// turns the way in which smoke comes out
static inline void TurnEmitter(CDxSmokeEmitter* pcEmitter, CMatrix& rcMatrix) {
  pcEmitter->m_cShape.Turn(rcMatrix);
}

// FUNCTION: AOA_2_8_0 0x528590
// ?Add@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDPBVCVector@@I11@Z
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56B260
// ?Add@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDPBVCVector@@I11_N@Z
CGfxSfx* CGfxSfxMgr::Add(const char* pcFile, const CVector* pvPos,
                         unsigned int uId, const CVector* pvDir,
                         const CVector* pvUp, bool bEnds) {
  CMatrix cMatrix;
  cMatrix.SetIdentity();
  if (pvDir && pvUp) {
    CVector vRight;
    vRight.Cross(*pvDir, *pvUp);
    vRight.DivideBy(vRight.GetLenDot());
    (CVector&)cMatrix.m_vRight = vRight;
    (CVector&)cMatrix.m_vUp = *pvDir;
    (CVector&)cMatrix.m_vDir = *pvUp;
  }
  SFxFile* psFile = FindFile(pcFile, NULL);
  if (!psFile) return NULL;
  CGfxSfx* pcGroup = NULL;
  if (uId) {
    pcGroup = Find(NULL, uId);
    if (!pcGroup) pcGroup = AddGroup(pcFile, uId);
  }
  for (unsigned int i = 0u; i < psFile->m_cEmitters.m_uCount; i++) {
    CDxSmokeEmitter* pcEmitter = AddEmitter(uId);
    *pcEmitter = psFile->m_cEmitters.m_pacList[i];
    pcEmitter->m_cShape.SetPos(*pvPos + pcEmitter->m_cShape.GetPos());
    pcEmitter->m_cShape.Turn(cMatrix);
    pcEmitter->m_bEnds = bEnds;
  }
  return pcGroup;
}
#else
CGfxSfx* CGfxSfxMgr::Add(const char* pcFile, const CVector* pvPos,
                         unsigned int uId, const CVector* pvDir,
                         const CVector* pvUp) {
  CMatrix cMatrix;
  cMatrix.SetIdentity();
  if (pvDir && pvUp) {
    CVector vRight;
    vRight.Cross(*pvDir, *pvUp);
    vRight.Normalize();
    SetAxesOf(cMatrix, vRight, *pvDir, *pvUp);
  }
  SFxFile* psFile = FindFile(pcFile);
  if (!psFile) return NULL;
  CGfxSfx* pcGroup = NULL;
  if (uId) {
    pcGroup = FindGroup(uId);
    if (!pcGroup) pcGroup = AddGroup(pcFile, uId);
  }
  for (unsigned int i = 0u; i < psFile->m_cEmitters.m_uCount; i++) {
    CDxSmokeEmitter* pcEmitter = AddEmitter(uId);
    *pcEmitter = psFile->m_cEmitters[i];
    MoveEmitter(pcEmitter, *pvPos);
    TurnEmitter(pcEmitter, cMatrix);
  }
  return pcGroup;
}
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56B460
// ?FindFile@CGfxSfxMgr@@QAEPAUSFxFile@@PBDPAI@Z
SFxFile* CGfxSfxMgr::FindFile(const char* pcName, unsigned int* puIndex) {
  for (unsigned int i = 0u; i < m_cFiles.m_uCount; i++) {
    if (m_cFiles[i].m_cName.Compare(pcName, false)) {
      if (puIndex) *puIndex = i;
      return &m_cFiles[i];
    }
  }
  return NULL;
}
#endif

// FUNCTION: AOA_2_8_0 0x5287E0
// ?BindTexture@CGfxSfxMgr@@QAEXK@Z
void CGfxSfxMgr::BindTexture(DWORD dwHandle) {
  g_pcGfx->m_pcImageMgr->SetCurrentTexture(dwHandle, NULL, 0);
}

// FUNCTION: AOA_2_8_0 0x528800
// ?LoadTexture@CGfxSfxMgr@@QAEKPBD@Z
DWORD CGfxSfxMgr::LoadTexture(const char* pcFile) {
  return g_pcGfx->m_pcImageMgr->Load(pcFile, false, false, false);
}

// FUNCTION: AOA_2_8_0 0x528820
// ?SetMatrix@CGfxSfxMgr@@QAEXIPBVCMatrix@@@Z
void CGfxSfxMgr::SetMatrix(unsigned int uId, const CMatrix* pcMatrix) {
  if (uId && pcMatrix) {
    CGfxSfx* pcGroup = Find(NULL, uId);
    if (pcGroup) pcGroup->SetMatrix(pcMatrix);
  } else {
    for (CLinkIDNode<CGfxSfx, unsigned int>* pcNode = m_cGroups.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      CGfxSfx* pcGroup = pcNode->m_pcItem;
      CGfxItemBase* pcItem = (CGfxItemBase*)pcGroup->GetLinkByData(
          CGfxItemBase::ceLinkGfxItemBase);
      if (pcItem) pcGroup->SetMatrix(pcItem->GetWorldMatrix());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5288C0
// ?Update@CGfxSfxMgr@@QAE_NPAUSView@CDx7Api@@_N@Z
#if AOA_VERSION >= AOA_2_9_2
bool CGfxSfxMgr::Update(CDx7Api::SView* psView, bool bRemove) {
  bool bAny = false;
  CVector& rvViewer = m_vViewer;
  const CVector& rvPos = psView->GetPos();
  m_bUnsorted |= !(rvViewer == rvPos);
  CDxSmokeEmitter* pcEmitter;
  for (pcEmitter = m_cEmitters.GetFirst(); pcEmitter;
       pcEmitter = m_cEmitters.GetNext())
    bAny |= pcEmitter->Update(psView);
  if (bRemove) {
    for (pcEmitter = m_cEmitters.GetFirst(); pcEmitter;
         pcEmitter = m_cEmitters.GetNext())
      if (pcEmitter->IsDone()) RemoveEmitter(pcEmitter->m_uId);
  }
  CVector vPos = rvPos;
  m_vViewer = vPos;
  return bAny;
}
#else
bool CGfxSfxMgr::Update(CDx7Api::SView* psView, bool bRemove) {
  bool bAny = false;
  // the nearer ones first
  CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcFirstNode;
  while (pcNode) {
    CPtrDNode<CDxSmokeEmitter>* pcBefore = NULL;
    CPtrDNode<CDxSmokeEmitter>* pcPrev = pcNode->m_pcPrev;
    float fDist =
        pcNode->m_pcItem->m_cShape.m_vPos.GetDistance(psView->GetPos());
    for (float fPrev = fDist + 1.0f; fPrev > fDist && pcPrev;
         pcPrev = pcPrev->m_pcPrev) {
      fPrev = pcPrev->m_pcItem->m_cShape.m_vPos.GetDistance(psView->GetPos());
      if (fPrev > fDist) pcBefore = pcPrev;
    }
    CPtrDNode<CDxSmokeEmitter>* pcMove = pcNode;
    pcNode = pcNode->m_pcNext;
    if (pcBefore) pcMove->MoveBefore(pcBefore);
  }
  pcNode = m_cEmitters.m_pcFirstNode;
  while (pcNode) {
    bAny |= pcNode->m_pcItem->Update(psView);
    CPtrDNode<CDxSmokeEmitter>* pcDone = NULL;
    if (bRemove && pcNode->m_pcItem->IsDone()) pcDone = pcNode;
    pcNode = pcNode->m_pcNext;
    pcDone->DeleteNode();
  }
  return bAny;
}
#endif

// Draws the emitters for the present view, normal or thermal; from 2.9.2 on the
// farthest first.
// FUNCTION: AOA_2_8_0 0x528B20
// ?Draw@CGfxSfxMgr@@QAEXPAUIDirect3DDevice7@@_N@Z
#if AOA_VERSION >= AOA_2_9_2
void CGfxSfxMgr::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (piDevice && m_cEmitters.m_cPtrList.GetCount()) {
    int i;
    for (i = 0; i < (int)m_cOrder.GetCount(); i++) {
      SSortItem& rsItem = m_cOrder[i];
      CDxSmokeEmitter* pcEmitter = m_cEmitters[rsItem.m_dwData];
      rsItem.m_dwKey =
          (DWORD)((pcEmitter->m_cShape.GetPos() - m_vViewer).GetLength() *
                  SORT_STEPS);
    }
    m_cOrder.Sort();
    m_bUnsorted = false;
    if (bScene) piDevice->BeginScene();
    CMatrix cMatrix;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cMatrix);
    if (!m_bUnsorted) {
      // the farthest ones first
      for (i = m_cOrder.GetCount() - 1; i >= 0; i--) {
        CDxSmokeEmitter* pcEmitter =
            m_cEmitters[m_cOrder.GetSorted(i).m_dwData];
        if ((m_bThermal && pcEmitter->m_uThermal == 1u) ||
            (!m_bThermal && pcEmitter->m_uThermal == 0u))
          pcEmitter->Draw(piDevice);
      }
    } else {
      for (CDxSmokeEmitter* pcEmitter = m_cEmitters.GetFirst(); pcEmitter;
           pcEmitter = m_cEmitters.GetNext()) {
        // nothing is drawn here in the original either; the exe still keeps the
        // address of m_bThermal, so what is left of the test had no effect
        bool bShown = false;
        if ((m_bThermal && pcEmitter->m_uThermal == 1u) ||
            (!m_bThermal && pcEmitter->m_uThermal == 0u))
          bShown = true;
      }
    }
    if (bScene) piDevice->EndScene();
  }
}

// FUNCTION: AOA_2_9_2 0x56B890
// ?Clear@CGfxSfxMgr@@QAEX_N@Z
void CGfxSfxMgr::Clear(bool bShapes) {
  m_cGroups.RemoveAll();
  m_cEmitters.DeleteAll();
  m_cOrder.Remove(-1, -1);
  if (bShapes) m_cShapes.RemoveAll();
  m_pcCurGroup = NULL;
}
#else
void CGfxSfxMgr::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (piDevice && m_cEmitters.m_uNodeCount) {
    if (bScene) piDevice->BeginScene();
    CMatrix cMatrix;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cMatrix);
    for (CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcLastNode; pcNode;
         pcNode = pcNode->m_pcPrev) {
      CDxSmokeEmitter* pcEmitter = pcNode->m_pcItem;
      if ((m_bThermal && pcEmitter->m_uThermal == 1u) ||
          (!m_bThermal && pcEmitter->m_uThermal == 0u))
        pcEmitter->Draw(piDevice);
    }
    if (bScene) piDevice->EndScene();
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x528BB0
// ?GetFade@CGfxSfxMgr@@QAEMPBVCVector@@@Z
float CGfxSfxMgr::GetFade(const CVector* pvPos) {
  float fFade = m_fFade;
  if (fFade < 1.0f) {
    for (CLinkIDNode<SFxSphere, unsigned int>* pcNode =
             m_cSpheres.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      SFxSphere* psSphere = pcNode->m_pcItem;
      float fPart =
          (psSphere->m_fRadius - psSphere->m_vPos.GetDistance(*pvPos)) /
          psSphere->m_fRadius;
      if (fPart < 0.0f) fPart = 0.0f;
      fPart = fPart * psSphere->m_fStrength / psSphere->m_fRadius;
      if (fPart > 1.0f) fPart = 1.0f;
      fFade += 1.0f - fPart;
    }
  }
  if (fFade > 1.0f) fFade = 1.0f;
  return fFade;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56BA60
// ?FindSphere@CGfxSfxMgr@@QAEPAV?$CLinkIDNode@USFxSphere@@I@@KK@Z
CLinkIDNode<SFxSphere, unsigned int>* CGfxSfxMgr::FindSphere(DWORD dwOwner,
                                                             DWORD dwId) {
  for (CLinkIDNode<SFxSphere, unsigned int>* pcNode = m_cSpheres.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    if (pcNode->m_pcItem->m_dwOwner == dwOwner &&
        pcNode->m_pcItem->m_dwId == dwId)
      return pcNode;
  return NULL;
}
#endif

// FUNCTION: AOA_2_8_0 0x528C60
// ?SetSphere@CGfxSfxMgr@@UAEXPBUSFxSphereInfo@@@Z
void CGfxSfxMgr::SetSphere(const SFxSphereInfo* psInfo) {
  CLinkIDNode<SFxSphere, unsigned int>* pcNode =
      FindSphere(psInfo->m_dwOwner, psInfo->m_dwId);
  if (!pcNode) pcNode = m_cSpheres.AddNode();
  *(SFxSphereInfo*)pcNode->m_pcItem = *psInfo;
}

// FUNCTION: AOA_2_8_0 0x528CB0
// ?RemoveSphere@CGfxSfxMgr@@UAEXKK@Z
void CGfxSfxMgr::RemoveSphere(DWORD dwOwner, DWORD dwId) {
  CLinkIDNode<SFxSphere, unsigned int>* pcNode = FindSphere(dwOwner, dwId);
  pcNode->DeleteNode();
}

// FUNCTION: AOA_2_8_0 0x528CF0
// ?MoveSphere@CGfxSfxMgr@@UAEXKKMMM@Z
void CGfxSfxMgr::MoveSphere(DWORD dwOwner, DWORD dwId, float fX, float fY,
                            float fZ) {
  CLinkIDNode<SFxSphere, unsigned int>* pcNode = FindSphere(dwOwner, dwId);
  if (pcNode) pcNode->m_pcItem->m_vPos.Set(fX, fY, fZ);
}

#define FX_FILE_MAGIC 0x8A56DA7Au
#define FX_VERSION_1 0x10001u
#define FX_VERSION_2 0x20000u

// FUNCTION: AOA_2_8_0 0x528D40
// ?Read@CGfxSfxMgr@@QAE_NPAVCDataStream@@@Z
bool CGfxSfxMgr::Read(CDataStream* pcStream) {
  unsigned int uMagic;
  pcStream->Read(uMagic);
  if (uMagic != FX_FILE_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
#if AOA_VERSION >= AOA_2_9_2
  Clear(false);
#else
  Clear();
#endif
  unsigned int uVersion;
  pcStream->Read(uVersion);
  if (VERSION_MAJOR(uVersion) != FX_VERSION_2)
    return ReadOld(pcStream, uVersion);
  unsigned int uSize;
  pcStream->Read(uSize);
  unsigned int uNum;
  pcStream->Read(uNum);
  unsigned int i;
  for (i = 0u; i < uNum; i++) {
#if AOA_VERSION >= AOA_2_9_2
    CGfxSfx* pcGroup = AddGroup("", 0u);
#else
    CGfxSfx* pcGroup = AddGroup("");
#endif
    pcGroup->Read(pcStream);
  }
  unsigned int uEmitters;
  pcStream->Read(uEmitters);
  for (i = 0u; i < uEmitters; i++) {
    CDxSmokeEmitter* pcEmitter = AddEmitter(0u);
    pcEmitter->Read(pcStream);
    CGfxSfx* pcGroup = Find(pcEmitter->GetGroupName(), 0u);
    if (pcGroup) pcGroup->AddEmitter(pcEmitter);
  }
  unsigned int uShapes;
  pcStream->Read(uShapes);
  if (uShapes == 1u) m_cShapes.Read(pcStream);
  return true;
}

// FUNCTION: AOA_2_8_0 0x529090
// ?ReadOld@CGfxSfxMgr@@QAE_NPAVCDataStream@@I@Z
bool CGfxSfxMgr::ReadOld(CDataStream* pcStream, unsigned int uVersion) {
  unsigned int uSize;
  pcStream->Read(uSize);
  if (uVersion == FX_VERSION_1) {
    CStr cName;
    pcStream->Read(cName);
    m_cGroups.RemoveAll();
#if AOA_VERSION >= AOA_2_9_2
    AddGroup(cName, 0u);
    m_cEmitters.DeleteAll();
    m_cOrder.Remove(-1, -1);
#else
    AddGroup(cName);
    m_cEmitters.RemoveAll();
#endif
    unsigned int uNum;
    pcStream->Read(uNum);
    for (unsigned int i = 0u; i < uNum; i++) {
      CDxSmokeEmitter* pcEmitter = AddEmitter(0u);
      pcEmitter->Read(pcStream);
    }
    return true;
  }
  pcStream->Skip(uSize);
  return false;
}

// FUNCTION: AOA_2_8_0 0x527E00
// ??0CStr@@QAE@PBD@Z
// TEMPLATE: AOA_2_8_0 0x5295C0
// ??1?$CVarArray@USFxFile@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x529470
// ?AddNode@?$CLinkIDList@USFxSphere@@I@@QAEPAV?$CLinkIDNode@USFxSphere@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x529600
// ??_G?$CLinkIDNode@USFxSphere@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F2A0
// class CLinkIDNode<SFxSphere, unsigned int>
// TEMPLATE: AOA_2_8_0 0x529730
// ?AddNode@?$CLinkIDList@VCGfxSfx@@I@@QAEPAV?$CLinkIDNode@VCGfxSfx@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x529890
// ??_G?$CLinkIDNode@VCGfxSfx@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F2A8
// class CLinkIDNode<CGfxSfx, unsigned int>
// TEMPLATE: AOA_2_8_0 0x5299C0
// ??0?$CPtrDNode@VCDxSmokeEmitter@@@@QAE@PAV?$CPtrDataList@VCDxSmokeEmitter@@@@PAVCDxSmokeEmitter@@PBK@Z
// SYNTHETIC: AOA_2_8_0 0x529A70
// ??_G?$CPtrDNode@VCDxSmokeEmitter@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F2B0
// class CPtrDNode<CDxSmokeEmitter>
// TEMPLATE: AOA_2_8_0 0x529BB0
// ??0?$CLinkIDNode@VCGfxSfx@@I@@QAE@PAV?$CLinkIDList@VCGfxSfx@@I@@@Z
// TEMPLATE: AOA_2_8_0 0x529CD0
// ?Remove@?$CVarArray@VCDxSmokeEmitter@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x529E10
// ?Remove@?$CVarArray@USFxFile@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x529FB0
// ?Add@?$CVarArray@VCDxSmokeEmitter@@@@QAEIIPBVCDxSmokeEmitter@@@Z
// TEMPLATE: AOA_2_8_0 0x52A1A0
// ?Add@?$CVarArray@USFxFile@@@@QAEIIPBUSFxFile@@@Z
// SYNTHETIC: AOA_2_8_0 0x52A400
// ??_ECDxSmokeEmitter@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x52A460
// ??_FCDxSmokeEmitter@@QAEXXZ
// SYNTHETIC: AOA_2_8_0 0x52A470
// ??_ESFxFile@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x52A4D0
// ??4SFxFile@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x52A550
// ??0SFxFile@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x52A570
// ??1SFxFile@@QAE@XZ

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x56C010
// ??1?$CIndexList@VCDxSmokeEmitter@@@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x56C620
// ?DeleteFree@?$CIndexList@VCDxSmokeEmitter@@@@QAEXXZ
// TEMPLATE: AOA_2_9_2 0x56C0F0
// ?GetNext@?$CIndexList@VCDxSmokeEmitter@@@@QAEPAVCDxSmokeEmitter@@XZ
