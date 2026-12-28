// Materials: colors, amounts and up to five texture stages (original:
// D:\dv\aoa\Src\GfxCode\GfxMat.cpp, 0x4FC980-0x4FDECF). The original's names
// here: lStage.
#ifndef GFXMAT_HPP
#define GFXMAT_HPP

#include "GfxColor.hpp"
#include "GfxItemBase.hpp"

// CGfxMatStage::m_dwType
#define MATSTAGE_PICTURE 0u
#define MATSTAGE_BUMP 1u

// One texture of a material (0x3C bytes).
class CGfxMatStage : public CGfxNamed {
 public:
  // both as stored in the model file
  struct SData {
    WORD m_wAmount;  // percent
    WORD m_wUnused;
    DWORD m_dwUnusedA;
    DWORD m_dwUnusedB;
  };
  struct SBump {
    float m_f00;  // the matrix of a bump map
    float m_f01;
    float m_f10;
    float m_f11;
    float m_fMinSize;  // the smallest item it shows on
    bool m_bBySize;    // stronger on a larger item
  };

  CGfxMatStage(const char* pcName = NULL);  // 0x4FD670
#if AOA_VERSION >= AOA_2_9_2
  const char* GetImageName() const { return m_cName.m_pcStr; }
#endif
  ~CGfxMatStage();  // 0x4FD700
#if AOA_VERSION >= AOA_2_9_2
  void operator=(const CGfxMatStage& rcOther);
#else
  CGfxMatStage& operator=(const CGfxMatStage& rcOther) {
    m_cName = rcOther.m_cName;
    m_sData = rcOther.m_sData;
    m_dwType = rcOther.m_dwType;
    m_uIndex = rcOther.m_uIndex;
    m_sBump = rcOther.m_sBump;
    m_uMapChannel = rcOther.m_uMapChannel;
    return *this;
  }
#endif
  bool IsFree() {
    return m_cName.m_pcStr == NULL || m_cName.m_pcStr[0] == '\0';
  }
  void Write(CDataStream& rcStream);
  void Read(CDataStream& rcStream);  // 0x4FD710
#if AOA_VERSION >= AOA_2_9_2
  bool ReadOld(CDataStream& rcStream, unsigned int uVersion);
#else
  void ReadOld(CDataStream& rcStream, unsigned int uVersion);
#endif

  DWORD m_dwType;              // +0x0C
  SData m_sData;               // +0x10
  uint32 m_uIndex;             // +0x1C
  unsigned int m_uMapChannel;  // in the files m_uIndex + 1, or 0 in older ones;
                               // never used
  SBump m_sBump;               // +0x24
};

// Told when a value of a material changes.
class IGfxMatTarget {
 public:
  virtual void SetAmount(WORD wAmount, DWORD dwWhich) = 0;
  virtual void SetColor(const SGfxColor* psColor, DWORD dwWhich) = 0;
};

class CGfxMat : public CGfxNamed {
 public:
  enum EChange {
    ceDiffuse = 0x01,
    ceAmbient = 0x02,
    ceSpecular = 0x04,
    ceGlow = 0x08,
    ceShininess = 0x10,
    ceShineStrength = 0x20,
    ceAll = -1
  };

#pragma pack(push, 1)
  // as stored in the model file
  struct SData {
    SData() {
      m_wShininess = 0u;
      m_wShineStrength = 0u;
      m_wGlow = 0u;
    }

    WORD m_wShininess;      // all three in percent
    WORD m_wShineStrength;  // 0 in all files; never used (named after 3D
                            // Studio, whose order this is)
    WORD m_wGlow;           // of the diffuse color, as light of its own
    SGfxColor m_sAmbient;
    SGfxColor m_sDiffuse;
    SGfxColor m_sSpecular;
    BYTE m_ucPad;  // never set: 0xCD in most files
  };
#pragma pack(pop)

  CGfxMat(const char* pcName = NULL);  // 0x4FC980
  ~CGfxMat();                          // 0x4FCA10
  void Copy(const CGfxMat& rcOther);   // 0x4FCA90
  // a stage with the given name; a negative lStage takes the first unnamed one
  CGfxMatStage* SetStage(const char* pcName, long lStage);     // 0x4FCBA0
  CGfxMatStage* FindStage(DWORD dwType);                       // 0x4FCC90
  CGfxMatStage* GetStage(unsigned int uStage);                 // 0x4FCCD0
  void RemoveStages();                                         // 0x4FCCF0
  void Write(CDataStream& rcStream);                           // 0x4FCD30
  void Read(CDataStream& rcStream);                            // 0x4FD090
  bool ReadOld(CDataStream& rcStream, unsigned int uVersion);  // 0x4FD470

  // passes the values in dwWhich on, or remembers them while locked (0x4FD3D0)
  void Changed(DWORD dwWhich) {
    if (m_pcTarget && dwWhich) {
      if (m_iLocks <= 0) {
        if (dwWhich & ceDiffuse)
          m_pcTarget->SetColor(&m_sData.m_sDiffuse, ceDiffuse);
        if (dwWhich & ceAmbient)
          m_pcTarget->SetColor(&m_sData.m_sAmbient, ceAmbient);
        if (dwWhich & ceSpecular)
          m_pcTarget->SetColor(&m_sData.m_sSpecular, ceSpecular);
        if (dwWhich & ceShininess)
          m_pcTarget->SetAmount(m_sData.m_wShininess, ceShininess);
        if (dwWhich & ceGlow) m_pcTarget->SetAmount(m_sData.m_wGlow, ceGlow);
        if (dwWhich & ceShineStrength)
          m_pcTarget->SetAmount(m_sData.m_wShineStrength, ceShineStrength);
      } else
        m_dwChanged |= dwWhich;
    }
  }

  SData m_sData;                      // +0x0C
  IGfxMatTarget* m_pcTarget;          // +0x20
  int m_iLocks;                       // +0x24
  DWORD m_dwChanged;                  // +0x28
  unsigned int m_uNumber;             // +0x2C its place in the model
  CVarArray<CGfxMatStage> m_cStages;  // +0x30
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CGfxMatSizeCheck
    [sizeof(CGfxMat) == 0x44u && sizeof(CGfxMatStage) == 0x3Cu ? 1 : -1];
#endif

#endif
