// Passes a player's orders on to the wingmen (build 2.9.2).
#ifndef WINGMANHDLR_HPP
#define WINGMANHDLR_HPP

#include "WinTypes.hpp"

class CGameShip;

// Freed by CAOAWorld, but nothing makes one.
class CUnusedBuffer {
 public:
  ~CUnusedBuffer();

  DWORD m_dwUnused;  // +0x0
  BYTE* m_pbBuffer;  // +0x4
};

class CWingmanHdlr {
 public:
  CWingmanHdlr();
  ~CWingmanHdlr();
  // pcLeader orders its wingmen to do iCommand (WINGCMD_..); the server
  // carries it out, a client only sends it on
  void ProcessWingCommand(CGameShip* pcLeader, int iCommand, DWORD dwTarget);
};

#endif
