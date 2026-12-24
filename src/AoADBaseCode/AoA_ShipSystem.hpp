// A ship's systems (hull, shields, engines, guns, ...) and the list that
// holds them (Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp). Mostly placeholders:
// only the members the matched functions touch are named.
#ifndef AOA_SHIPSYSTEM_HPP
#define AOA_SHIPSYSTEM_HPP

#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/LifeLinker.hpp"

// Ship system type in CShipSystem::m_iType.
#define SHIPSYS_TYPE_GUNS   0xc
#define SHIPSYS_TYPE_MISSILE 0xf             // CTunedShipSystem
#define SHIPSYS_TYPE_DEPRICATED16 0x10   // ceDepricated16
#define SHIPSYS_TYPE_MOUNTS 0x14             // CMountSystemData
#define ceSystemLast        0x1e             // number of system types

// The definition record a system is set up from and saved to
// (SetDefinition / GetDefinition). 0x11c bytes; the tail is unrecovered.
// The gun part of a system record or definition (packed, 0x15 bytes).
#pragma pack(push, 1)
struct SGunSystemRec
{
    char           cGrade;          // +0x00
    short          sHeatPerShot;    // +0x01
    short          sCooling;        // +0x03
    short          s106;            // +0x05
    short          sHeatHigh;       // +0x07
    unsigned short us118;           // +0x09
    unsigned short usDamage;        // +0x0b
    float          fDamageScale;    // +0x0d
    unsigned short usRange;         // +0x11
    unsigned short us122;           // +0x13
};
#pragma pack(pop)

struct SShipSystemDef
{
    int   m_iType;              // +0x00
    float m_fMax;               // +0x04
    float m_f70;                // +0x08
    float m_f7c;                // +0x0c
    float m_f80;                // +0x10
    float m_f74;                // +0x14
    float m_f78;                // +0x18
    SGunSystemRec m_sGuns;      // +0x1c gun systems only
    BYTE  m_abUnk31[0xeb];      // +0x31
};


// The system record from the object database (CShipSystem::Load).
struct SShipSystemRec
{
    int   m_iType;              // +0x00
    float m_fMax;               // +0x04
    float m_f70;                // +0x08
    DWORD m_dwUnk0c;            // +0x0c
    float m_f7c;                // +0x10
    float m_f80;                // +0x14
    DWORD m_dwUnk18;            // +0x18
    float m_f74;                // +0x1c
    float m_f78;                // +0x20
    DWORD m_adwUnk24[2];        // +0x24
    BYTE  m_abGuns[1];          // +0x2c start of the gun record (SGunSystemRec)
};

// A system's running state (GetState).
struct SShipSystemState
{
    float m_fMax;               // +0x00
    float m_f70;                // +0x04
    float m_f7c;                // +0x08
    float m_f80;                // +0x0c
    float m_f74;                // +0x10
    float m_f78;                // +0x14
    float m_f84;                // +0x18
    float m_fLevel;             // +0x1c
    float m_f8c;                // +0x20
    float m_f90;                // +0x24
    bool  m_bEnabled;           // +0x28
};

// An item a system holds (CShipSystem::m_cItems). Placeholder: only the
// base at +0xc is known, whose +0x14 CShipSystems::GetCurrentValue reads.
struct SShipSysItemHead
{
    BYTE m_abUnk00[0xc];
};
struct SShipSysItemValue
{
    BYTE m_abUnk00[0x14];
    int  m_iValue;              // +0x14
};
class CShipSysItem : public SShipSysItemHead, public SShipSysItemValue
{
};

// Placeholder element and item types of the scene-object base's containers;
// only their sizes matter so far.

// What a scene object reports its state to (UpdateView). Placeholder: only
// the slots the ship systems call are named.
class IGenObjView
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void OnUpdate(int iArg);                           // slot 5
    virtual void OnData(const void* pvData);                   // slot 6
    virtual void OnItem(const void* pvData);                   // slot 7
    virtual void OnValue(int iValue);                          // slot 8
};

// A view the scene-object base keeps track of (ClassLinker.hpp). Placeholder:
// only the slot and field its removal touches.
class CClassView
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2(void* pvLinker, unsigned long dwFlags);  // slot 2
    virtual void Unknown3();
    virtual void Unknown4(unsigned long dwFlags);              // slot 4
    unsigned long GetViewId() const { return m_dwViewId; }
    unsigned long m_dwUnk04;    // +0x04
    unsigned long m_dwUnk08;    // +0x08
    unsigned long m_dwViewId;   // +0x0c node ID of its entry
};

