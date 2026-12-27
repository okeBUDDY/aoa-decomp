// What a target window shows of its ship: the ship's systems that pass the
// window's filters (0x4C8780-0x4C9937). The log texts call a window a channel.
#ifndef TARGETWINDOW_HPP
#define TARGETWINDOW_HPP

#include "AoA_ShipSystem.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"

#define TARGETWINDOW_LAST_SYSTEMS 5u  // selected ones that it remembers

// In front of the settings that both kinds of target window write to a file.
#define TGTWIN_MAGIC 0x7873001Du
#define TGTWIN_VERSION 0x10001u

// What both kinds of window show
// ms between two points of the shield and damage graph
#define TGTWIN_GRAPH_STEP 350u
#define TGTWIN_MAX_SHOWN 9999.0f  // greater times and speeds are not shown
#define TGTWIN_EXACT_TIME 9.0f    // shorter times are shown with tenths
#define TGTVIEW_HALF_ANGLE 0.261799387799149f  // 15 degrees
#define TGTVIEW_FILL 0.8f                      // of the view
#define STEEP_DOT 0.7071f  // 45 degrees between the way to the target and up

// One system type a filter lets through.
struct SSystemTypeMask {
  SSystemTypeMask() {
    m_usType = 0u;
    m_usMask = 0u;
  }

  unsigned short m_usType;  // +0x00 ceSystem...
  unsigned short m_usMask;  // +0x02
};

// A set of system types (0x18 bytes).
class CSystemFilter {
 public:
  CSystemFilter();                                             // 0x4C8780
  void AddType(unsigned short usType, unsigned short usMask);  // 0x4C87B0
  // whether the type is in the set (iBit: 0, or a bit its mask must have)
  bool HasType(unsigned short usType, int iBit) {
    for (unsigned int i = 0u; i < m_cTypes.GetCount(); i++) {
      if (m_cTypes[i].m_usType == usType &&
          (iBit == 0 || (m_cTypes[i].m_usMask & (1u << iBit))))
        return true;
    }
    return false;
  }

  static unsigned int s_uNextId;        // 0x5DA060
  unsigned int m_uId;                   // +0x00
  CVarArray<SSystemTypeMask> m_cTypes;  // +0x04
};

typedef CLinkIDNode<CSystemFilter, unsigned int> CSystemFilterNode;

// The filters of a window.
// VTABLE: AOA_2_8_0 0x59DF10
class CSystemFilters {
 public:
  CSystemFilters();
  virtual ~CSystemFilters();  // 0x4C8830
  // the filter that lets a type through, or NULL
  CSystemFilter* FindFilter(int iType, int iBit);  // 0x4C8930

  int m_iChannel;  // +0x04
  CVarArray<DWORD>
      m_cSelected;  // +0x08 the systems selected last, newest first
  CLinkIDList<CSystemFilter> m_cFilters;  // +0x1C
};

// Vtables 0x59DF14 and 0x59DF18.
// VTABLE: AOA_2_8_0 0x59DF14 CSystemFilters
// VTABLE: AOA_2_8_0 0x59DF18 CLifeLinker
class CTargetWindow : public CSystemFilters, public CLifeLinker {
 public:
  CTargetWindow();           // 0x4C89A0
  virtual ~CTargetWindow();  // 0x4C8AB0
  // the shown systems changed (1: cleared, 2: updated)
  virtual void OnNotify(unsigned long dwOwnerId, unsigned long dwWhat,
                        unsigned long dwSubject);  // 0x4C8D50
  // they went away
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);  // 0x4C8CE0
  void SetSystems(CSceneObj* pcObj);       // 0x4C8F00
  void ListSystems(CSceneObj* pcSystems);  // inline in TargetWindow.cpp
  CShipSystem* GetSystem();                // 0x4C97C0 the first of m_cSystems
  // select the next system and move it to the front of the list
  CShipSystem* SelectNext(bool bUnused);  // 0x4C9320
  // the same for a system of the list; false if it isn't there
  bool Select(CShipSystem* pcSystem);  // 0x4C9580

  CSceneObj* m_pcSystems;                // +0x4C
  CPtrDataList<CShipSystem> m_cSystems;  // +0x50 the ones that pass the filters
};

#endif
