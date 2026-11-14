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
#define SHIPSYS_TYPE_DEPRICATED16 0x10   // ceDepricated16
#define SHIPSYS_TYPE_MOUNTS 0x14             // CMountSystemData
#define ceSystemLast        0x1e             // number of system types

// The definition record a system is set up from and saved to
// (SetDefinition / GetDefinition). 0x11c bytes; the tail is unrecovered.
struct SShipSystemDef
{
    int   m_iType;              // +0x00
    float m_fMax;               // +0x04
    float m_f70;                // +0x08
    float m_f7c;                // +0x0c
    float m_f80;                // +0x10
    float m_f74;                // +0x14
    float m_f78;                // +0x18
    BYTE  m_abUnk1c[0x100];     // +0x1c
};

// The gun part of a system record (CGunShipSystem::Load, 0x4dd070).
struct SGunSystemRec;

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
class CSceneObjLinkItem { public: BYTE m_abUnrecovered[0x10]; };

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
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4(unsigned long dwFlags);              // slot 4
    unsigned long m_dwUnk04;    // +0x04
    unsigned long m_dwUnk08;    // +0x08
    unsigned long m_dwViewId;   // +0x0c node ID of its entry
};

// The object base a ship system shares with other scene objects (vtable
// 0x59e004, scalar deleting dtor 0x4dae20). Placeholder name and slots.
class CSceneObjBase
{
public:
    CSceneObjBase()
    {
        m_c28.m_bUniqueIDs = true;
        m_pcSelf = this;
        m_dwUnk3c = 0;
    }
    virtual ~CSceneObjBase() { RemoveView(NULL); }              // slot 0
    virtual void Unknown1(CClassView*);                         // slot 1 0x44e7f0
    virtual void Unknown2(CClassView*);                         // slot 2 0x44e7f0

    // slot 3 (0x4b4c60, original ..\..\Src\UtilCode\ClassLinker.hpp):
    // drop one view, or every view when pcView is NULL
    virtual void RemoveView(CClassView* pcView)
    {
        if (pcView)
        {
            CNode* pcNode;
            for (pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                if (pcNode->m_dwUnk14 == pcView->m_dwViewId)
                    break;
            }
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

    // refill m_cIndex with the view nodes in list order (0x4dae80)
    void RebuildIndex()
    {
        unsigned int uCount = m_cViews.m_uNodeCount;
        m_cIndex.Remove(-1, -1);
        m_cIndex.Add(uCount, NULL);
        int i = 0;
        for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            m_cIndex.m_pacList[i++] = pcNode;
    }

    virtual void Unknown4();                                    // slot 4 0x4b4e10
    virtual void Unknown5();                                    // slot 5 0x4d1970
    // slot 6 0x4b5190: report what iWhat names to pcGenView
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg);

    typedef CPtrDNode<CClassView> CNode;
    CPtrDList<CNode>                      m_cViews;             // +0x04
    CVarArray<CNode*>                     m_cIndex;             // +0x14
    CLinkIDList<CSceneObjLinkItem>        m_c28;                // +0x28
    CSceneObjBase*                        m_pcSelf;             // +0x38
    unsigned long                         m_dwUnk3c;            // +0x3c
};

// The name a system carries, a plain base at +0x60 (FindByName).
class CShipSysName
{
public:
    CStr m_cName;               // +0x00
};

// One of a ship's systems. MSVC places the bases with vtables first, so the
// declaration order (name first) gives the original's layout and the
// original's destruction order (life linker, scene object, then name).
class CShipSystem : public CShipSysName, public CSceneObjBase, public CLifeLinker
{
public:
    CShipSystem();
    virtual ~CShipSystem() {}                                   // slot 0
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg); // slot 6
    virtual bool IsGunSystem();                                 // slot 7
    virtual void Load(const SShipSystemRec* pcRec);             // slot 8
    virtual void SetDefinition(const SShipSystemDef* pcDef);    // slot 9
    virtual void SetEnabled(bool bEnabled);                     // slot 10
    virtual void GetDefinition(SShipSystemDef* pcDef);          // slot 11
    virtual void Reset();                                       // slot 12
    virtual float Unknown13(float fArg);                        // slot 13
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);  // slot 14
    virtual void Unknown15();                                   // slot 15
    virtual void Unknown16();                                   // slot 16
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17 bAll: the ID and C4/D0 too
    virtual void Drain(float fTime, float* pfUsed, float* pfOut); // slot 18
    virtual float Charge(float fAvail);                         // slot 19 takes what it can of fAvail
    virtual void Tick(float fTime);                             // slot 20 0x4d4580

    void GetState(SShipSystemState* pcState);
    static CShipSystem* Create(const char* pszName, unsigned int eType);
    float GetMax() const { return m_fMax; }
    float GetF7c() const { return m_f7c; }
    float GetF70() const { return m_f70; }
    float GetF84() const { return m_f84; }
    float GetF78() const { return m_f78; }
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
    BYTE m_abUnkD4[0x30];       // +0xd4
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
// One attachment slot of a mount (MountSystemData.cpp). Placeholder layout and names.
class CMountSlot
{
public:
    void SetType(SObjTypeRec* psType);  // 0x4de470
    void SetCount(int iCount);          // 0x4de630

