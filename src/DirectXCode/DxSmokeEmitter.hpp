// The effects of .sfx files: particles from emitters (originals:
// D:\dv\aoa\Src\DirectXCode\DxSmokeEmitter.cpp, 0x540CE0-0x54837F, and a file
// between DxEditBox.cpp and DxFVF.cpp, 0x527340-0x52A5EF). The file's name is
// the original's.
#ifndef DXSMOKEEMITTER_HPP
#define DXSMOKEEMITTER_HPP

#include "DataFile.hpp"
#include "Dx3DSurface.hpp"
#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxItemBase.hpp"
#include "GfxMesh.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"
#include "PtrDList.hpp"

#if AOA_VERSION >= AOA_2_9_2
#include "IndexList.hpp"
#include "RadixSort.hpp"
#endif

// which axis points up in the places and directions of an emitter
#define FX_UP_AXIS_Y 0
#define FX_UP_AXIS_Z 1
#if AOA_VERSION >= AOA_2_9_2
#define FX_UP_AXIS_Y_BACK 2  // the same as Y with z the other way round
#endif
#define FX_TEXTURE_STAGES 3

class CGfxSfxMgr;

inline void SGfxColor::Blend(const SGfxColor& rsOther, float fOwn) {
  float fOther = 1.0f - fOwn;
  m_ucRed = (BYTE)(rsOther.m_ucRed * fOther + m_ucRed * fOwn + 0.5f);
  m_ucGreen = (BYTE)(rsOther.m_ucGreen * fOther + m_ucGreen * fOwn + 0.5f);
  m_ucBlue = (BYTE)(rsOther.m_ucBlue * fOther + m_ucBlue * fOwn + 0.5f);
  m_ucAlpha = (BYTE)(rsOther.m_ucAlpha * fOther + m_ucAlpha * fOwn + 0.5f);
}

// A value that holds from a time (0 to 1 of the lifetime) or a distance on.
struct SFxKey {
  SFxKey() {}
  SFxKey(float fAt, float fValue) {
    m_fAt = fAt;
    m_fValue = fValue;
  }
  float m_fAt;
  float m_fValue;
};

struct SFxColorKey {
  SFxColorKey() {}
  SFxColorKey(float fAt, const SGfxColor& rsColor);  // 0x5453C0
  SFxColorKey(float fAt, int iRed, int iGreen, int iBlue, int iAlpha) {
    m_fAt = fAt;
    m_sColor.Set(iRed, iGreen, iBlue, iAlpha);
  }
  SGfxColor m_sColor;
  float m_fAt;
};

typedef CVarArray<SFxKey> CFxKeys;

// the value of rcKeys at fAt, between the keys on both sides; fNone if there
// are no keys
inline float GetKeyValue(const CFxKeys& rcKeys, float fAt, float fNone) {
  for (unsigned int i = 0u; i < rcKeys.m_uCount; i++) {
    if (rcKeys.m_pacList[i].m_fAt >= fAt) {
      float fNextAt = rcKeys.m_pacList[i].m_fAt;
      float fNext = rcKeys.m_pacList[i].m_fValue;
      float fPrevAt = i > 0u ? rcKeys.m_pacList[i - 1u].m_fAt : fNextAt;
      float fPrev = i > 0u ? rcKeys.m_pacList[i - 1u].m_fValue : fNext;
      if (fAt == fPrevAt) return fPrev;
      float fValue =
          (fNext - fPrev) * (fAt - fPrevAt) / (fNextAt - fPrevAt) + fPrev;
      return fValue;
    }
  }
  return rcKeys.GetCount() ? rcKeys.m_pacList[rcKeys.m_uCount - 1u].m_fValue
                           : fNone;
}

// a color as one number
inline DWORD GetARGB(const SGfxColor& rsColor) { return rsColor.GetARGB(); }
// the color of a key as one number
inline DWORD GetARGB(const SFxColorKey& rsKey) {
  return rsKey.m_sColor.GetARGB();
}