// The object base a ship system shares with other scene objects (vtable
// 0x59e004, scalar deleting dtor 0x4dae20). Placeholder name and slots.
template <class SELF>
class CClassLinker
{
public:
    typedef CPtrDNode<CClassView> CNode;

    CClassLinker()
    {
        m_pcSelf = this;
        m_dwUnk3c = 0;
        m_cPending.m_bUniqueIDs = true;
    }
    virtual ~CClassLinker() { RemoveView(NULL); }              // slot 0
    virtual void Unknown1(CClassView*);                         // slot 1 0x44e7f0
    virtual void Unknown2(CClassView*);                         // slot 2 0x44e7f0

    // slot 3 (0x4b4c60, original ..\..\Src\UtilCode\ClassLinker.hpp):
    // drop one view, or every view when pcView is NULL
    virtual void RemoveView(CClassView* pcView)
    {
        if (pcView)
        {
            unsigned long dwViewId = pcView->m_dwViewId;
            CNode* pcNode = FindView(dwViewId);
#line 115
            AOA_ASSERT(pcNode);
            pcView = pcNode->m_pcItem;
#line 118
            AOA_ASSERT(pcView);
            Unknown2(pcView);
            pcView->Unknown4(0xffff);
            delete pcNode;
        }
        else
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                pcView = pcNode->m_pcItem;
                if (pcView)
                {
                    Unknown2(pcView);
                    pcView->Unknown4(0xffff);
                }
            }
            m_cViews.RemoveAll();
        }
        RebuildIndex();
    }

    // link a view that is not linked yet
    void AddView(CClassView* pcView)
    {
        ((CPtrDataList<CClassView>&)m_cViews).AddItem(pcView, pcView->GetViewId(), false);
        RebuildIndex();
        pcView->Unknown2(this, 0xffff);
        Unknown1(pcView);
    }

    // refill m_cIndex with the view nodes in list order (0x4dae80)
    void RebuildIndex()
    {
        unsigned int uCount = m_cViews.GetCount();
        m_cIndex.RemoveAll();
        m_cIndex.AddNew(uCount);
        int i = 0;
        for (CNode* pcNode = m_cViews.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            m_cIndex[i++] = pcNode;
    }

    CNode* FindView(unsigned long dwId)
    {
        for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_dwUnk14 == dwId)
                return pcNode;
        }
        return NULL;
    }

    // whether changes go to the views at once (0x4b5240)
    bool CanNotify()
    {
        if (!m_dwUnk3c)
        {
            if (GetViewData(0) != 0)
                return true;
        }
        return false;
    }

    // Tell every view that uWhat changed. While updates are held (m_dwUnk3c)
    // or there is no first view, remember uWhat instead (0 = everything) so
    // it can be sent later. Inlined into its callers (ClassLinker.hpp).
    void NotifyViews(unsigned int uWhat, int iArg)
    {
        if (CanNotify())
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
                UpdateView((IGenObjView*)pcNode->m_pcItem, uWhat, iArg);
            CLinkIDNode<unsigned int, unsigned int>* pcHeld = m_cPending.Find(uWhat);
            if (pcHeld)
                pcHeld->DeleteNode();
        }
        else if (GetViewCount())
        {
            if (uWhat == 0)
                m_cPending.RemoveAll();
            if (!m_cPending.GetItem(0))
                m_cPending.AddItem(uWhat, uWhat);
        }
    }

    CClassView* GetView(int iIndex)
    {
        if (m_cIndex.m_uCount)
            return m_cIndex[iIndex]->m_pcItem;
        return NULL;
    }

    // slot 4 0x4b4e10: field +8 of view iIndex's item, 0 without one
    virtual unsigned long GetViewData(int iIndex)
    {
        CClassView* pcView = GetView(iIndex);
        if (pcView)
            return pcView->m_dwUnk08;
        return 0;
    }
    virtual unsigned int GetViewCount();                        // slot 5 0x4d1970
    // slot 6 0x4b5190: report what iWhat names to pcGenView
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg)
    {
#line 252
        AOA_ASSERT(pcGenView);
        pcGenView->OnUpdate(iWhat);
    }

    CPtrDList<CNode>                      m_cViews;             // +0x04
    CVarArray<CNode*>                     m_cIndex;             // +0x14
    CLinkIDList<unsigned int>             m_cPending;           // +0x28 changes held back (ids)
    CClassLinker*                         m_pcSelf;             // +0x38
    unsigned long                         m_dwUnk3c;            // +0x3c
};
class CShipSystem;
typedef CClassLinker<CShipSystem> CSceneObjBase;

