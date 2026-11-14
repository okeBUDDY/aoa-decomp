#ifndef RESMGR_HPP
#define RESMGR_HPP
// Resource cache (0x5e4200): loads a named resource. Placeholder.

// An object type from the object database. Placeholder layout.
#define OBJCLASS_MISSILE 0x5003     // the attachment type of missiles (0x5000-0x5005)
struct SObjTypeRec
{
    unsigned char m_abUnk000[0x108];
    int           m_iClass;         // +0x108 OBJCLASS_*
};

class CResMgr
{
public:
    CResMgr();                                  // 0x4ce340
    ~CResMgr();                                 // 0x4ce3e0
    void* Load(const char* pcName, int iArg);   // 0x4cf410
    SObjTypeRec* FindObjType(const char* pcName);   // 0x4cf160 (placeholder name)
};
#endif