#if AOA_VERSION >= AOA_2_9_2
// the color of rcKeys at fAt; *psColor stays as it is if there are no keys
inline void GetKeyColor(const CVarArray<SFxColorKey>& rcKeys, float fAt,
                        SGfxColor* psColor) {
  for (unsigned int i = 0u; i < rcKeys.m_uCount; i++) {
    if (rcKeys.m_pacList[i].m_fAt >= fAt) {
      const SFxColorKey* psNext = &rcKeys.m_pacList[i];
      float fNextAt = psNext->m_fAt;
      float fPrevAt = i > 0u ? psNext[-1].m_fAt : fNextAt;
      if (fPrevAt == fNextAt)
        *psColor = psNext->m_sColor;
      else {
        *psColor = psNext[-1].m_sColor;
        psColor->Blend(psNext->m_sColor,
                       1.0f - (fAt - fPrevAt) / (fNextAt - fPrevAt));
      }
      return;
    }
  }
  if (rcKeys.m_uCount)
    *psColor = rcKeys.m_pacList[rcKeys.m_uCount - 1u].m_sColor;
}
#endif

// the color of rcKeys at fAt, for Direct3D
inline DWORD GetKeyColor(const CVarArray<SFxColorKey>& rcKeys, float fAt) {
  for (unsigned int i = 0u; i < rcKeys.m_uCount; i++) {
    if (rcKeys.m_pacList[i].m_fAt >= fAt) {
      const SFxColorKey* psNext = &rcKeys.m_pacList[i];
      SGfxColor sColor = i > 0u ? psNext[-1].m_sColor : psNext->m_sColor;
      float fNextAt = psNext->m_fAt;
      float fPrevAt = i > 0u ? psNext[-1].m_fAt : fNextAt;
      if (fPrevAt == fNextAt) return GetARGB(*psNext);
      sColor.Blend(psNext->m_sColor,
                   1.0f - (fAt - fPrevAt) / (fNextAt - fPrevAt));
      return GetARGB(sColor);
    }
  }
  if (rcKeys.m_uCount)
    return rcKeys.m_pacList[rcKeys.m_uCount - 1u].m_sColor.GetARGB();
  return 0u;
}

// One puff of smoke.
struct SFxParticle  // 0x4C bytes
{
#if AOA_VERSION >= AOA_2_9_2
  SFxParticle() {
    m_dwShorten = 0u;
    m_fAngle = 0.0f;
  }
#else
  SFxParticle() { m_dwShorten = 0u; }
#endif
  CVector m_vPos;      // +0x00
  CVector m_vDir;      // +0x0C
  CVector m_vSpeed;    // +0x18 of the emitter
  DWORD m_dwAge;       // +0x24
  DWORD m_dwLifetime;  // +0x28
  float m_fSize;       // +0x2C
#if AOA_VERSION >= AOA_2_9_2
  float m_fAngle;  // +0x30 how far it has turned
#endif
  CVector m_vRight;   // +0x30 of the view
  CVector m_vUp;      // +0x3C
  DWORD m_dwShorten;  // +0x48 it stands too near to another
};

// the rows of a frame
enum EFrameAxis { ceAxisRight, ceAxisUp, ceAxisDir, ceFrameAxes };

