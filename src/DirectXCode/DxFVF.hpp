// Vertices in a flexible vertex format, with their indices (original:
// D:\dv\aoa\Src\DirectXCode\DxFVF.cpp, 0x52a5f0-0x52c7bf). The class name is a
// placeholder (the original names a pointer to one "pcFVF").
#ifndef DXFVF_HPP
#define DXFVF_HPP

#include <math.h>
#include <d3d.h>
#include "../UtilCode/Rect.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/GfxMatrix.hpp"
#include "../GfxCode/GfxColor.hpp"

class CGfxBox;

// Element types of arrays in AoA_Gfx.hpp. Only their size matters so far: each
// one gets its own CVarArray<T>::Remove (0x41ea50, 0x441c10, 0x441ce0).
struct SGfxElem41ea50 { DWORD m_dw; };
struct SGfxElem441c10 { WORD m_w; };
struct SGfxElem441ce0 { DWORD m_adw[3]; };

struct SFVFUV
{
    SFVFUV() {}
    SFVFUV(float fU, float fV) { u = fU; v = fV; }
    float u, v;
};

// 0x68 bytes; its destructor (out of line in AoA_Gfx) is 0x43a960.
class CGfxList
{
public:
    CGfxList();                                          // 0x52a5f0
    void operator=(const CGfxList& rcOther);             // 0x52a660

    // the vertex format
    static DWORD MakeFVF(bool bRHW, bool bDiffuse, bool bNormal, bool bSpecular, int iTexCount);   // 0x52a760
    void SetFVF(DWORD dwFVF);                            // 0x52a7d0
    void Setup(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount);        // 0x52a7e0
    void SetupStrip(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount);   // 0x52a880
    void SetupLines(bool bStrip, bool bRHW);             // 0x52a920
    bool HasDiffuse();                                   // 0x52a950
    bool HasTex();                                       // 0x52a960
    void SetPos(bool bPos, bool bRHW);                   // 0x52a970
    void SetNormal(bool bNormal);                        // 0x52a9c0
    void SetDiffuse(bool bDiffuse);                      // 0x52a9e0
    void SetTexCount(unsigned int uCount);               // 0x52aa00
    void ClearTex();                                     // 0x52aa60
    void Rebuild();                                      // 0x52aa80

    // new vertices and indices; without bKeep they replace the old ones
    WORD AddVertices(unsigned int uCount, bool bKeep);   // 0x52abd0 returns the first
    WORD* AddIndices(unsigned int uCount, bool bKeep);   // 0x52ad00
    void RemoveVertices(int iFirst, int iCount);         // 0x52ae20
    void RemoveIndices(int iFirst, int iCount);          // 0x52af20
    WORD MoveVertices(int iFrom, int iTo, int iCount, bool bFixIndices);   // 0x52b020
    WORD MoveIndices(int iFrom, int iTo, int iCount);    // 0x52b200

    // shapes; they return their first vertex
    WORD AddLine(const D3DVECTOR* pvEnd, DWORD dwEndColor, const D3DVECTOR* pvStart, DWORD dwStartColor);  // 0x52b330
    WORD Enable(bool bKeep);                             // 0x52b410 a rectangle
    WORD AddFrame(bool bKeep);                           // 0x52b4f0 a bevelled one
    void SetFramePosition(int iVertex, const RECT* prc, float fBevel, float fZ, float fRhw);   // 0x52b620
    WORD AddGrid(const CVector& rvCenter, const CVector& rvRight, const CVector& rvUp, const SFVFUV& rsSize, const SIZE& rcSegments);   // 0x52b740

