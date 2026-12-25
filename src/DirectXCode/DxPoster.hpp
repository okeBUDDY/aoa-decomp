// The camera-facing pictures of an object (original:
// D:\dv\aoa\src\DirectXCode\DxPoster.cpp, 0x53dcc0-0x53e9e7). Placeholder
// names, except psGroup.
#ifndef DXPOSTER_HPP
#define DXPOSTER_HPP

#include "DxQuad.hpp"
#include "DxFVFGroupMgr.hpp"
#include "../UtilCode/IndexList.hpp"
#include "../UtilCode/RadixSort.hpp"

class CGfxDummy;

// Pictures with the same texture.
struct SDxPosterGroup
{
    CStr         m_cName;               // +0x00 of the texture
    unsigned int m_uId;                 // +0x0c
    DWORD        m_dwTexture;           // +0x10
};

class CDxPoster
{
public:
    CDxPoster();                        // 0x53dcc0
    ~CDxPoster();                       // 0x53dd50

    // the group with that number, or else with that name; with bAdd a new one
    // if there is none
    SDxPosterGroup* FindGroup(unsigned int uId, const char* pcName, bool bAdd);     // 0x53de30
    CDxQuad* Add(const char* pcName, const char* pcTexture, DWORD dwUnused);        // 0x53df20
    CDxQuad* AddDummy(CGfxDummy* pcDummy);                      // 0x53e190
    CDxQuad* GetQuad(unsigned int uId) { return uId ? m_cQuads.Get(uId) : NULL; }
    static SDxTexFrame* GetFrame(DWORD dwTexture) { return g_pDx7Api->m_pImageMgr->Find(dwTexture, 0); }
    void Clear();                                               // 0x53e5a0
    void Show(unsigned int uQuad, bool bShown);                 // 0x53e630
    void Update(CDx7Api::SView* psView, CFrame* pcFrame);       // 0x53e670

    void Draw(IDirect3DDevice7* piDevice, DWORD dwFlags);       // 0x565840 empty, the shared lists draw them

    CVarArray<SDxPosterGroup> m_cGroups;    // +0x00
    DWORD               m_dwFrame;          // +0x14 of the last Update
    CVector             m_vUnk18;
    CVector             m_vUnk24;
    DWORD               m_dwUnk30;
    bool                m_bChanged;         // +0x34
    CIndexList<CDxQuad> m_cQuads;           // +0x38 by their number less one
    CRadixSort          m_cOrder;           // +0x68

    static unsigned int s_uNextGroup;       // 0x5de354
    static bool         s_bFrozen;          // 0x607850
};

#endif