// The matrix of a shape's group.
class CFxMatrix : public CMatrix {
 public:
  void operator=(const CMatrix& rcOther) { *(CMatrix*)this = rcOther; }
  // turns a vector into this frame, like CFrame::Transform (0x53D690)
  void Rotate(CVector* pvVec) {
    float fZ =
        (m_vRight.z * pvVec->x) + (m_vUp.z * pvVec->y) + (m_vDir.z * pvVec->z);
    float fY =
        (m_vRight.y * pvVec->x) + (m_vUp.y * pvVec->y) + (m_vDir.y * pvVec->z);
    pvVec->x =
        (m_vRight.x * pvVec->x) + (m_vUp.x * pvVec->y) + (m_vDir.x * pvVec->z);
    pvVec->y = fY;
    pvVec->z = fZ;
  }
  void Move(CVector* pvVec) {
    pvVec->x += m_vPos.x;
    pvVec->y += m_vPos.y;
    pvVec->z += m_vPos.z;
  }
  // the same, and with bMove also moves it to the frame's position
  void Transform(CVector* pvVec, bool bMove) {
    Rotate(pvVec);
    if (bMove) Move(pvVec);
  }
  void TransformDir(CVector* pvDir) { Transform(pvDir, false); }
  // the same as Transform, with the move in one go
  void TransformAxis(CVector* pvAxis, bool bMove) {
    Rotate(pvAxis);
    if (bMove)
      pvAxis->Set(pvAxis->x + m_vPos.x, pvAxis->y + m_vPos.y,
                  pvAxis->z + m_vPos.z);
  }
  // Rotate with the sums in other brackets
  void TurnAxis(CVector& rvAxis) {
    CVector* pvAxis = &rvAxis;
    pvAxis->Set(
        (m_vUp.x * pvAxis->y + m_vDir.x * pvAxis->z) + m_vRight.x * pvAxis->x,
        (m_vUp.y * pvAxis->y + m_vDir.y * pvAxis->z) + m_vRight.y * pvAxis->x,
        (m_vUp.z * pvAxis->y + m_vDir.z * pvAxis->z) + m_vRight.z * pvAxis->x);
  }
  void TurnAxis(CVector* pvAxis) { TurnAxis(*pvAxis); }
};

// Where the particles start, and what pushes them on their way: a frame with
// a box around it.
class CFxShape  // 0x154 bytes
{
 public:
  CFxShape();                               // 0x5466E0
  void operator=(const CFxShape& rcOther);  // 0x546950
  const CVector& GetPos() const { return m_vPos; }
  const CVector& GetDir() const { return m_vDir; }
  void SetId(DWORD dwId) { m_dwId = dwId; }
  const CVector& GetWorldPos() const { return m_vWorldPos; }
  void SetPos(const CVector& rvPos) { SetPos(rvPos.x, rvPos.y, rvPos.z); }
  void SetDir(const CVector& rvDir) { SetDir(rvDir.x, rvDir.y, rvDir.z); }
  void Scale(float fScale);  // 0x546B70
  void Spread(SFxParticle* psParticle,
              float fAngle);  // 0x546C50 turns its direction by up to fAngle
  bool Push(DWORD dwTime, float fAt, SFxParticle* psParticle,
            float fDrag);  // 0x546EE0
#if AOA_VERSION >= AOA_2_9_2
  // the same, but it pushes the way in which the shape points
  bool PushAway(DWORD dwTime, float fAt, SFxParticle* psParticle, float fDrag);
  // a version that is not known is left out as a whole
  bool ReadOther(CDataStream* pcStream, unsigned int uVersion);
#endif
  void SetPos(float fX, float fY, float fZ);  // 0x5472C0
  void SetDir(float fX, float fY, float fZ);  // 0x547480
  void Turn(CMatrix& rcMatrix);               // 0x5475F0
  void SetMatrix(const CMatrix* pcMatrix);    // 0x547770
  bool Read(CDataStream* pcStream);           // 0x5478E0

  // places in the world, from the matrix
  void UpdateWorld() {
    m_vWorldPos = m_vPos;
    m_vWorldDir = m_vDir;
    m_cWorld = m_cFrame;
    m_cMatrix.Rotate(&m_vWorldPos);
    m_cMatrix.Move(&m_vWorldPos);
    m_cMatrix.TransformDir(&m_vWorldDir);
    for (int i = 0; i < ceFrameAxes; i++) {
      CVector* pvAxis = (CVector*)&((SMatrixRow*)&m_cWorld)[i].m_vAxis;
      m_cMatrix.TransformAxis(pvAxis, false);
    }
  }