// The name a system carries, a plain base at +0x60 (FindByName).
class CShipSysName
{
public:
    CStr m_cName;               // +0x00
};

// One of a ship's systems. MSVC places the bases with vtables first, so the
// declaration order (name first) gives the original's layout and the
// original's destruction order (life linker, scene object, then name).
class CShipSystem : public CShipSysName, public CSceneObjBase, public CLifeLinkItem
{
public:
    CShipSystem();
    virtual ~CShipSystem();                                     // slot 0
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg); // slot 6
    virtual bool IsGunSystem();                                 // slot 7
    virtual void Load(const SShipSystemRec* pcRec);             // slot 8
    virtual void SetDefinition(const SShipSystemDef* pcDef);    // slot 9
    virtual void SetEnabled(bool bEnabled);                     // slot 10
    virtual void GetDefinition(SShipSystemDef* pcDef);          // slot 11
    virtual void Reset();                                       // slot 12
    virtual float Unknown13(float fArg);                        // slot 13
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);  // slot 14
    virtual void Write(class CDataStream* pcStream);            // slot 15 0x4d3220
    virtual void Read(class CDataStream* pcStream);             // slot 16 0x4d35b0
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17 bAll: the ID and C4/D0 too
    virtual void Drain(float fTime, float* pfUsed, float* pfOut); // slot 18
    virtual float Charge(float fAvail);                         // slot 19 takes what it can of fAvail
    virtual void Tick(float fTime);                             // slot 20 0x4d4580

    void GetState(SShipSystemState* pcState);
    bool ReadOldBlock(class CDataStream* pcStream, unsigned int uVer);  // 0x4d39f0 versions 2 and 3 (placeholder name)
    static CShipSystem* Create(const char* pszName, unsigned int eType);
    float GetMax() const { return m_fMax; }
    float GetF7c() const { return m_f7c; }
    float GetF70() const { return m_f70; }
    float GetF84() const { return m_f84; }
    float GetF78() const { return m_f78; }
    float GetF74() const { return m_f74; }
    float GetLevel() const { return m_fLevel; }
    void SetF7c(float f) { m_f7c = f; }

    float m_fMax;               // +0x6c
    float m_f70;                // +0x70
    float m_f74;                // +0x74
    float m_f78;                // +0x78
    float m_f7c;                // +0x7c
    float m_f80;                // +0x80
    float m_f84;                // +0x84
    float m_fLevel;             // +0x88 what is left (m_fMax when full)
    float m_f8c;                // +0x8c
    float m_f90;                // +0x90
    bool  m_bEnabled;           // +0x94
    bool  m_b95;                // +0x95
    bool  m_b96;                // +0x96
    bool  m_b97;                // +0x97
    bool  m_b98;                // +0x98
    bool  m_b99;                // +0x99
    int   m_iType;              // +0x9c SHIPSYS_TYPE_*
    DWORD m_dwUnkA0;            // +0xa0
    DWORD m_dwId;               // +0xa4
    bool  m_bA8;                // +0xa8
    CStr  m_cAC;                // +0xac
    DWORD m_dwB8;               // +0xb8
    DWORD m_dwBC;               // +0xbc
    DWORD m_dwC0;               // +0xc0
    CStr  m_cC4;                // +0xc4
    DWORD m_dwUnkD0;            // +0xd0 (the factory news 0xd4 bytes for a plain system)
};

// A system whose slot 13 scales by the level left and that takes no charge
// (vtable 0x59e448, type 0). Its Charge is CShipSystem::Unknown13's body,
// folded by the linker.
class CScaledShipSystem : public CShipSystem
{
public:
    virtual float Unknown13(float fArg);
    virtual float Charge(float fAvail);
};

// The same behaviour under another type (vtable 0x59e2a8, type 0x1d).
class CScaledShipSystem2 : public CShipSystem
{
public:
    virtual float Unknown13(float fArg);
    virtual float Charge(float fAvail);
};

