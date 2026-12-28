// Formation.hpp: the places of the ships that fly in one group (new in 2.9.2,
// a member of SMissionGroup).
#ifndef FORMATION_HPP
#define FORMATION_HPP

#include "GfxMatrix.hpp"
#include "IndexList.hpp"

// between the places: to the side, down and back; first before SetLayout
#define FORMATION_SIDE 500.0f
#define FORMATION_DOWN 350.0f
#define FORMATION_BACK 800.0f
#define WIDE_SIDE 800.0f
#define WIDE_DOWN 500.0f
#define WIDE_BACK 800.0f
#define WEDGE_SIDE 250.0f
#define WEDGE_DOWN 0.0f
#define WEDGE_BACK 300.0f
#define FOURS_GROUP_SIZE 4u  // ships in a group of ceLayoutFours

#define FORMATION_LEADER_PLACE 1u  // the first number that is given out

class CFormation {
 public:
  // how the ships stand behind the leader
  enum ELayout {
    ceLayoutWedge = 0,      // two rows that spread out, close together
    ceLayoutWideWedge = 1,  // the same with more room
    ceLayoutFours = 2       // groups of four, one in each quarter
  };
  struct SPlace {
    CVector m_vOffset;  // +0x00 from the leader, in the leader's axes
    bool m_bFree;       // +0x0C the ship that had it is gone
  };

  CFormation();
  // the offset of a place, none for a number that is not in use
  const CVector& GetOffset(unsigned int uPlace);
  // takes another layout and moves all places
  void SetLayout(int iLayout);
  // a place for one more ship
  unsigned int AddShip();

 private:
  void SetOffset(SPlace* psPlace, unsigned int uIndex);

  int m_iLayout;       // +0x00 ELayout
  CVector m_vSpacing;  // +0x04 from one row to the next: aside, down, back
  CIndexList<SPlace> m_cPlaces;  // +0x10
};

#endif
