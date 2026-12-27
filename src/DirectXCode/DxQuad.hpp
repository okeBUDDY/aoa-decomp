// Pictures that turn towards the camera, each a rectangle in a shared vertex
// list (0x53ce70-0x53dcb1; the original's file name is unknown). All names are
// placeholders.
#ifndef DXQUAD_HPP
#define DXQUAD_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "Str.hpp"
#include "GfxMatrix.hpp"
#include "GfxColor.hpp"

// Writes its vertices into a shared list when asked.
// VTABLE: AOA_2_8_0 0x59f20c
class IDxFVFSource
{
public:
    // uFirstIndex is the value that the indices count from; the numbers of
    // vertices and indices written go to the last two. False when the list has
    // no room for them.
    virtual bool Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex, WORD wBase,
                      WORD* pwVertices, WORD* pwIndices) = 0;
};

// VTABLE: AOA_2_8_0 0x59f514
class CDxQuad : public IDxFVFSource
{
public:
    enum EShape
    {
        ceRectangle = 0,
        cePyramid   = 1         // with its top 25 units along m_vDir
    };

    struct SSize
    {
        void Set(float fWidth, float fHeight)
        {
            m_fWidth = fWidth;
            m_fHeight = fHeight;
        }

        float m_fWidth;
        float m_fHeight;
    };

    bool IsDrawn() const { return m_bShown && m_bVisible; }
    CDxQuad();                                      // 0x53ce70
    virtual ~CDxQuad();                             // 0x53cf90
    virtual bool Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex, WORD wBase,
                      WORD* pwVertices, WORD* pwIndices);       // 0x53d6e0

    void SetAxes(const CVector& rvRight, const CVector& rvUp);  // 0x53d010
    void SetUV(const SFVFUV& rsMin, const SFVFUV& rsMax);       // 0x53d050
    void SetSize(float fWidth, float fHeight)
    {
        m_sSize.Set(fWidth, fHeight);
    }
    void SetSizeRange(float fMin, float fMax)
    {
        m_fMinSize = fMin;
        m_fMaxSize = fMax;
    }
    void SetSpin(float f) { m_fSpin = f; }
    void SetPos(float fX, float fY, float fZ) { m_vPos.Set(fX, fY, fZ); }
    void SetColor(const SGfxColor& rsColor) { m_sColor = rsColor; }
    // the same, expanded inline
    void SetPart(const SFVFUV& rsMin, const SFVFUV& rsMax)
    {
        m_sMinUV = rsMin;
        m_sMaxUV = rsMax;
        m_bPart = rsMin.u != 0.0f || rsMin.v != 0.0f || rsMax.u != 1.0f || rsMax.v != 1.0f;
    }
    // works out size and place for a view; false when it can't be seen
    bool Update(CDx7Api::SView* psView, CFrame* pcFrame);       // 0x53d0c0

    unsigned int m_uId;             // +0x04
    DWORD     m_dwUnk08;
    CStr      m_cName;              // +0x0c
    float     m_fSpin;              // +0x18 radians a second
    float     m_fAngle;             // +0x1c
    float     m_fMinSize;           // +0x20 on the screen
    float     m_fMaxSize;           // +0x24
    EShape    m_eShape;             // +0x28
    unsigned int m_uBlock;          // +0x2c its part of the shared lists
    DWORD     m_dwTexture;          // +0x30
    bool      m_bStands;            // +0x34 the position is the lower edge's
    bool      m_bTurns;             // +0x35 towards the camera
    bool      m_bUpright;           // +0x36 as the camera is
    SSize     m_sSize;              // +0x38
    CVector   m_vPos;               // +0x40
    CVector   m_vRight;             // +0x4c
    CVector   m_vUp;                // +0x58
    CVector   m_vDir;               // +0x64
    SFVFUV    m_sMinUV;             // +0x70
    SFVFUV    m_sMaxUV;             // +0x78
    bool      m_bPart;              // +0x80 shows a part of the picture
    bool      m_bVisible;           // +0x81
    bool      m_bShown;             // +0x82
    float     m_fDist;              // +0x84 to the camera
    CVector   m_vToQuad;            // +0x88 from the camera
    SGfxColor m_sColor;             // +0x94
    float     m_fDrawnWidth;        // +0x98
    float     m_fDrawnHeight;       // +0x9c
    CMatrix   m_cPlace;             // +0xa0
};

typedef char CDxQuadSizeCheck[sizeof(CDxQuad) == 0xe0 ? 1 : -1];

#endif