    // vertex values
    void SetVertex(int iVertex, float fX, float fY, float fZ);                  // 0x52bdf0
    void SetVertex(int iVertex, const CVector& rvPos) { SetVertex(iVertex, rvPos.x, rvPos.y, rvPos.z); }   // 0x531c40
    void SetVertices(int iVertex, unsigned int uCount, const CVector* pvPos);   // 0x52be50
    void SetVertexRHW(int iVertex, float fX, float fY, float fZ, float fRhw);   // 0x52bf00
    void SetPosition(int iVertex, const SRect* prc, float fZ, float fRhw);       // 0x52bf60
    void SetTexRect(int iVertex, int iStage, const SRect* prc, float fWidth, float fHeight);   // 0x52c050
    void SetTexCoords(int iVertex, int iStage, const float* pfMin, const float* pfMax);       // 0x52c140
    void SetVertexColor(int iVertex, DWORD dwColor);     // 0x52c220
    void SetColor(int iVertex, int iCount, DWORD dwColor);   // 0x52c2a0
    void SetAllColors(const SGfxColor& rsColor);         // 0x52c340
    void SetVertexUV(int iVertex, unsigned int uIndex, float fU, float fV);     // 0x52c3c0
    void AddToBox(CGfxBox* pcBox);                       // 0x52c480
    void MakeCenters();                                  // 0x52c4f0 of the triangles

    void Draw(IDirect3DDevice7* piDevice, DWORD dwFlags);   // 0x52c5f0
    // draws iVertices vertices as iIndices indices (quads: 6 per 4)
    void DrawCount(IDirect3DDevice7* piDevice, int iVertices, int iIndices, DWORD dwFlags);   // 0x52c6c0

    unsigned int GetVertexCount()
    {
        return m_uStride != 0 ? m_cDataArray.GetCount() / m_uStride : 0;
    }
    unsigned int GetIndexCount() { return m_cIndices.GetCount(); }
    unsigned int GetStride() { return m_uStride; }
    DWORD GetContentFlags() { return m_uFlags; }
    // the parts of a vertex
    float* GetVertex(unsigned int uVertex) { return (float*)&m_cDataArray[m_uStride * uVertex]; }
    float* GetNormal(unsigned int uVertex) { return (float*)&m_cDataArray[m_uStride * uVertex + m_uNormalIndex]; }
    DWORD* GetDiffuse(unsigned int uVertex) { return &m_cDataArray[m_uStride * uVertex + m_uDiffuseIndex]; }
    DWORD* GetSpecular(unsigned int uVertex) { return &m_cDataArray[m_uStride * uVertex + m_uSpecularIndex]; }
    float* GetUV(unsigned int uVertex) { return (float*)&m_cDataArray[m_uStride * uVertex + m_uTex1Index]; }
    // drop the vertices; bFree frees the buffers too
    void Clear(bool bFree)              // 0x543080
    {
        if (bFree)
        {
            m_cDataArray.Remove(-1, -1);
            m_cIndices.Remove(-1, -1);
        }
        else
        {
            m_cDataArray.Empty();
            m_cIndices.Empty();
        }
    }
    void Reset() { Clear(true); }
    void Show(bool bShown) { m_bShown = bShown; }
    // drop the vertices but keep the buffers
    void Empty()
    {
        m_cDataArray.Empty();
        m_cIndices.Empty();
    }

    DWORD               m_dwBuiltFVF;   // +0x00 the one the offsets are for
    CVarArray<DWORD>    m_cDataArray;   // +0x04
    CVarArray<WORD>     m_cIndices;     // +0x18
    CVarArray<CVector>  m_cCenters;     // +0x2c of the triangles
    DWORD               m_uFlags;       // +0x40 the format
    unsigned int        m_uStride;      // +0x44 all of these in dwords
    unsigned int        m_uNormalIndex;    // +0x48
    unsigned int        m_uDiffuseIndex;   // +0x4c
    unsigned int        m_uSpecularIndex;  // +0x50
    unsigned int        m_uTex1Index;      // +0x54
    unsigned int        m_uTexSize;        // +0x58
    unsigned int        m_uVertexUVCount;  // +0x5c
    bool                m_bShown;           // +0x60
    bool                m_bUnk61;
    D3DPRIMITIVETYPE    m_ePrimType;    // +0x64
};

#endif