    unsigned char m_abUnk00[0x24];
    bool          m_bChanged;           // +0x24
    unsigned char m_abUnk25[0x23];
    int           m_iCount;             // +0x48
    int           m_iUnk4c;             // +0x4c set to 1 when missiles are refilled
};

class CMountShipSystem : public CShipSystem
{
public:
    bool IsAttachable(int iType);       // 0x4ded40
    // a slot of this mount that can take an attachment (placeholder name)
    CMountSlot* FindFreeSlot(CShipSystems* pcSystems);  // 0x4df8b0
    // the slot holding attachments of type iType (placeholder name)
    CMountSlot* FindSlot(int iType);    // 0x4dfc90

    BYTE m_abUnkD4[9];          // +0xd4
    bool m_bUnkDD;              // +0xdd set when its missiles are refilled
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
};

// The systems a ship holds at +0x188 (hull, shields, ...).
class CShipSystems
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
    signed char GetLevelPercent();  // 0x4d8530 over the systems that aren't type 4
    void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg);
    unsigned int Update();
    void SetGunState(int iGun, bool bOn);
    // copy pcSrc's systems; without bAppend drop ours first (placeholder name)
    void CopyFrom(CShipSystems* pcSrc, bool bAppend);   // 0x4d4e70

    BYTE                              m_abUnk00[0x44];  // +0x00
    CPtrDataList<CShipSysItem>        m_cItems;         // +0x44 keyed by item ID
    DWORD                             m_dwCurItemId;    // +0x54
    CLifeLinker                       m_cLinker;        // +0x58 told of changes (1: cleared, 2: copied)
    BYTE                              m_abUnk78[0x8];   // +0x78
    float                             m_f80;            // +0x80 (50 for the player's ship)
    float                             m_f84;            // +0x84 (50)
    float                             m_f88;            // +0x88 (0.1)
    float                             m_f8c;            // +0x8c
    unsigned int                      m_uGunRange;      // +0x90 weighted average over the ready guns (Update)
    BYTE                              m_abUnk94[0x4];   // +0x94
    int                               m_i98;            // +0x98
    BYTE                              m_abUnk9c[0x10];  // +0x9c
    CPtrDataList<CShipSystem>         m_cSystems;       // +0xac every system
    CShipSysGroupArray                m_cGroups;        // +0xbc the systems of each group
    BYTE                              m_abUnkD0[0x1c];  // +0xd0
    CPtrDNode<CShipSystem>*           m_pcIter;         // +0xec Get/GetNext position
    int                               m_iIterGroup;     // +0xf0
    int                               m_iMountType;     // +0xf4 GetFirstMount/GetNextMount filter
    DWORD                             m_dwUnkF8;        // +0xf8 zeroed with the lists
    const char*                       m_pcName;         // +0xfc the ship type (logged; may be NULL)
    BYTE                              m_abUnk100[0x10]; // +0x100
    unsigned short                    m_usMaxSpeed;     // +0x110 throttle at full stick
};

#endif
