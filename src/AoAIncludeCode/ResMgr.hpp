#ifndef RESMGR_HPP
#define RESMGR_HPP
// Resource cache (0x5e4200): loads a named resource. Placeholder.
#include "../UtilCode/Str.hpp"
#include "../UtilCode/LifeLinker.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/PtrDList.hpp"

// An object type from the object database. Placeholder layout.
#define OBJCLASS_UNK5001 0x5001     // target windows show the systems of this class and the next (placeholder)
#define OBJCLASS_UNK5002 0x5002     // vessels of this class keep m_bUnk1d4 clear (placeholder)
#define OBJCLASS_POWER_POD   0x500a // what CAoAGame::PreProcessPodAttach adds to the ship
#define OBJCLASS_GUN_POD     0x500b
#define OBJCLASS_CANNON_POD  0x500c
#define OBJCLASS_ENERGY_POD  0x500f
#define OBJCLASS_ECM_POD     0x5013
#define OBJCLASS_SCANNER_POD 0x5014
#define OBJCLASS_SHIELD_POD  0x501a
#define OBJCLASS_MISSILE 0x5003     // the attachment type of missiles (0x5000-0x5005)
struct SObjTypeRec
{
    // the type's systems: a CObjectSystems with the same members at the same places
    class CObjectSystems* GetSystems() { return (class CObjectSystems*)this; }

    unsigned char m_abUnk000[0x58];
    CLifeLinker   m_cLinker;        // +0x58 mount slots holding this type link here
    unsigned char m_abUnk078[0xfc - 0x78];
    CStr          m_cName;          // +0xfc
    int           m_iClass;         // +0x108 OBJCLASS_*
    unsigned char m_abUnk10c[0x134 - 0x10c];
    CStr          m_cName2;         // +0x134
    CStr          m_cNation;        // +0x140
    unsigned char m_abUnk14c[0x158 - 0x14c];
    CStr          m_cModel;         // +0x158 what CResMgr::Load gets
    CStr          m_cTitle;         // +0x164 the name in its people's language
    int           m_iMaker;         // +0x170 where it was built, 1 to 20
};

// The kinds of record the object database holds.
enum
{
    ODBTYPE_SCENEOBJ = 0xdb00,          // "Sco" a CObjectSystems
    ODBTYPE_GFXOBJ,                     // "Gob" a CGfxObj
    ODBTYPE_MISSION,                    // "Msn" a CMission
    ODBTYPE_SHIPSYSTEM                  // "Shs" a CShipSystem
};
enum { ODBLINK_CHANGED = 0xdb850001 };  // what the links hear when a record is added or all go

// One record of the object database (the name is the original's, from a log text).
struct SOdbRecord
{
    SOdbRecord(unsigned int uId)
    {
        m_iType = 0;
        pcVoidUnionPtr = NULL;
        m_uId = uId;
    }
    ~SOdbRecord() { Clear(); }          // 0x4cde70
    void Clear();                       // 0x4cdee0 delete the object
    void Read(class CDataStream& rcStream);     // 0x4cdf80

    class CObjectSystems* GetSceneObj() { return m_pcSceneObj; }
    class CGfxObj* GetGfxObj() { return m_pcGfxObj; }
    class CShipSystem* GetSystem() { return m_pcSystem; }

    int          m_iType;               // +0x00 ODBTYPE_*
    CStr         m_cName;               // +0x04
    CStr         m_cFile;               // +0x10 the data file it is in
    unsigned int m_uId;                 // +0x1c
    union                               // +0x20 the object, NULL until it is loaded
    {
        void*                 pcVoidUnionPtr;
        class CObjectSystems* m_pcSceneObj;
        class CGfxObj*        m_pcGfxObj;
        class CMission*       m_pcMission;
        class CShipSystem*    m_pcSystem;
    };
};

// An entry of the "DataBaseIndex" table.
struct SOdbIndexEntry
{
    char         m_acName[0x40];        // +0x00
    unsigned int m_uId;                 // +0x40 bit 14 marks types, bit 15 systems
};