  float m_fStrength;  // +0x000
  CVector m_vFalloff;
  CVector m_vInner;
  CVector m_vOuter;
  CVector m_vUnusedScale;
  CStr m_cName;         // +0x034
  DWORD m_dwId;         // +0x040
  CVector m_vPos;       // +0x044
  CVector m_vDir;       // +0x050
  CMatrix m_cFrame;     // +0x05C
  CFxMatrix m_cMatrix;  // +0x09C
  CVector m_vWorldPos;  // +0x0DC
  CVector m_vWorldDir;  // +0x0E8
  CMatrix m_cWorld;     // +0x0F4
  CFxKeys m_cKeys;      // +0x134
  CVector m_vSpeed;     // +0x148
};

// The shapes that push the particles of a group.
class CFxShapeList : public CLinkIDList<CFxShape, unsigned int> {
 public:
  CFxShapeList();  // 0x5386C0
  CFxShape* AddShape() {
    CLinkIDNode<CFxShape, unsigned int>* pcNode = AddNode();
    CFxShape* pcShape = pcNode->m_pcItem;
    unsigned int uId = s_uNextShape++;
    pcShape->SetId(uId);
    return pcShape;
  }
  CFxShape* GetFirst() {
    m_pcCurrent = m_pcFirstNode;
    return GetNext();
  }
  CFxShape* GetNext()  // 0x5430F0
  {
    if (!m_pcCurrent) return NULL;
    CFxShape* pcShape = m_pcCurrent->m_pcItem;
    m_pcCurrent = m_pcCurrent->m_pcNext;
    return pcShape;
  }
  bool Read(CDataStream* pcStream);  // 0x547DF0
#if AOA_VERSION >= AOA_2_9_2
  void RemoveAll();
  // a version that is not known is left out as a whole
  bool ReadOther(CDataStream* pcStream, unsigned int uVersion);
#endif

  CLinkIDNode<CFxShape, unsigned int>* m_pcCurrent;  // +0x10
  static unsigned int s_uNextShape;                  // 0x5DE434
};

class CDxSmokeEmitter  // 0x3A8 bytes
{
 public:
#if AOA_VERSION >= AOA_2_9_2
  CDxSmokeEmitter();
#else
  CDxSmokeEmitter(int iUpAxis = FX_UP_AXIS_Y);  // 0x540CE0
#endif
  ~CDxSmokeEmitter();  // 0x541440
  void operator=(const CDxSmokeEmitter& rcOther) { Assign(rcOther); }
  void Assign(const CDxSmokeEmitter& rcOther);  // 0x541640
  CStr& GetName() { return m_cName; }
  void SetName(const char* pcName) { m_cName = pcName; }
  void SetId(unsigned int uId) { m_uId = uId; }
  void SetMgr(CGfxSfxMgr* pcMgr) { m_pcMgr = pcMgr; }
  const char* GetGroupName() const { return m_cGroup.Str(); }
  unsigned int GetId() const { return m_uId; }
#if AOA_VERSION >= AOA_2_9_2
  void SetGroup(unsigned int uGroup, const char* pcGroup) {
    m_uGroup = uGroup;
    m_cGroup = pcGroup;
  }
#endif
  void Scale(float fScale);  // 0x541BB0
  bool IsDone();             // 0x541CE0
  void Restart();            // 0x541D20
#if AOA_VERSION >= AOA_2_9_2
  // The constructor calls Restart through a small inline function; its name is
  // a guess.
  void Start() { Restart(); }
#endif
  static void SetState(CVarArray<SMeshState>* pcStates, DWORD dwType,
                       DWORD dwValue);  // 0x5453E0
  bool Update(CDx7Api::SView* psView);  // 0x541ED0
  // adds the square of a particle, unless it is too old or out of sight;
  // fStretch is the part of its height that follows its path
  bool AddQuad(CDx7Api::SView* psView, SFxParticle* psParticle, DWORD dwVertex,
               DWORD dwTime, float fFade, float fStretch);  // 0x543230
  void Draw(IDirect3DDevice7* piDevice);                    // 0x543D50
  bool Read(CDataStream* pcStream);                         // 0x543E00
#if AOA_VERSION >= AOA_2_9_2
  // a version that is not known is left out as a whole
  bool ReadOther(CDataStream* pcStream, unsigned int uVersion);
  void RemoveOldParticles();
#endif

