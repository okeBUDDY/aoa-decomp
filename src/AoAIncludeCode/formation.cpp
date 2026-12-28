#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\formation.cpp"
#endif
// formation.cpp: the places of the ships of a group (new in 2.9.2).
#include <d3d.h>
#include <math.h>

#include "LogFile.hpp"

#include "Formation.hpp"

#if AOA_VERSION >= AOA_2_9_2
#define FORMATION_SIDE 500.0f
#define FORMATION_DOWN 350.0f
#define FORMATION_BACK 800.0f
#define WIDE_SIDE 800.0f
#define WIDE_DOWN 500.0f
#define WIDE_BACK 800.0f
#define WEDGE_SIDE 250.0f
#define WEDGE_DOWN 0.0f
#define WEDGE_BACK 300.0f
#define SHIPS_PER_ROW 2u  // of the wedge
#define SHIPS_PER_FOUR 4u

// SYNTHETIC: AOA_2_9_2 0x4B5D80
// $E
// GLOBAL: AOA_2_9_2 0x5E7748
static CVector s_vNoOffset(0.0f, 0.0f, 0.0f);

// FUNCTION: AOA_2_9_2 0x4B5DA0
// ??0CFormation@@QAE@XZ
CFormation::CFormation() {
  m_iLayout = ceLayoutWedge;
  m_vSpacing.Set(FORMATION_SIDE, FORMATION_DOWN, FORMATION_BACK);
  m_cPlaces.SkipFirst();
}

// FUNCTION: AOA_2_9_2 0x4B5E90
// ?GetOffset@CFormation@@QAEABVCVector@@I@Z
const CVector& CFormation::GetOffset(unsigned int uPlace) {
  if (m_cPlaces.IsUsed(uPlace)) return m_cPlaces[uPlace]->m_vOffset;
  return s_vNoOffset;
}

// FUNCTION: AOA_2_9_2 0x4B5EC0
// ?SetLayout@CFormation@@QAEXH@Z
void CFormation::SetLayout(int iLayout) {
  m_iLayout = iLayout;
  if (m_iLayout != ceLayoutWedge) {
    m_vSpacing.Set(WIDE_SIDE, WIDE_DOWN, WIDE_BACK);
  } else {
    m_vSpacing.Set(WEDGE_SIDE, WEDGE_DOWN, WEDGE_BACK);
  }
  unsigned int uIndex = FORMATION_LEADER_PLACE;
  for (SPlace* psPlace = m_cPlaces.GetFirst(); psPlace;
       psPlace = m_cPlaces.GetNext())
    SetOffset(psPlace, uIndex++);
}

// FUNCTION: AOA_2_9_2 0x4B5F70
// ?AddShip@CFormation@@QAEIXZ
unsigned int CFormation::AddShip() {
  for (SPlace* psPlace = m_cPlaces.GetFirst(); psPlace;
       psPlace = m_cPlaces.GetNext())
    if (psPlace->m_bFree) return m_cPlaces.m_uCurrent;
  unsigned int uPlace;
  psPlace = m_cPlaces.AddNew(&uPlace);
  psPlace->m_bFree = false;
  SetOffset(psPlace, uPlace);
  return uPlace;
}

// FUNCTION: AOA_2_9_2 0x4B6010
// ?SetOffset@CFormation@@AAEXPAUSPlace@1@I@Z
void CFormation::SetOffset(SPlace* psPlace, unsigned int uIndex) {
#line 72
  AOA_ASSERT(uIndex > 0);
  if (m_iLayout == ceLayoutWideWedge || m_iLayout == ceLayoutWedge) {
    float fRow = (float)(uIndex / SHIPS_PER_ROW);
    psPlace->m_vOffset.z = -(fRow * m_vSpacing.z);
    psPlace->m_vOffset.y = -(fRow * m_vSpacing.y);
    // the odd ones to the left
    psPlace->m_vOffset.x =
        0u != (uIndex & 1u) ? -(fRow * m_vSpacing.x) : fRow * m_vSpacing.x;
  } else if (m_iLayout == ceLayoutFours) {
    unsigned int uRow = (uIndex + 2u) / SHIPS_PER_FOUR;
    float fSide = (uIndex & 1u) == 0u ? 1.0f : -1.0f;
    float fDown = (uIndex & 2u) == 0u ? -1.0f : 1.0f;
    float fRow = (float)uRow;
    psPlace->m_vOffset.z = -(fRow * m_vSpacing.z);
    psPlace->m_vOffset.y = fRow * m_vSpacing.y * fDown;
    psPlace->m_vOffset.x = fRow * m_vSpacing.x * fSide;
  }
}

// TEMPLATE: AOA_2_9_2 0x4B6100
// ??1?$CIndexList@USPlace@CFormation@@@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4B61D0
// ?AddNew@?$CIndexList@USPlace@CFormation@@@@QAEPAUSPlace@CFormation@@PAI_N@Z
#endif