// Placeholder names for the subclasses below; the type each stands for is
// not yet known. Five classes (vtables 0x59e0a0-0x59e240) share this slot 14.
class CAbsorbShipSystem : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

// The other four with that slot 14 (vtables 0x59e108, 0x59e170, 0x59e1d8,
// 0x59e240; types 0x17, 0x1b, 0x19, 0x1c). Their TakeDamage bodies are
// CAbsorbShipSystem's, folded by the linker.
class CAbsorbShipSystem2 : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};
class CAbsorbShipSystem3 : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};
class CAbsorbShipSystem4 : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};
class CAbsorbShipSystem5 : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

// Vtable 0x59e4b0: soaks damage whole and scales it up once below half.
class CDamageScaleShipSystem : public CShipSystem
{
public:
    CDamageScaleShipSystem() { s_fScale = 1.0f; }
    virtual bool TakeDamage(float* pfPercent, float* pfScale, float* pfDamage);
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);     // 0x4d65f0
    virtual void Tick(float fTime);                                   // 0x4d66e0

    static float s_fScale;      // 0x5e427c reset by each new one
    float m_fD4;                // +0xd4 (Drain)
};

// Vtable 0x59e310, type 7: one extra member.
class CShipSystemType7 : public CShipSystem
{
public:
    CShipSystemType7() { m_fCap = 0; }
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);     // 0x4d6d20

    float m_fCap;               // +0xd4 most m_f90 gets a second
};

// Vtable 0x59e378, type 8: its own drain (0x4d6e20) and slot 20 (0x4d6f00).
class CShipSystemType8 : public CShipSystem
{
public:
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual void Tick(float fTime);
};

// Types 0xf and 0x14 live in other objs; only their size and ctor are known.
class CShipSystemType15 : public CShipSystem
{
public:
    CShipSystemType15();                                        // 0x4dd720
    BYTE  m_abUnkD4[0xc];       // +0xd4
    DWORD m_dwAccuracy;         // +0xe0 percent, how well the missile flies (placeholder name)
    BYTE  m_abUnkE4[0x20];      // +0xe4
};
class CShipSystemType20 : public CShipSystem
{
public:
    CShipSystemType20();                                        // 0x4de9b0
    BYTE m_abUnkD4[0x2c];       // +0xd4
};

// Vtable 0x59e3e0: drains at its own rate.
class CRateShipSystem : public CShipSystem
{
public:
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual float Charge(float fAvail);
};

// A mount (group SHIPSYS_TYPE_MOUNTS); Z:\Src\AoADBaseCode\MountSystemData.cpp. Placeholder.
struct SObjTypeRec;
class CShipSystems;
// One attachment slot of a mount (MountSystemData.cpp, vtable 0x59e5e4).
// It is linked to the object type it holds. Placeholder names.
class CMountShipSystem;
enum { MOUNTSLOTID = 0x8097da7a, MOUNTSLOTVER = 0x10001 };  // the slot's data block
enum { MOUNTLINK_TYPE = 0xa7870001 };   // the slot's link to the type it holds
enum { MOUNTLINK_OWNER = 0xa7870002 };  // the slot's link to its mount
class CMountSlot : public CLifeLinker
{
public:
    // the type it held went away (slot 1)
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);
    CMountSlot();                       // inline in MountSystemData.cpp
    virtual ~CMountSlot();              // 0x4de110
    CMountShipSystem* GetMount();       // 0x4de270
    void SetMount(CMountShipSystem* pcMount);   // 0x4de2a0 relink to pcMount
    bool Read(class CDataStream* pcStream);     // 0x4de6b0
    void Write(class CDataStream* pcStream);    // inline in MountSystemData.cpp
    void SetType(SObjTypeRec* psType);  // 0x4de470
    int GetCount();                     // 0x4de620 what it can use now
    void SetCount(int iCount);          // 0x4de630
    int AddCount(int iDelta);           // 0x4de660 returns the new count

    DWORD         m_dwUnk20;            // +0x20 serial number
    bool          m_bChanged;           // +0x24
    int           m_iType;              // +0x28 attachment type (OBJCLASS_*)
    CStr          m_cName;              // +0x2c
    CStr          m_cName2;             // +0x38
    SObjTypeRec*  m_psType;             // +0x44
    int           m_iCount;             // +0x48 most it holds
    int           m_iUnk4c;             // +0x4c set to 1 when missiles are refilled
    int           m_iLoaded;            // +0x50
    bool          m_bLoaded;            // +0x54
};