  unsigned int m_uId;  // +0x000
  CStr m_cName;        // +0x004
  CStr m_cGroup;       // +0x010
#if AOA_VERSION >= AOA_2_9_2
  unsigned int m_uGroup;
#endif
  CStr m_cTexture;  // +0x01C
  bool m_bFillGaps;
  bool m_bThinOut;
  bool m_bPushed;  // +0x02A
  bool m_bCentered;
  bool m_bPlaced;  // +0x02C its group has a matrix
#if AOA_VERSION >= AOA_2_9_2
  bool m_bTexByRows;  // +0x31 the pictures of the texture follow in rows
#endif
  int m_iUpAxis;                          // +0x030 FX_UP_AXIS_..
  unsigned int m_uThermal;                // +0x034 1 for the thermal view
  CFxShape m_cShape;                      // +0x038
  CVarArray<SMeshState> m_cRenderStates;  // +0x18C
  CSimpleVarArray<SMeshState> m_acStageStates[FX_TEXTURE_STAGES];  // +0x1A0
  DWORD m_dwDuration;                                              // +0x1DC
#if AOA_VERSION < AOA_2_9_2
  SGfxColor m_sStartColor;  // +0x1E0
  SGfxColor m_sEndColor;    // +0x1E4
#endif
  float m_fRate;
  SFloatPair m_sGrowth;  // +0x1EC of a particle's width and height, a second
  SFloatPair m_sSize;    // +0x1F4 at first
  DWORD m_dwLifetime;    // +0x1FC of a particle
  int m_iDelay;          // +0x200 before the start
  int m_iDelayRange;     // +0x204 and up to this more
  CFxKeys m_cWidths;     // +0x208
  CFxKeys m_cHeights;    // +0x21C
  CFxKeys m_cRates;      // +0x230 particles a second by speed
  CFxKeys m_cSpreads;    // +0x244
  CFxKeys m_cDrags;      // +0x258
  CFxKeys m_cFollows;    // +0x26C
  CVarArray<SFxColorKey> m_cColors;  // +0x280
  CFxKeys m_cTurns;
  CVector m_vLastPos;   // +0x2A8
  DWORD m_dwTexture;    // +0x2B4
  bool m_bNewTexture;   // +0x2B8
  CGfxSfxMgr* m_pcMgr;  // +0x2BC
  CGfxList m_cList;     // +0x2C0
  DWORD m_dwAge;        // +0x328
  DWORD m_dwLastTime;   // +0x32C
  DWORD m_dwRest;
  DWORD m_dwStart;    // +0x334
  int m_iStartDelay;  // +0x338
  CVector m_vBoxMin;  // +0x33C
  CVector m_vUnusedA;
  CVector m_vUnusedB;
  CVector m_vUnusedC;
  CVarArray<SFxParticle> m_cParticles;  // +0x36C
  DWORD m_dwVertices;
  float m_fFadePart;
  float m_fPushFactor;  // from the file, how much other shapes push; unused
                        // before 2.9.2
  DWORD m_dwUnused;
  SFloatPair m_sTexSize;  // +0x390 of a frame in the texture
#if AOA_VERSION < AOA_2_9_2
  int m_iTexColumns;  // +0x398
#endif
  int m_iTexFrames;  // +0x39C
  DWORD m_dwTexTime;
  bool m_bDone;    // +0x3A4
  bool m_bSingle;  // +0x3A5
  bool m_bUnused;
#if AOA_VERSION >= AOA_2_9_2
  bool m_bEnds;  // +0x3B3 it is removed when its time is over
#endif
  bool m_bAlongPath;
};

