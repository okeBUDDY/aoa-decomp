#ifndef RESMGR_HPP
#define RESMGR_HPP
// Resource cache (0x5E4200): loads a named resource. Names from use.
#include "LifeLinker.hpp"
#include "LinkList.hpp"
#include "PtrDList.hpp"
#include "Str.hpp"
#include "TextLengths.hpp"

// An object type from the object database.
class CSceneObj;  // AoA_SceneObj.hpp

// What an ID in the database's index stands for
#define ITEMID_OBJECT 0x4000u  // a CSceneObj
#define ITEMID_SYSTEM 0x8000u  // a CShipSystem

// The extensions that name the kind of a record in a data file.
#define ODBEXT_SCENEOBJ "Sco"
#define ODBEXT_GFXOBJ "Gob"
#define ODBEXT_MISSION "Msn"
#define ODBEXT_SHIPSYSTEM "Shs"

// The kinds of record the object database holds.
enum {
  ODBTYPE_SCENEOBJ = 0xDB00,  // a CSceneObj
  ODBTYPE_GFXOBJ,             // a CGfxObj
  ODBTYPE_MISSION,            // a CMission
  ODBTYPE_SHIPSYSTEM          // a CShipSystem
};
enum {
  ODBLINK_CHANGED = 0xDB850001u
};  // what the links hear when a record is added or all go

// One record of the object database (the name is the original's, from a log
// text).
struct SOdbRecord {
  SOdbRecord(unsigned int uId) {
    m_iType = 0;
    pcVoidUnionPtr = NULL;
    m_uId = uId;
  }
  ~SOdbRecord();                           // 0x4CDE70
  void Clear();                            // 0x4CDEE0 delete the object
  void Read(class CDataStream& rcStream);  // 0x4CDF80
  void Write(
      class CDataStream& rcStream);  // called by nothing, so not in the exe

  class CSceneObj* GetSceneObj() { return m_pcSceneObj; }
  class CGfxObj* GetGfxObj() { return m_pcGfxObj; }
  class CShipSystem* GetSystem() { return m_pcSystem; }

  int m_iType;         // +0x00 ODBTYPE_*
  CStr m_cName;        // +0x04
  CStr m_cFile;        // +0x10 the data file it is in
  unsigned int m_uId;  // +0x1C
  union                // +0x20 the object, NULL until it is loaded
  {
    void* pcVoidUnionPtr;
    class CSceneObj* m_pcSceneObj;
    class CGfxObj* m_pcGfxObj;
    class CMission* m_pcMission;
    class CShipSystem* m_pcSystem;
  };
};

// An entry of the "DataBaseIndex" table.
struct SOdbIndexEntry {
  char m_acName[OBJECT_NAME_LEN];  // +0x00
  unsigned int m_uId;              // +0x40 bit 14 marks types, bit 15 systems
};

// Told of every record that is added.
class IOdbListener {
 public:
  virtual void OnClose() = 0;
  virtual void OnRecord(int iType, const char* pcName, void* pcObj) = 0;
};

// VTABLE: AOA_2_8_0 0x59DF2C
class CResMgr : public CLifeLinker {
 public:
  CResMgr();           // 0x4CE340
  virtual ~CResMgr();  // 0x4CE3E0
  // Finds a CGfxObj. That it returns void* shows in
  // CDxCapShipMesh::BuildDummies of 2.9.2, which only fits with the casts of
  // its callers.
  void* FindGfxObj(const char* pcName);  // 0x4CF410
  void* FindGfxObj(const char* pcName, int iUnused);
  // the names of the fighters in an object database
  void GetFighterNames(CVarArray<CStr>* pcNames,
                       const char* pcDataBase);  // 0x4CEEC0
  CSceneObj* FindObjType(const char* pcName);    // 0x4CF160
  // by the id of the name table: bit 14 marks types, bit 15 systems
  CSceneObj* FindObjType(unsigned int uId);           // 0x4CF3C0
  class CShipSystem* FindSystem(const char* pcName);  // 0x4CF670
  class CShipSystem* FindSystem(unsigned int uId);    // 0x4CF8D0

  // from 2.9.2 on: step through the object types; NULL behind the last one
  CSceneObj* GetFirstObjType();
  CSceneObj* GetNextObjType();
  void LoadDataFile(const char* pcFile);  // called by nothing

  // find or make a record; bCreate also makes its object
  SOdbRecord* AddRecord(bool bCreate, int iType, unsigned int uSysType,
                        const char* pcName);  // 0x4CE660
  // the type rcName's extension stands for, which is cut off; 0 if there is
  // none
  int GetType(CStr& rcName);  // 0x4CE8E0
  // the open data file, reading its directory the first time
  class CDataHandler* GetDataHdlr(CStr cFile);          // 0x4CEB20
  class CDataHandler* GetDataHdlr(const char* pcFile);  // 0x4CEE20

  // the record of a type with that name, or NULL
  SOdbRecord* FindRecord(int iType, const char* pcName) {
    for (CLinkIDNode<SOdbRecord, unsigned int>* pcNode =
             m_cRecords.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      SOdbRecord* psRecord = pcNode->m_pcItem;
      if (psRecord->m_iType == iType &&
          psRecord->m_cName.Compare(pcName, false))
        return psRecord;
    }
    return NULL;
  }
  SOdbRecord* FindRecordWild(int iType, const char* pcName) {
    for (CLinkIDNode<SOdbRecord, unsigned int>* pcNode =
             m_cRecords.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      SOdbRecord* psRecord = pcNode->m_pcItem;
      if (psRecord->m_iType == iType &&
          psRecord->m_cName.CompareWild(pcName, false))
        return psRecord;
    }
    return NULL;
  }
  void RemoveRecords() { m_cRecords.RemoveAll(); }
  SOdbRecord* NewRecord(unsigned int& ruId) {
    return m_cRecords.AddNode(ruId)->m_pcItem;
  }
  void AddDataHdlr(class CDataHandler* pcDataHdlr, const CStr& rcFile) {
    m_cHandlers.Add(pcDataHdlr, rcFile, true);
  }
  static void AddExt(CStr& rcName, const char* szExt) {
    rcName += '.';
    rcName += szExt;
  }
  // give rcName the extension szExt
  void SetExt(CStr& rcName, const char* szExt);

  CLinkIDList<SOdbRecord, unsigned int> m_cRecords;  // +0x20
  CVarArray<IOdbListener*> m_cListeners;             // +0x30
  CPtrIDList<class CDataHandler, CStr>
      m_cHandlers;  // +0x44 the open data files, by name
  // +0x54 where the search for the next record of a type goes on (from 2.9.2 on
  // GetNextObjType, up to 2.7.1 five more)
  CLinkIDNode<SOdbRecord, unsigned int>* m_pcObjTypeNode;
  // +0x58 the type of ship system that such a search is for, -1 for any; read
  // by GetNextSystem up to 2.7.1
  int m_iStepSystemType;
  bool m_bClosing;             // +0x5C no notices while the records go
  unsigned int m_uIndexCount;  // +0x60
  SOdbIndexEntry* m_psIndex;   // +0x64
};

extern CResMgr g_cResMgr;  // 0x5E4200

#endif
