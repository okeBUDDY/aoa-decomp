// Direct3D materials and their list (original: D:\dv\aoa\Src\DirectXCode\DxMat.cpp,
// 0x535ae0-0x53644f). Placeholder names, except m_pcMgr.
#ifndef DXMAT_HPP
#define DXMAT_HPP

#include <string.h>
#include <d3d.h>
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/Str.hpp"
#include "../GfxCode/GfxMat.hpp"

class CDxMatMgr;

// A Direct3D colour from one with byte channels.
struct SDxColorValue : public D3DCOLORVALUE
{
    SDxColorValue(const SGfxColor& rsColor)
    {
        r = rsColor.m_ucRed * (1.0f / 255.0f);
        g = rsColor.m_ucGreen * (1.0f / 255.0f);
        b = rsColor.m_ucBlue * (1.0f / 255.0f);
        a = rsColor.m_ucAlpha * (1.0f / 255.0f);
    }
};

class CDxMat : public IGfxMatTarget
{
public:
    CDxMat()
    {
        m_pcMgr = NULL;
        m_bUnk14 = true;
        memset(&m_sMat, 0, sizeof(m_sMat));
        m_bChanged = true;
    }
    ~CDxMat();                                      // 0x535d10

    virtual void SetAmount(WORD wAmount, DWORD dwWhich);            // 0x535ca0
    virtual void SetColor(const SGfxColor* psColor, DWORD dwWhich); // 0x535ae0

    void SetDiffuse(const SGfxColor& rsColor);      // 0x535d90
    void SetAmbient(const SGfxColor& rsColor);      // 0x535e20
    void SetSpecular(const SGfxColor& rsColor)
    {
        m_sMat.specular = SDxColorValue(rsColor);
        m_bChanged = true;
    }
    // the diffuse colour, wPercent as bright
    void SetGlow(WORD wPercent)
    {
        float fScale = wPercent * 0.01f;
        D3DMATERIAL7* psMat = &m_sMat;
        psMat->emissive.r = fScale * psMat->diffuse.r;
        psMat->emissive.g = fScale * psMat->diffuse.g;
        psMat->emissive.b = fScale * psMat->diffuse.b;
        psMat->emissive.a = fScale * psMat->diffuse.a;
        m_bChanged = true;
    }
    static void SetValue(D3DCOLORVALUE& rs, float r, float g, float b, float a)
    {
        rs.r = r;
        rs.g = g;
        rs.b = b;
        rs.a = a;
    }
    void SetBlack()
    {
        SetValue(m_sMat.diffuse, 0.0f, 0.0f, 0.0f, 0.0f);
        SetValue(m_sMat.ambient, 0.0f, 0.0f, 0.0f, 0.0f);
        m_bChanged = true;
    }
    // an opaque gray
    void SetGray(BYTE ucGray)
    {
        D3DCOLORVALUE& sDiffuse = m_sMat.diffuse;
        sDiffuse.a = 1.0f;
        sDiffuse.r = ucGray * (1.0f / 255.0f);
        sDiffuse.g = ucGray * (1.0f / 255.0f);
        sDiffuse.b = ucGray * (1.0f / 255.0f);
        m_bChanged = true;
    }
    // makes it the device's material, unless it is already and bForce is off
    void Use(bool bForce);                          // 0x535eb0

    void SetMgr(CDxMatMgr* pcMgr);
    void ClearMgr(CDxMatMgr* pcMgr);

    CStr         m_cName;           // +0x04
    CDxMatMgr*   m_pcMgr;           // +0x10
    bool         m_bUnk14;
    bool         m_bChanged;        // +0x15 since it was last used
    D3DMATERIAL7 m_sMat;            // +0x18
};

typedef CLinkIDNode<CDxMat, unsigned int> CDxMatNode;

class CDxMatMgr : public CLinkIDList<CDxMat>
{
public:
    CDxMatMgr();                                    // 0x535f00
    ~CDxMatMgr();                                   // 0x535f20
    CDxMat* Add(const CStr& rcName);                // 0x536050
    void Remove(CDxMat* pcMat);                     // 0x536130

    CDxMatNode* m_pcCurrent;        // +0x10
    static unsigned int s_uNextID;  // 0x607844
};

typedef char CDxMatSizeCheck[sizeof(CDxMat) == 0x5c && sizeof(CDxMatMgr) == 0x14 ? 1 : -1];

#endif