// The emitters of one running effect. They follow an item, if there is one.
// VTABLE: AOA_2_8_0 0x59F55C
class CGfxSfx : public CLifeLinker  // 0xAC bytes
{
 public:
  enum { ceLinkGfxSfx = 0x51870008 };
  CGfxSfx();                                           // 0x545440
  void SetMgr(CGfxSfxMgr* pcMgr);                      // 0x545750
  void SetName(const char* pcName);                    // 0x5457C0
  void SetId(unsigned int uId);                        // 0x545830
  void Attach(CGfxItemBase* pcGfxItem);                // 0x545840
  void AddEmitter(CDxSmokeEmitter* pcEmitter);         // 0x545A10
  void RemoveEmitter(unsigned int uId, bool bDelete);  // 0x545A80
  void SetMatrix(const CMatrix* pcMatrix);             // 0x545BE0
  float UpdateLoad();                                  // 0x545C70
  void OnEmittersChanged() { UpdateLoad(); }
  bool Read(CDataStream* pcStream);  // 0x545D20
#if AOA_VERSION >= AOA_2_9_2
  void Scale(float fScale);
  // the largest width of the first emitter's particles
  float GetMostWidth();
  // a version that is not known is left out as a whole
  bool ReadOther(CDataStream* pcStream, unsigned int uVersion);
#endif

  CGfxSfxMgr* m_pcMgr;                  // +0x20
  CStr m_cName;                         // +0x24
  float m_fLoad;                        // +0x30
  unsigned int m_uId;                   // +0x34
  CMatrix m_cMatrix;                    // +0x38
  CVector m_vPos;                       // +0x78
  CFxShapeList m_cShapes;               // +0x84
  CVarArray<unsigned int> m_cEmitters;  // +0x98 their numbers
};

// A sphere in which effects fade.
struct SFxSphereInfo {
  DWORD m_dwOwner;  // +0x00
  DWORD m_dwId;     // +0x04
  DWORD m_adwUnused[3];
  float m_fRadius;    // +0x14
  float m_fStrength;  // +0x18
};
struct SFxSphere : public SFxSphereInfo {
  CVector m_vPos;  // +0x1C
};

// all empty.
// VTABLE: AOA_2_8_0 0x59F294
class CFxSphereHdlr {
 public:
  virtual void SetSphere(const SFxSphereInfo* psInfo) {}   // 0x44E7F0
  virtual void RemoveSphere(DWORD dwOwner, DWORD dwId) {}  // 0x44E7E0
  virtual void MoveSphere(DWORD dwOwner, DWORD dwId, float fX, float fY,
                          float fZ) {}  // 0x527430
};

// A loaded .sfx file.
struct SFxFile  // 0x20 bytes
{
  CStr m_cName;                            // +0x00
  CVarArray<CDxSmokeEmitter> m_cEmitters;  // +0x0C
};

// VTABLE: AOA_2_8_0 0x59F288
class CGfxSfxMgr : public CFxSphereHdlr  // 0x8C bytes
{
 public:
  CGfxSfxMgr();                                      // 0x527340
  ~CGfxSfxMgr();                                     // 0x527440
  CDxSmokeEmitter* AddEmitter(unsigned int uGroup);  // 0x527740
#if AOA_VERSION >= AOA_2_9_2
  void RemoveEmitter(unsigned int uId);
  // a new group; uId 0 stands for the next free number
  CGfxSfx* AddGroup(const char* pcName, unsigned int uId);
#else
  void RemoveEmitter(const char* pcName, unsigned int uId);  // 0x5279A0
#endif
  CGfxSfx* Find(const char* pcName, unsigned int uId);  // 0x527A10
  bool LoadArchive(const char* pcFile);  // 0x527A60 and the files beside it
#if AOA_VERSION >= AOA_2_9_2
  // all files of a folder and the folders in it; returns how many
  unsigned int LoadDir(const char* pcDir);
#else
  bool LoadDir(const char* pcDir);  // 0x527E20
#endif
  bool Load(SFxFile* psFile, CDataStream* pcStream, bool bThermal);  // 0x528280
  CGfxSfx* Add(const char* pcFile, const CVector* pvPos, unsigned int uId,
#if AOA_VERSION >= AOA_2_9_2
               const CVector* pvDir, const CVector* pvUp, bool bEnds = true);
  // the loaded file of a name; its index goes to *puIndex
  SFxFile* FindFile(const char* pcName, unsigned int* puIndex);
#else
               const CVector* pvDir, const CVector* pvUp);  // 0x528590
