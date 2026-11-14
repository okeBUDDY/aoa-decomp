#ifndef RESMGR_HPP
#define RESMGR_HPP
// Resource cache (0x5e4200): loads a named resource. Placeholder.
class CResMgr
{
public:
    CResMgr();                                  // 0x4ce340
    ~CResMgr();                                 // 0x4ce3e0
    void* Load(const char* pcName, int iArg);   // 0x4cf410
};
#endif
