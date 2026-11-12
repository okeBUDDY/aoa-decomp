// The 3D scene (AoA_Scene.cpp, ctor 0x44a730, sizeof 0x1c0). Class and base
// names are placeholders. Only what callers outside AoA_Scene.cpp need is here.
#ifndef AOASCENE_H
#define AOASCENE_H

class CPlayerLoginInfo;

// First base: vtable only (0x5954cc, 2 slots).
class CSceneIface
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
};

// Second base at +4 (vtable 0x59547c, 22 slots). Owns the virtual destructor,
// so deleting a scene goes through this subobject.
class CSceneObject
{
public:
    virtual ~CSceneObject();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4(int iArg);

    int           m_iUnk04;          // +0x04 (from the subobject)
    CSceneObject* m_pSelf;           // +0x08
    DWORD         m_dwId;            // +0x0c (address bits | 0x14000000)
    DWORD         m_adwUnrecovered[13];
};

class CAoAScene : public CSceneIface, public CSceneObject
{
public:
    CAoAScene();
    virtual ~CAoAScene();

    bool Frame();                    // 0x44d410: one frame tick, false = rebuild
    void Release();                  // 0x44aed0
    // Loads the saved account details for pcLogin into pcInfo.
    bool LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin);   // 0x455c10

    DWORD m_adwUnrecovered1[7];      // +0x48
    char  m_szUpdateExe[32];         // +0x64 program to run on exit (updater)
    char  m_szUpdateArg1[32];        // +0x84
    char  m_szUpdateArg2[32];        // +0xa4
    DWORD m_adwUnrecovered2[63];     // +0xc4
};

extern CAoAScene* g_pScene;          // 0x5e3524

#endif