#endif
  void BindTexture(DWORD dwHandle);                           // 0x5287E0
  DWORD LoadTexture(const char* pcFile);                      // 0x528800
  void SetMatrix(unsigned int uId, const CMatrix* pcMatrix);  // 0x528820
  bool Update(CDx7Api::SView* psView, bool bRemove);          // 0x5288C0
  void Draw(IDirect3DDevice7* piDevice, bool bScene);         // 0x528B20
  float GetFade(const CVector* pvPos);                        // 0x528BB0
  virtual void SetSphere(const SFxSphereInfo* psInfo);        // 0x528C60
  virtual void RemoveSphere(DWORD dwOwner, DWORD dwId);       // 0x528CB0
  virtual void MoveSphere(DWORD dwOwner, DWORD dwId, float fX, float fY,
                          float fZ);                           // 0x528CF0
  bool Read(CDataStream* pcStream);                            // 0x528D40
  bool ReadOld(CDataStream* pcStream, unsigned int uVersion);  // 0x529090

#if AOA_VERSION >= AOA_2_9_2
  // removes all groups and emitters, with bShapes the shapes as well
  void Clear(bool bShapes);
  CLinkIDNode<SFxSphere, unsigned int>* FindSphere(DWORD dwOwner, DWORD dwId);
  CDxSmokeEmitter* FindEmitter(unsigned int uId) {
    CDxSmokeEmitter* pcEmitter;
    if (m_cEmitters.IsUsed(uId))
      pcEmitter = m_cEmitters[uId];
    else
      memset(&pcEmitter, 0, sizeof(pcEmitter));
    return pcEmitter;
  }
  void RemoveEmitters() {
    m_cEmitters.DeleteAll();
    m_cOrder.RemoveAll();
  }

  CIndexList<CDxSmokeEmitter> m_cEmitters;           // +0x04
  CRadixSort m_cOrder;                               // +0x34 by distance
  bool m_bUnsorted;                                  // +0x68
  CVector m_vViewer;                                 // +0x6C at the last Update
  CLinkIDList<CGfxSfx, unsigned int> m_cGroups;      // +0x78
  CLinkIDNode<CGfxSfx, unsigned int>* m_pcCurGroup;  // +0x88
  CLinkIDList<SFxSphere, unsigned int> m_cSpheres;   // +0x8C
  float m_fScale;                                    // +0x9C of loaded files
  float m_fFade;                                     // +0xA0
  bool m_bUnused;
  bool m_bThermal;         // +0xA5 draws the emitters for the thermal view
  CFxShapeList m_cShapes;  // +0xA8