typedef CLinkIDNode<CMountSlot, unsigned int> CMountSlotNode;

// The original names this class CMountSystemData (IsAttachable's warning).
class CMountShipSystem : public CShipSystem
{
public:
    CMountShipSystem();                 // 0x4de9b0
    virtual ~CMountShipSystem();        // 0x4deb30
    virtual void Reset();               // slot 12 0x4dec40 drop the slots, back to defaults
    virtual void Write(class CDataStream* pcStream);    // slot 15 0x4dedd0
    bool IsAttachable(int iType);       // 0x4ded40
    // the slot already holding type psType (same class and names), or NULL
    // (placeholder name)
    CMountSlot* FindFreeSlot(SObjTypeRec* psType);  // 0x4df8b0
    // the first slot holding attachments of type iType (0: any); GetNextSlot goes on
    CMountSlot* FindSlot(int iType);    // 0x4dfc90
    CMountSlot* GetNextSlot();          // 0x4dfd10
    void RemoveSlots();                 // 0x4df9a0 (placeholder name)
    void MoveSlot(CMountSlot* pcSlot, unsigned int uIndex);  // 0x4dfac0 (placeholder name)
    // one more of psType: counts up the slot holding it, or adds a slot (placeholder name)
    CMountSlot* AddSlot(SObjTypeRec* psType);   // 0x4df640
    // bCycle: send the first missile slot to the back, then keep cycling
    // until a loaded one is first; returns it (placeholder name)
    CMountSlot* CycleMissileSlot(bool bCycle);  // 0x4dfd50
    bool IsChanged();                   // 0x4dfa70 the mount or any slot
    void ClearChanged();                // 0x4dfaa0

    DWORD                     m_dwUnkD4;    // +0xd4
    DWORD                     m_dwTypes;    // +0xd8 attachment types it takes: bit 3 0x5000, 4 0x5001, 2 0x5003, 1 0x5004, 0 0x5005
    bool                      m_bChanged;   // +0xdc
    bool                      m_bUnkDD;     // +0xdd set when its missiles are refilled
    int                       m_iSlotType;  // +0xe0 FindSlot/GetNextSlot filter
    CLinkIDList<CMountSlot>   m_cSlots;     // +0xe4
    CLinkIDNode<CMountSlot, unsigned int>* m_pcSlotIter;  // +0xf4
    DWORD                     m_dwUnkF8;    // +0xf8
    DWORD                     m_dwUnkFC;    // +0xfc 10000 when made
};

// CShipSystems::m_cGroups: one list per system type, made on demand.
class CShipSysGroupArray : public CVarArray<CPtrDataList<CShipSystem>*>
{
public:
    void CreateGroup(unsigned int uType);   // 0x4db6d0 grow to uType and make its list
    void RemoveAllGroups();                 // 0x4db820 (placeholder name)
    void EnsureGroup(unsigned int uType)
    {
        if (uType >= m_uCount || !m_pacList[uType])
            CreateGroup(uType);
    }

    // free every group list and empty both arrays (placeholder name)
    void Reset()
    {
        for (unsigned int i = 0; i < m_uCount; i++)
        {
            CPtrDataList<CShipSystem>* pcGroup = m_pacList[i];
            if (pcGroup)
                delete pcGroup;
        }
        Remove(-1, -1);
        m_cUnk14.Remove(-1, -1);
        m_iUnk28 = -1;
        if (m_bAddEmpty)
        {
            CPtrDataList<CShipSystem>* pcEmpty = NULL;
            Add(1, &pcEmpty);
        }
    }

    CVarArray<DWORD> m_cUnk14;              // +0x14 (CShipSystems +0xd0)
    int              m_iUnk28;              // +0x28 reset to -1 with the groups
    bool             m_bAddEmpty;           // +0x2c start again with one empty group 0
    BYTE             m_abUnk2d[0x3];        // +0x2d
};

