// The lines and smoke strips that ships and missiles leave behind (original:
// D:\dv\aoa\src\DirectXCode\DxTrails.cpp, 0x55de10-0x55eb70). The class name is
// a placeholder (after the file).
#ifndef DXTRAILS_HPP
#define DXTRAILS_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "../GfxCode/GfxLinePath.hpp"
#include "../UtilCode/LinkList.hpp"

class CGameShip;

// The trail of one point of a ship. Placeholder names except psTrailInfo's.
struct STrailInfo
{
    enum { KIND_LINE, KIND_SHIP };

    bool Is(CGameShip* pcShip, const CVector& rvOffset) { return m_pcShip == pcShip && m_vOffset.x == rvOffset.x && m_vOffset.y == rvOffset.y && m_vOffset.z == rvOffset.z; }
    void SetLast(const CVector& rvPos, DWORD dwTime)
    {
        m_vLast = rvPos;
        m_dwLastTime = dwTime;
    }

    CGameShip*   m_pcShip;          // +0x00
    CGfxList     m_cLines;          // +0x04
    CGfxList     m_cStrip;          // +0x6c
    bool         m_bUnkd4;          // +0xd4
    CVector      m_vOffset;         // +0xd8 in the ship's frame
    CVector      m_vLast;           // +0xe4 where the point was
    DWORD        m_dwLastTime;      // +0xf0 and when
    bool         m_bReleased;       // +0xf4 its ship is gone
    DWORD        m_dwColor;         // +0xf8
    DWORD        m_dwLife;          // +0xfc ms until a point has faded
    CGfxLinePath m_cPath;           // +0x100
    int          m_iKind;           // +0x138 KIND_*
};

typedef CLinkIDNode<STrailInfo, unsigned int> CTrailNode;      // placeholder name

class CDxTrails
{
public:
    CDxTrails();                                            // 0x55de10

    void Add(CGameShip* pcShip, bool bUnk, const CVector& rvOffset);   // 0x55de30
    void Release(CGameShip* pcShip);                        // 0x55e050
    void Update(CDx7Api::SView* psView);                    // 0x55e090
    void LoadTexture();                                     // 0x55e780
    void Draw(IDirect3DDevice7* piDevice);                  // 0x55e7b0

    STrailInfo* Find(CGameShip* pcShip, const CVector& rvOffset)
    {
        CTrailNode* pcNode;
        for (pcNode = m_cTrails.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            STrailInfo* psInfo = pcNode->m_pcItem;
            if (psInfo->Is(pcShip, rvOffset))
                break;
        }
        return pcNode != NULL ? pcNode->GetItem() : NULL;
    }

    void SetLastTime(DWORD dwTime) { m_dwLastTime = dwTime; }

    DWORD                   m_dwTexture;    // +0x00
    DWORD                   m_dwLastTime;   // +0x04 of the last Update
    CLinkIDList<STrailInfo> m_cTrails;      // +0x08
};

#endif
