#ifndef RESMGR_HPP
#define RESMGR_HPP
// Resource cache (0x5e4200): loads a named resource. Placeholder.
#include "../UtilCode/Str.hpp"
#include "../UtilCode/LifeLinker.hpp"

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
    // the type's systems: a CShipSystems with the same members at the same places
    class CShipSystems* GetSystems() { return (class CShipSystems*)this; }

    unsigned char m_abUnk000[0x58];
    CLifeLinker   m_cLinker;        // +0x58 mount slots holding this type link here
    unsigned char m_abUnk078[0xfc - 0x78];
    CStr          m_cName;          // +0xfc
    int           m_iClass;         // +0x108 OBJCLASS_*
    unsigned char m_abUnk10c[0x134 - 0x10c];
    CStr          m_cName2;         // +0x134
};

class CResMgr
{
public:
    CResMgr();                                  // 0x4ce340
    ~CResMgr();                                 // 0x4ce3e0
    void* Load(const char* pcName);             // 0x4cf410 a graphics object
    void* Load(const char* pcName, int iArg);
    SObjTypeRec* FindObjType(const char* pcName);   // 0x4cf160 (placeholder name)
    // by the id of the name table: bit 14 marks types, bit 15 systems (placeholder names)
    SObjTypeRec* FindObjType(unsigned int uId);     // 0x4cf3c0
    class CShipSystem* FindSystem(unsigned int uId);    // 0x4cf8d0
};
#endif
