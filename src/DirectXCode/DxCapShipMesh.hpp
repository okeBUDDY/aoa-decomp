// The Direct3D object of a capital ship: its model, the shields and other
// things at its placeholder items, and the warning before a collision
// (original: D:\dv\aoa\src\DirectXCode\DxCapShipMesh.cpp,
// 0x5210f0-0x522b70). Placeholder names, except the file's, pcShieldG,
// pcShieldM and pcDyMesh.
#ifndef DXCAPSHIPMESH_HPP
#define DXCAPSHIPMESH_HPP

#include "DxObj.hpp"
#include "DxWin.hpp"
#include "DxPoster.hpp"
#include "DxDynamicMeshMgr.hpp"
#include "GfxDummy.hpp"

class CSceneObj;

// VTABLE: AOA_2_8_0 0x59f114
class CDxCapShipMesh : public CDxObj
{
public:
    // the kinds of placeholder item that get something here
    enum { ceDummyShield = 4, ceDummyObj = 10 };
    enum { ceShieldTime = 1000, ceWarningTime = 2500 };     // in milliseconds

    // a shield, seen for a second after it was hit
    struct SShield                                  // 0x20 bytes
    {
        SShield()
        {
            m_pcMesh = NULL;
            m_dwTime = 0;
        }
        DWORD GetAge(DWORD dwNow) const { return dwNow - m_dwTime; }
        // fades from 120 to nothing over dwMax
        BYTE GetAlpha(DWORD dwNow, DWORD dwMax) const { return (BYTE)(120 - (dwNow * 120 - m_dwTime * 120) / dwMax); }
        void SetTime(DWORD dwTime) { m_dwTime = dwTime; }

        CDxDynamicMesh* m_pcMesh;       // +0x00
        CVector         m_vHit;         // +0x04
        DWORD           m_dwTime;       // +0x10 of the hit
        float           m_fRadius;      // +0x14
        float           m_fRange;       // +0x18 of the light
        float           m_fLight;       // +0x1c the warning's
    };

    // something with vertices of its own that is drawn with the ship
    struct SPart
    {
        SPart();

        DWORD    m_adwUnk00[3];
        CGfxList m_cList;               // +0x0c
    };

    CDxCapShipMesh();                               // 0x5210f0
    virtual ~CDxCapShipMesh();                      // 0x521240
    virtual int GetKind() { return 1; }            // 0x521210
    virtual void Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj, DWORD dwFlags);   // 0x522920
    virtual void OnFrame(DWORD dwView);            // 0x5214c0 a new frame

    // fNear goes from 0, at the shield, to 1
    void WarnCollision(CGfxItemBase* pcItem, const CVector* pvPos, float fNear);    // 0x5218b0
    void SetShip(CSceneObj* pcSystems, CGfxObj* pcObj);                             // 0x521ca0
    void OnHit(DWORD dwTime, DWORD dwUnused, SGfxHit* psHit);   // 0x521ef0
    void BuildDummies();                            // 0x522180

    int GetWarningItem() { return m_iWarningItem; }
    CDxMatMgr* GetMatMgr() { return m_pcMatMgr; }
    void ClearShip()
    {
        m_cParts.RemoveAll();
        m_cUnk2ac.RemoveAll();
        m_pcSystems = NULL;
        m_pcObj = NULL;
    }

    CSceneObj*    m_pcSystems;          // +0xc0
    CGfxObj*           m_pcObj;         // +0xc4
    CDxFVFBlock        m_cBlock;        // +0xc8
    CDxPoster          m_cPoster;       // +0x170
    CDxDynamicMeshMgr  m_cMeshMgr;      // +0x20c
    CSimpleVarArray<SShield> m_cShields;    // +0x260
    unsigned int       m_uWarningId;    // +0x274 the number of its mesh
    int                m_iWarningItem;  // +0x278 the shield it is for
    SShield            m_sWarning;      // +0x27c the light on it
    CLinkIDList<SPart> m_cParts;        // +0x29c
    CLinkIDList<SPart> m_cUnk2ac;
    DWORD              m_dwUnk2bc;
    CStr               m_cUnk2c0;
};

typedef char CDxCapShipMeshSizeCheck[sizeof(CDxCapShipMesh) == 0x2cc && sizeof(CDxCapShipMesh::SShield) == 0x20 ? 1 : -1];

#endif
