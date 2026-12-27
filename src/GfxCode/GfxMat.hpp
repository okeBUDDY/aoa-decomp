// Materials: colours, amounts and up to five texture stages (original:
// D:\dv\aoa\Src\GfxCode\GfxMat.cpp, 0x4fc980-0x4fdecf). Placeholder names,
// except lStage.
#ifndef GFXMAT_HPP
#define GFXMAT_HPP

#include "GfxItemBase.hpp"
#include "GfxColor.hpp"


// One texture of a material (0x3c bytes).
class CGfxMatStage : public CGfxNamed
{
public:
    // both as stored in the model file
    struct SData
    {
        WORD  m_wAmount;            // percent
        WORD  m_wUnk02;
        DWORD m_dwUnk04;
        DWORD m_dwUnk08;
    };
    struct STile
    {
        float m_fScaleX;
        float m_fSkewXY;
        float m_fSkewYX;
        float m_fScaleY;
        float m_fMinSize;
        bool  m_bBySize;
    };

    CGfxMatStage(const char* pcName = NULL);        // 0x4fd670
    ~CGfxMatStage();                                // 0x4fd700
    CGfxMatStage& operator=(const CGfxMatStage& rcOther)
    {
        m_cName = rcOther.m_cName;
        m_sData = rcOther.m_sData;
        m_dwType = rcOther.m_dwType;
        m_iIndex = rcOther.m_iIndex;
        m_sTile = rcOther.m_sTile;
        m_uUnk20 = rcOther.m_uUnk20;
        return *this;
    }
    bool IsFree() { return m_cName.m_pcStr == NULL || m_cName.m_pcStr[0] == '\0'; }
    void Write(CDataStream& rcStream);
    void Read(CDataStream& rcStream);               // 0x4fd710
    void ReadOld(CDataStream& rcStream, unsigned int uVersion);

    DWORD m_dwType;                 // +0x0c
    SData m_sData;                  // +0x10
    int   m_iIndex;                 // +0x1c
    unsigned int m_uUnk20;
    STile m_sTile;                  // +0x24
};

// Told when a value of a material changes.
class IGfxMatTarget
{
public:
    virtual void SetAmount(WORD wAmount, DWORD dwWhich) = 0;
    virtual void SetColor(const SGfxColor* psColor, DWORD dwWhich) = 0;
};

class CGfxMat : public CGfxNamed
{
public:
    enum EChange
    {
        ceColor16  = 0x01,
        ceColor12  = 0x02,
        ceColor1a  = 0x04,
        ceAmount10 = 0x08,
        ceAmount0c = 0x10,
        ceAmount0e = 0x20,
        ceAll      = -1
    };

#pragma pack(push, 1)
    // as stored in the model file
    struct SData
    {
        SData() { m_wAmount0c = 0; m_wAmount0e = 0; m_wAmount10 = 0; }

        WORD      m_wAmount0c;
        WORD      m_wAmount0e;
        WORD      m_wAmount10;
        SGfxColor m_sColor12;
        SGfxColor m_sColor16;
        SGfxColor m_sColor1a;
        BYTE      m_ucUnk1e;
    };
#pragma pack(pop)

    CGfxMat(const char* pcName = NULL);                   // 0x4fc980
    ~CGfxMat();                                     // 0x4fca10
    void Copy(const CGfxMat& rcOther);              // 0x4fca90
    // a stage with the given name; a negative lStage takes the first unnamed one
    CGfxMatStage* SetStage(const char* pcName, long lStage);   // 0x4fcba0
    CGfxMatStage* FindStage(DWORD dwType);          // 0x4fcc90
    CGfxMatStage* GetStage(unsigned int uStage);    // 0x4fccd0
    void RemoveStages();                            // 0x4fccf0
    void Write(CDataStream& rcStream);              // 0x4fcd30
    void Read(CDataStream& rcStream);               // 0x4fd090
    bool ReadOld(CDataStream& rcStream, unsigned int uVersion);   // 0x4fd470

    // passes the values in dwWhich on, or remembers them while locked (0x4fd3d0)
    void Changed(DWORD dwWhich)
    {
        if (m_pcTarget && dwWhich)
        {
            if (m_iLocks <= 0)
            {
                if (dwWhich & ceColor16)
                    m_pcTarget->SetColor(&m_sData.m_sColor16, ceColor16);
                if (dwWhich & ceColor12)
                    m_pcTarget->SetColor(&m_sData.m_sColor12, ceColor12);
                if (dwWhich & ceColor1a)
                    m_pcTarget->SetColor(&m_sData.m_sColor1a, ceColor1a);
                if (dwWhich & ceAmount0c)
                    m_pcTarget->SetAmount(m_sData.m_wAmount0c, ceAmount0c);
                if (dwWhich & ceAmount10)
                    m_pcTarget->SetAmount(m_sData.m_wAmount10, ceAmount10);
                if (dwWhich & ceAmount0e)
                    m_pcTarget->SetAmount(m_sData.m_wAmount0e, ceAmount0e);
            }
            else
                m_dwChanged |= dwWhich;
        }
    }

    SData          m_sData;         // +0x0c
    IGfxMatTarget* m_pcTarget;      // +0x20
    int            m_iLocks;        // +0x24
    DWORD          m_dwChanged;     // +0x28
    unsigned int   m_uUnk2c;
    CVarArray<CGfxMatStage> m_cStages;   // +0x30
};

typedef char CGfxMatSizeCheck[sizeof(CGfxMat) == 0x44 && sizeof(CGfxMatStage) == 0x3c ? 1 : -1];

#endif