// Told of every record that is added (placeholder name).
class IOdbListener
{
public:
    virtual void OnClose() = 0;
    virtual void OnRecord(int iType, const char* pcName, void* pcObj) = 0;
};

class CResMgr : public CLifeLinker
{
public:
    CResMgr();                                  // 0x4ce340
    virtual ~CResMgr();                         // 0x4ce3e0
    void* Load(const char* pcName);             // 0x4cf410 a graphics object
    void* Load(const char* pcName, int iArg);
    // the names of the fighters in an object database (placeholder name)
    void GetNames(CVarArray<CStr>* pcNames, const char* pcDataBase);    // 0x4ceec0
    SObjTypeRec* FindObjType(const char* pcName);   // 0x4cf160 (placeholder name)
    // by the id of the name table: bit 14 marks types, bit 15 systems (placeholder names)
    SObjTypeRec* FindObjType(unsigned int uId);     // 0x4cf3c0
    class CShipSystem* FindSystem(const char* pcName);  // 0x4cf670 (placeholder name)
    class CShipSystem* FindSystem(unsigned int uId);    // 0x4cf8d0

    // find or make a record; bCreate also makes its object (placeholder name)
    SOdbRecord* AddRecord(bool bCreate, int iType, unsigned int uSysType, const char* pcName);  // 0x4ce660
    // the type rcName's extension stands for, which is cut off; 0 if there is none (placeholder name)
    int GetType(CStr& rcName);                  // 0x4ce8e0
    // the open data file, reading its directory the first time
    class CDataHdlr* GetDataHdlr(CStr cFile);   // 0x4ceb20
    class CDataHdlr* GetDataHdlr(const char* pcFile);   // 0x4cee20

    // the record of a type with that name, or NULL (placeholder names)
    SOdbRecord* FindRecord(int iType, const char* pcName)
    {
        for (CLinkIDNode<SOdbRecord, unsigned int>* pcNode = m_cRecords.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SOdbRecord* psRecord = pcNode->m_pcItem;
            if (psRecord->m_iType == iType && psRecord->m_cName.Compare(pcName, false))
                return psRecord;
        }
        return NULL;
    }
    SOdbRecord* FindRecordWild(int iType, const char* pcName)
    {
        for (CLinkIDNode<SOdbRecord, unsigned int>* pcNode = m_cRecords.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SOdbRecord* psRecord = pcNode->m_pcItem;
            if (psRecord->m_iType == iType && psRecord->m_cName.CompareWild(pcName, false))
                return psRecord;
        }
        return NULL;
    }
    void RemoveRecords() { m_cRecords.RemoveAll(); }
    SOdbRecord* NewRecord(unsigned int& ruId) { return m_cRecords.AddNode(ruId)->m_pcItem; }
    void AddDataHdlr(class CDataHdlr* pcDataHdlr, const CStr& rcFile) { m_cHandlers.Add(pcDataHdlr, rcFile, true); }
    static void AddExt(CStr& rcName, const char* szExt)
    {
        rcName += '.';
        rcName += szExt;
    }
    // give rcName the extension szExt
    void SetExt(CStr& rcName, const char* szExt)
    {
#line 460 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
        AOA_ASSERT(szExt);
        GetType(rcName);
        AddExt(rcName, szExt);
    }

    CLinkIDList<SOdbRecord, unsigned int> m_cRecords;   // +0x20
    CVarArray<IOdbListener*>              m_cListeners; // +0x30
    CPtrIDList<class CDataHdlr, CStr>     m_cHandlers;  // +0x44 the open data files, by name
    DWORD                                 m_dwUnk54;    // +0x54
    int                                   m_iUnk58;     // +0x58
    bool                                  m_bClosing;   // +0x5c no notices while the records go
    unsigned int                          m_uIndexCount;    // +0x60
    SOdbIndexEntry*                       m_psIndex;    // +0x64
};
#endif
