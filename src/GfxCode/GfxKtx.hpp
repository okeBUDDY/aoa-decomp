// The node of a model: where it is, which node it hangs on and its key frames
// (original: D:\dv\aoa\Src\GfxCode\GfxKtx.cpp, 0x4fae70-0x4fc4cf). Placeholder
// names, except m_eNodeType, EType and pcNode.
#ifndef GFXKTX_HPP
#define GFXKTX_HPP

#include <math.h>
#include "VarArray.hpp"
#include "GfxMatrix.hpp"

class CDataStream;

#define KTX_NO_NODE        0xffff

// A key frame (0xb4 bytes).
struct SGfxKey
{
    SGfxKey() { memset(this, 0, sizeof(SGfxKey)); }

    DWORD   m_dwTime;       // +0x00
    DWORD   m_dwUnk04;
    DWORD   m_dwUnk08;
    CVector m_vPos;         // +0x0c
    CVector m_vScale;       // +0x18
    float   m_fRotX;        // +0x24 a quaternion
    float   m_fRotY;
    float   m_fRotZ;
    float   m_fRotW;        // +0x30
    BYTE    m_abUnk34[0x80];
};

// A key frame in the first file format (0x30 bytes).
struct SGfxOldKey
{
    DWORD   m_dwTime;       // +0x00
    DWORD   m_dwUnk04;
    DWORD   m_dwUnk08;
    CVector m_vScale;       // +0x0c
    CVector m_vPos;         // +0x18
    float   m_afUnk24[3];
};

// VTABLE: AOA_2_8_0 0x59ece8
class CGfxKtx
{
public:
    // what kind of item the node belongs to (the names are placeholders)
    enum EType
    {
        ceNodeDummy = 0,
        ceNodeMesh  = 1,
        ceNodeLight = 2,
        ceNodeBox   = 3,
        ceNodeObj   = 4,
        ceNodeNone  = 5
    };

    CGfxKtx(EType eType);                       // 0x4fae70
    virtual ~CGfxKtx();                         // 0x4faf40
    // moves the frame on to dwTime; false when it is there already
    virtual bool SetTime(DWORD dwTime);         // 0x4faf70, slot 1
    void SetPos(float fX, float fY, float fZ);  // 0x4fafa0
    void SetPos(const SGfxKey& rsKey) { SetPos(rsKey.m_vPos); }     // to a key frame's position
    void SetPos(const D3DVECTOR& rvPos) { SetPos(rvPos.x, rvPos.y, rvPos.z); }   // 0x4fbb00
    // the axes, and with bPos the position
    void SetMatrix(CMatrix* pcMatrix, bool bPos);   // 0x4fafd0
    // empty in the exe (0x4010f0, folded)
    void SetAxes(const class CMatrix3& rcAxes);
    const CVector& GetPos() const { return (const CVector&)m_cFrame.m_vPos; }
    CVector GetOffset(const CGfxKtx* pcFrom) const { return GetPos() - pcFrom->GetPos(); }
    CMatrix* GetMatrix() { return &m_cFrame; }
    void SetParent(CGfxKtx* pcNode);            // 0x4fb010
    void Copy(const CGfxKtx& rcOther);          // 0x4fb060
    void Write(CDataStream& rcStream);          // 0x4fb190
    void Read(CDataStream& rcStream);           // 0x4fb640
    void SetKeyCount(unsigned int uKeys) { m_cKeys.Set(uKeys, NULL); }
    void ClearKeys() { m_cKeys.Fill(0); }
    void ReadOld(CDataStream& rcStream, unsigned int uVersion);   // 0x4fbbc0

    EType              m_eNodeType;     // +0x04
    unsigned int             m_uId;           // +0x08
    unsigned int             m_uParentId;     // +0x0c
    EType              m_eParentType;   // +0x10
    DWORD              m_dwTime;        // +0x14 of the last SetTime
    CGfxKtx*           m_pcParent;      // +0x18
    unsigned int             m_uUnk1c;
    CVarArray<SGfxKey> m_cKeys;         // +0x20
    DWORD              m_dwUnk34;       // 30
    DWORD              m_dwUnk38;
    DWORD              m_dwUnk3c;
    CVector            m_vPivot;        // +0x40
    CModelFrame        m_cFrame;        // +0x4c
    CVector            m_vVelocity;     // +0xd0
};

typedef char CGfxKtxSizeCheck[sizeof(CGfxKtx) == 0xdc ? 1 : -1];

#endif