// The systems a ship holds at +0x188 (hull, shields, ...).
class CShipSystems : public CSceneObjBase
{
public:
    CShipSystem* Get(int iGroup);       // 0x4d9d80 first system of a group (4 shields, 0x15 internal hull), -1 for all
    CShipSystem* GetNext();             // 0x4d9de0
    // make a system of type eType named rcName and file it in its group and the full list
    CShipSystem* AddSystem(const CStr& rcName, int eType);  // 0x4d83c0
    void RecountSystems();              // 0x4da6a0
    CShipSystem* AddSystemDef(const CStr& rcName, const SShipSystemDef* pcDef); // 0x4d5800
    // first/next mount system that can take an attachment of type iType (0x5000-0x5005)
    CShipSystem* GetFirstMount(int iType);  // 0x4d9e10
    CShipSystem* GetNextMount();            // 0x4d9f00
    CShipSystem* GetAt(int iIndex);
    CShipSystem* FindById(DWORD dwId);
    CShipSystem* FindByName(const char* pcName);
    CShipSystem* FindGunById(DWORD dwId, int iIndex);
    CShipSystem* FindBest(int iType, DWORD dwId, const char* pcName);
    CShipSystem* GetNthUntyped(int iIndex);
    int GetCurrentValue();
    void TakeDamage(float fDamage, float fScale);   // 0x4da030 (placeholder name)
    float GetF84() const { return m_f84; }
    const char* GetTypeName() const { return m_cTypeName; }
    // how many systems a group has
    int GetGroupSize(unsigned int uGroup)
    {
        return uGroup < m_cGroups.m_uCount && m_cGroups.m_pacList[uGroup] ? m_cGroups.m_pacList[uGroup]->m_uNodeCount : 0;
    }
    signed char GetLevelPercent();  // 0x4d8530 over the systems that aren't type 4
    void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg);
    unsigned int Update();
    void SetGunState(int iGun, bool bOn);
    // copy pcSrc's systems; without bAppend drop ours first (placeholder name)
    void CopyFrom(CShipSystems* pcSrc, bool bAppend);   // 0x4d4e70
    void RemoveAllSystems();            // 0x4d4d10 (placeholder name)
    // every 5 s of timer time: charge, then tick, each system (placeholder name)
    void TickSystems();                 // 0x4d5910
    // every 30 ms: the one system that supplies power (Unknown13 != 0) feeds
    // the others' Drain, then the spare is offered to the rest through Charge
    // until it runs out or nobody takes more; then tick and share the pool.
    // The argument is unused. (placeholder name)
    void TickPower(float);              // 0x4d5aa0
    // share fTime's worth of the pool (m_f80) among the systems that want
    // charge, then tell the views (placeholder name)
    void DistributeEnergy(float fTime, float fScale);   // 0x4d8a20

    DWORD                             m_dwUnk40;        // +0x40
    CPtrDataList<CShipSysItem>        m_cItems;         // +0x44 keyed by item ID
    DWORD                             m_dwCurItemId;    // +0x54
    CLifeLinker                       m_cLinker;        // +0x58 told of changes (1: cleared, 2: copied)
    BYTE                              m_abUnk78[0x4];   // +0x78
    bool                              m_bUnlimited;     // +0x7c the pool is not used up
    BYTE                              m_abUnk7d[0x3];   // +0x7d
    float                             m_f80;            // +0x80 energy pool (50 for the player's ship)
    float                             m_f84;            // +0x84 (50)
    float                             m_f88;            // +0x88 (0.1)
    float                             m_f8c;            // +0x8c
    unsigned int                      m_uGunRange;      // +0x90 weighted average over the ready guns (Update)
    BYTE                              m_abUnk94[0x4];   // +0x94
    int                               m_i98;            // +0x98
    BYTE                              m_abUnk9c[0x10];  // +0x9c
    CPtrDataList<CShipSystem>         m_cSystems;       // +0xac every system
    CShipSysGroupArray                m_cGroups;        // +0xbc the systems of each group (0x30 bytes)
    CPtrDNode<CShipSystem>*           m_pcIter;         // +0xec Get/GetNext position
    int                               m_iIterGroup;     // +0xf0
    int                               m_iMountType;     // +0xf4 GetFirstMount/GetNextMount filter
    float                             m_fLastTick;      // +0xf8 timer ms of the last TickSystems; 0 with the lists
    CStr                              m_cTypeName;      // +0xfc the ship type (logged; may be unset)
    int                               m_iObjClass;      // +0x108 OBJCLASS_* of the vessel
    BYTE                              m_abUnk10c[4];    // +0x10c
    unsigned short                    m_usMaxSpeed;     // +0x110 throttle at full stick
    unsigned short                    m_usUnk112;       // +0x112 how fast a missile flies
};

#endif
