// The points of space around the own ship that are in view, on a grid
// (AoA_Grid.cpp). The class name is a placeholder.
#ifndef AOA_GRID_HPP
#define AOA_GRID_HPP

#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/GfxMatrix.hpp"

struct SShipState;

// 0x68 bytes
class CGridView
{
public:
    CGridView();                                         // 0x443b20
    ~CGridView();                                        // 0x443b60
    void SetGranularity(unsigned int uGranularity);      // 0x443bd0 points along each side
    void SetInterval(long lInterval);                    // 0x443c70 the distance between two
    void SetWidth(int iWidth);                           // 0x443c80
    void SetHeight(int iHeight);                         // 0x443ca0
    CVector* FindPoints();                               // 0x443cc0 screen place and depth of each
    void SetView(SShipState* psView) { m_psView = psView; m_bChanged = true; }
    void SetViewDist(float fDist) { m_fViewDist = fDist; m_bChanged = true; }
    unsigned int GetMaxPoints() const { return m_uMaxPoints; }
    void AllocPoints()                                   // placeholder name
    {
        m_cUnk40.SetSize(m_uMaxPoints);
        m_cPoints.SetSize(m_uMaxPoints + 1);
    }

    bool         m_bChanged;                             // +0x00
    float        m_fViewDist;                            // +0x04 copy of the 3D surface's
    unsigned int m_uMaxPoints;                           // +0x08
    unsigned int m_uGranularity;                         // +0x0c
    int          m_iWidth;                               // +0x10
    int          m_iHeight;                              // +0x14
    int          m_iHalfWidth;                           // +0x18
    int          m_iHalfHeight;                          // +0x1c
    long         m_lSize;                                // +0x20 of one side
    long         m_lHalfSize;                            // +0x24
    long         m_lInterval;                            // +0x28
    BYTE         m_abUnk2c[0xc];
    SShipState*  m_psView;                               // +0x38 the ship to look from
    unsigned int m_uPoints;                              // +0x3c in view
    CSimpleVarArray<CVector> m_cUnk40;                   // +0x40
    CSimpleVarArray<CVector> m_cPoints;                  // +0x54
};

#endif