#else
  CGfxSfx* FindGroup(unsigned int uId) {
    for (CLinkIDNode<CGfxSfx, unsigned int>* pcNode = m_cGroups.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->GetItem()->m_uId == uId) return pcNode->m_pcItem;
    return NULL;
  }
  CDxSmokeEmitter* FindEmitter(unsigned int uId) {
    for (CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_uId == uId) return pcNode->m_pcItem;
    return NULL;
  }
  CPtrDNode<CDxSmokeEmitter>* FindEmitterNode(const char* pcName) {
    for (CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
      if (pcNode->GetItem()->GetName().Compare(pcName, false)) return pcNode;
    return NULL;
  }
  CPtrDNode<CDxSmokeEmitter>* FindEmitterNode(unsigned int uId) {
    for (CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_uId == uId) return pcNode;
    return NULL;
  }
  CGfxSfx* AddGroup(const char* pcName) {
    CGfxSfx* pcGroup = m_cGroups.AddItem();
    pcGroup->SetName(pcName);
    pcGroup->SetId(s_uNextGroup++);
    pcGroup->SetMgr(this);
    return pcGroup;
  }
  CGfxSfx* FindGroup(const char* pcName) { return Find(pcName, 0u); }
  void Clear() {
    m_cGroups.RemoveAll();
    m_cEmitters.RemoveAll();
    m_pcCurEmitter = NULL;
    m_pcCurGroup = NULL;
  }
  CLinkIDNode<SFxSphere, unsigned int>* FindSphere(DWORD dwOwner, DWORD dwId) {
    for (CLinkIDNode<SFxSphere, unsigned int>* pcNode =
             m_cSpheres.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_dwOwner == dwOwner &&
          pcNode->m_pcItem->m_dwId == dwId)
        return pcNode;
    return NULL;
  }
  SFxFile* FindFile(const char* pcName, unsigned int* puIndex = NULL) {
    for (unsigned int i = 0u; i < m_cFiles.m_uCount; i++) {
      if (m_cFiles[i].m_cName.Compare(pcName, false)) {
        if (puIndex) *puIndex = i;
        return &m_cFiles[i];
      }
    }
    return NULL;
  }
  CGfxSfx* AddGroup(const char* pcName, unsigned int uId) {
    CGfxSfx* pcGroup = m_cGroups.AddItem();
    pcGroup->SetName(pcName);
    pcGroup->SetId(uId);
    pcGroup->SetMgr(this);
    return pcGroup;
  }
  CDxSmokeEmitter* GetFirstEmitter() {
    m_pcCurEmitter = m_cEmitters.m_pcFirstNode;
    return m_pcCurEmitter ? m_pcCurEmitter->GetItem() : NULL;
  }
  CDxSmokeEmitter* GetNextEmitter() {
    m_pcCurEmitter = m_pcCurEmitter ? m_pcCurEmitter->m_pcNext : NULL;
    return m_pcCurEmitter ? m_pcCurEmitter->GetItem() : NULL;
  }

  CPtrDataList<CDxSmokeEmitter> m_cEmitters;         // +0x04
  CPtrDNode<CDxSmokeEmitter>* m_pcCurEmitter;        // +0x14
  CLinkIDList<CGfxSfx, unsigned int> m_cGroups;      // +0x18
  CLinkIDNode<CGfxSfx, unsigned int>* m_pcCurGroup;  // +0x28
  CLinkIDList<SFxSphere, unsigned int> m_cSpheres;   // +0x2C
  float m_fScale;                                    // +0x3C of loaded files
  float m_fFade;                                     // +0x40
  bool m_bUnused;
  bool m_bThermal;  // +0x45 draws the emitters for the thermal view
  DWORD m_dwUnused;
  CFxShapeList m_cShapes;  // +0x4C
  int m_iUpAxis;           // +0x60 FX_UP_AXIS_.. of new emitters
#endif
  CVarArray<SFxFile> m_cFiles;  // +0x64
  CVarArray<SFxFile> m_cUnusedFiles;

  static CGfxSfxMgr* s_pcLast;       // 0x607818
  static unsigned int s_uNextGroup;  // 0x5DD8C8
#if AOA_VERSION < AOA_2_9_2
  static unsigned int s_uNextEmitter;  // 0x5DD8CC
#endif
};

typedef char CFxSizeCheck1[sizeof(CFxShape) == 0x154u ? 1 : -1];
typedef char CFxSizeCheck3[sizeof(CGfxSfx) == 0xACu ? 1 : -1];
#if AOA_VERSION >= AOA_2_9_2
typedef char CFxSizeCheck2[sizeof(CDxSmokeEmitter) == 0x3B8u ? 1 : -1];
typedef char CFxSizeCheck4[sizeof(CGfxSfxMgr) == 0xE4u ? 1 : -1];
#else
typedef char CFxSizeCheck2[sizeof(CDxSmokeEmitter) == 0x3A8u ? 1 : -1];
typedef char CFxSizeCheck4[sizeof(CGfxSfxMgr) == 0x8Cu ? 1 : -1];
#endif

#endif
