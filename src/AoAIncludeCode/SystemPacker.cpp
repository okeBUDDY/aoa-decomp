// CSystemPacker: packs and unpacks position updates (0x495EC0-0x4984AD). The
// original file name is not known.
#include <stddef.h>

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "AoA_ShipSystem.hpp"
#include "ClientComm.h"
#include "GunSystemData.hpp"
#include "Random.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

#define PACK_BUFFER_WORDS 5000u  // DWORDs
#define PACK_MAX_GUN_ID 65000u   // a gun's id is sent as a WORD
#define PACK_MAX_BYTE 0xFFu      // the most that a byte holds
#define PACK_PING_UNIT 10u       // ms
// control bits that a short packet leaves out
#define PACK_CONTROLS_HIGH 0xFFFF0000u

extern CTimer* g_pcTime;     // 0x5E350C
extern CRandom* g_pcRandom;  // 0x5E34EC

// How a difference to the last state is sent: smaller ones than these as a char
// or short, the parts of an axis in units of 1 / 2,000,000
#define PACK_CHAR_LIMIT 0x7Fu
#define PACK_SHORT_LIMIT 0x7FFFu
#define PACK_AXIS_SCALE 2000000.0f
#define PACK_AXIS_UNIT 0.0000005f
#define PACK_REPEAT 10  // now and then (1 in 10) also what has not changed

// FUNCTION: AOA_2_8_0 0x495EC0
// ?Reset@SSentState@@QAEXXZ
void SSentState::Reset() {
  memset(this, 0, offsetof(SSentState, m_pdwIntervals));
  m_pdwIntervals = NULL;
}

#define AXIS_PART (1.0f / 3.0f)  // of the sum of three axes

// GUESS: not in the exe, the linker dropped it. Known from: the number 1/3
// stands in front of this file's numbers. Made up: the rest.
float GetAxisMean(const CVector& rvPlace) {
  return (rvPlace.x + rvPlace.y + rvPlace.z) * AXIS_PART;
}

// FUNCTION: AOA_2_8_0 0x495EE0
// ??0CSystemPacker@@QAE@XZ
CSystemPacker::CSystemPacker() {
  m_dwSize = PACK_BUFFER_WORDS;
  m_pdwBuffer = new DWORD[PACK_BUFFER_WORDS];
}

// FUNCTION: AOA_2_8_0 0x495F00
// ??1CSystemPacker@@QAE@XZ
CSystemPacker::~CSystemPacker() { delete[] m_pdwBuffer; }

// The state being packed into, and how often its parts may be sent.
// GLOBAL: AOA_2_8_0 0x5E3B30
static SSentState* g_psSent = NULL;
// GLOBAL: AOA_2_8_0 0x5E3B34
static DWORD* g_pdwIntervals = NULL;

// Whether part i may be sent now; if so its next time is set and it is counted.
static inline bool IsDue(int i) {
  if (g_pdwIntervals[i] != 1u && g_psSent->m_adwNext[i] < g_pcTime->m_dwNow) {
    DWORD dwNow = g_pcTime->m_dwNow;
    g_psSent->m_adwNext[i] = dwNow + g_pdwIntervals[i];
    g_psSent->m_adwSent[i]++;
    return true;
  }
  return false;
}
// The first four bytes of an update say what follows (names after UPDATE_*); of
// the forms of a vector the short and the char one hold rounded numbers.
#define PACK_VELOCITY 0x00000001u
#define PACK_VELOCITY_SHORT 0x00000002u
#define PACK_VELOCITY_CHAR 0x00000004u
#define PACK_WANT_VELOCITY 0x00000008u
#define PACK_WANT_VELOCITY_SHORT 0x00000010u
#define PACK_WANT_VELOCITY_CHAR 0x00000020u
#define PACK_POSITION 0x00000040u
#define PACK_TURN_Z 0x00000080u
#define PACK_TURN_Y 0x00000100u
#define PACK_TURN_X 0x00000200u
#define PACK_CONTROLS 0x00000400u
#define PACK_CONTROLS_SHORT 0x00000800u
#define PACK_TURN_NOW_Z 0x00001000u
#define PACK_TURN_NOW_Y 0x00002000u
#define PACK_TURN_NOW_X 0x00004000u
#define PACK_TURN_ACCEL_Z 0x00008000u
#define PACK_TURN_ACCEL_Y 0x00010000u
#define PACK_TURN_ACCEL_X 0x00020000u
#define PACK_ACCEL 0x00040000u
#define PACK_ACCEL_SHORT 0x00080000u
#define PACK_ACCEL_CHAR 0x00100000u
#define PACK_DIR 0x00200000u
#define PACK_DIR_SHORT 0x00400000u
#define PACK_DIR_CHAR 0x00800000u
#define PACK_RIGHT 0x01000000u
#define PACK_RIGHT_SHORT 0x02000000u
#define PACK_RIGHT_CHAR 0x04000000u
#define PACK_GUNS 0x10000000u
#define PACK_GUESS 0x20000000u
#define PACK_THROTTLE 0x40000000u
#define PACK_MORE 0x80000000u  // a second set of flags follows, MORE_*

#define MORE_TARGETS 0x001u
#define MORE_HITS 0x002u
#define MORE_PING 0x004u
#define MORE_FPS 0x008u
#define MORE_SHIELDS 0x010u
#define MORE_DAMAGE 0x020u
#define MORE_ECM 0x040u
#define MORE_CHECKSUM 0x080u
#define MORE_SCORE 0x100u
#define MORE_STATS 0x200u
#define MORE_HOSTILES 0x400u
#define MORE_ALLIED 0x800u

// in the number of guns: they fire one after the other
#define GUNS_SEQUENTIAL 0x80u

#define GUNS_SEQUENTIAL_SHIFT 7
#define GUN_RATE_STEPS 10.0f  // a gun's rate goes out in tenths
// in a target's DISPSLOT_*: its window is the selected one
#define TARGET_SELECTED 0x80

// Start the second set of flags when nothing did yet.
#define START_MORE()            \
  if (!bMore) {                 \
    bMore = true;               \
    *pdwFlags |= PACK_MORE;     \
    pdwFlags = (DWORD*)pbOut;   \
    *pdwFlags = 0;              \
    pbOut += sizeof(*pdwFlags); \
  }

// FUNCTION: AOA_2_8_0 0x495F10
// ?PackSystemInfo@CSystemPacker@@QAEXPAEPAK1PAUSPositionData@@PAUSSentState@@@Z
void CSystemPacker::PackSystemInfo(BYTE* pbOut, DWORD* pdwLen, DWORD* pdwFlags,
                                   SPositionData* psSU, SSentState* psSent) {
  if (!pbOut || !pdwLen || !pdwFlags || !psSU || !psSent ||
      !psSent->m_pdwIntervals || !psSU->m_psStats)
    return;
  BYTE* pbStart = pbOut;
  SShipState* psState = psSU->m_psState;
  CGameShip* pcShip = psSU->m_pcShip;
  *pdwLen = 0u;
  g_psSent = psSent;
  g_pdwIntervals = psSent->m_pdwIntervals;
  psSent->m_dwCalls++;
  if (!IsDue(UPDATE_ANY)) return;
  // a full update sends whole numbers instead of differences
  bool bFull;
  if (IsDue(UPDATE_FULL))
    bFull = true;
  else
    bFull = false;
  *pdwFlags = 0u;
  int iX, iY, iZ;
  unsigned int uX, uY, uZ;
  // Where the ship is and how it moves: while the pilot uses the engines, else
  // only now and then
  if ((psState->m_dwControls & CONTROL_BACK) ||
      (psState->m_dwControls & CONTROL_FORWARD) ||
      (psState->m_dwControls & CONTROL_HOLD) ||
      (psState->m_dwControls & CONTROL_BRAKE) || IsDue(UPDATE_ALL)) {
    if (IsDue(UPDATE_POSITION)) {
      iX = (int)psState->m_vPos.x - g_psSent->m_sPos.x;
      iY = (int)psState->m_vPos.y - g_psSent->m_sPos.y;
      iZ = (int)psState->m_vPos.z - g_psSent->m_sPos.z;
      g_psSent->m_sPos.x = (int)psState->m_vPos.x;
      g_psSent->m_sPos.y = (int)psState->m_vPos.y;
      g_psSent->m_sPos.z = (int)psState->m_vPos.z;
      if (iX || iY || iZ) {
        *pdwFlags |= PACK_POSITION;
        *(float*)pbOut = psState->m_vPos.x;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vPos.y;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vPos.z;
        pbOut += sizeof(float);
      }
    }
    if (IsDue(UPDATE_VELOCITY)) {
      iX = (int)psState->m_vVelocity.x - g_psSent->m_sVelocity.x;
      iY = (int)psState->m_vVelocity.y - g_psSent->m_sVelocity.y;
      iZ = (int)psState->m_vVelocity.z - g_psSent->m_sVelocity.z;
      uX = ABS(iX);
      uY = ABS(iY);
      uZ = ABS(iZ);
      if (uX < PACK_CHAR_LIMIT && uY < PACK_CHAR_LIMIT &&
          uZ < PACK_CHAR_LIMIT && !bFull) {
        *pdwFlags |= PACK_VELOCITY_CHAR;
        g_psSent->m_adwSent[UPDATE_VELOCITY_CHAR]++;
        *(char*)pbOut = iX;
        pbOut += sizeof(char);
        *(char*)pbOut = iY;
        pbOut += sizeof(char);
        *(char*)pbOut = iZ;
        pbOut += sizeof(char);
      } else if (uX < PACK_SHORT_LIMIT && uY < PACK_SHORT_LIMIT &&
                 uZ < PACK_SHORT_LIMIT && !bFull) {
        *pdwFlags |= PACK_VELOCITY_SHORT;
        g_psSent->m_adwSent[UPDATE_VELOCITY_SHORT]++;
        *(short*)pbOut = iX;
        pbOut += sizeof(short);
        *(short*)pbOut = iY;
        pbOut += sizeof(short);
        *(short*)pbOut = iZ;
        pbOut += sizeof(short);
      } else if (uX || uY || uZ ||
                 g_pcRandom->RandInt(1, PACK_REPEAT) == PACK_REPEAT) {
        *pdwFlags |= PACK_VELOCITY;
        g_psSent->m_adwSent[UPDATE_VELOCITY]--;
        *(float*)pbOut = psState->m_vVelocity.x;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vVelocity.y;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vVelocity.z;
        pbOut += sizeof(float);
      }
      g_psSent->m_sVelocity.x = (int)psState->m_vVelocity.x;
      g_psSent->m_sVelocity.y = (int)psState->m_vVelocity.y;
      g_psSent->m_sVelocity.z = (int)psState->m_vVelocity.z;
    }
    if (IsDue(UPDATE_WANT_VELOCITY)) {
      iX = (int)psState->m_vTargetVelocity.x - g_psSent->m_sTargetVelocity.x;
      iY = (int)psState->m_vTargetVelocity.y - g_psSent->m_sTargetVelocity.y;
      iZ = (int)psState->m_vTargetVelocity.z - g_psSent->m_sTargetVelocity.z;
      if (iX || iY || iZ || bFull) {
        uX = ABS(iX);
        uY = ABS(iY);
        uZ = ABS(iZ);
        if (uX < PACK_CHAR_LIMIT && uY < PACK_CHAR_LIMIT &&
            uZ < PACK_CHAR_LIMIT && !bFull) {
          *pdwFlags |= PACK_WANT_VELOCITY_CHAR;
          g_psSent->m_adwSent[UPDATE_WANT_VELOCITY_CHAR]++;
          *(char*)pbOut = iX;
          pbOut += sizeof(char);
          *(char*)pbOut = iY;
          pbOut += sizeof(char);
          *(char*)pbOut = iZ;
          pbOut += sizeof(char);
        } else if (uX < PACK_SHORT_LIMIT && uY < PACK_SHORT_LIMIT &&
                   uZ < PACK_SHORT_LIMIT && !bFull) {
          *pdwFlags |= PACK_WANT_VELOCITY_SHORT;
          g_psSent->m_adwSent[UPDATE_WANT_VELOCITY_SHORT]++;
          *(short*)pbOut = iX;
          pbOut += sizeof(short);
          *(short*)pbOut = iY;
          pbOut += sizeof(short);
          *(short*)pbOut = iZ;
          pbOut += sizeof(short);
        } else if (uX || uY || uZ ||
                   g_pcRandom->RandInt(1, PACK_REPEAT) == PACK_REPEAT) {
          *pdwFlags |= PACK_WANT_VELOCITY;
          g_psSent->m_adwSent[UPDATE_WANT_VELOCITY]--;
          *(float*)pbOut = psState->m_vTargetVelocity.x;
          pbOut += sizeof(float);
          *(float*)pbOut = psState->m_vTargetVelocity.y;
          pbOut += sizeof(float);
          *(float*)pbOut = psState->m_vTargetVelocity.z;
          pbOut += sizeof(float);
        }
        g_psSent->m_sTargetVelocity.x = (int)psState->m_vTargetVelocity.x;
        g_psSent->m_sTargetVelocity.y = (int)psState->m_vTargetVelocity.y;
        g_psSent->m_sTargetVelocity.z = (int)psState->m_vTargetVelocity.z;
      }
    }
    if (IsDue(UPDATE_ACCEL)) {
      iX = (int)psState->m_vAccel.x - g_psSent->m_sAccel.x;
      iY = (int)psState->m_vAccel.y - g_psSent->m_sAccel.y;
      iZ = (int)psState->m_vAccel.z - g_psSent->m_sAccel.z;
      if (iX || iY || iZ || bFull) {
        uX = ABS(iX);
        uY = ABS(iY);
        uZ = ABS(iZ);
        if (!bFull && uX < PACK_CHAR_LIMIT && uY < PACK_CHAR_LIMIT &&
            uZ < PACK_CHAR_LIMIT) {
          *pdwFlags |= PACK_ACCEL_CHAR;
          g_psSent->m_adwSent[UPDATE_ACCEL_CHAR]++;
          *(char*)pbOut = iX;
          pbOut += sizeof(char);
          *(char*)pbOut = iY;
          pbOut += sizeof(char);
          *(char*)pbOut = iZ;
          pbOut += sizeof(char);
        } else if (!bFull && uX < PACK_SHORT_LIMIT && uY < PACK_SHORT_LIMIT &&
                   uZ < PACK_SHORT_LIMIT) {
          *pdwFlags |= PACK_ACCEL_SHORT;
          g_psSent->m_adwSent[UPDATE_ACCEL_SHORT]++;
          *(short*)pbOut = iX;
          pbOut += sizeof(short);
          *(short*)pbOut = iY;
          pbOut += sizeof(short);
          *(short*)pbOut = iZ;
          pbOut += sizeof(short);
        } else if (uX || uY || uZ ||
                   g_pcRandom->RandInt(1, PACK_REPEAT) == PACK_REPEAT) {
          *pdwFlags |= PACK_ACCEL;
          g_psSent->m_adwSent[UPDATE_ACCEL]--;
          *(float*)pbOut = psState->m_vAccel.x;
          pbOut += sizeof(float);
          *(float*)pbOut = psState->m_vAccel.y;
          pbOut += sizeof(float);
          *(float*)pbOut = psState->m_vAccel.z;
          pbOut += sizeof(float);
        }
        g_psSent->m_sAccel.x = (int)psState->m_vAccel.x;
        g_psSent->m_sAccel.y = (int)psState->m_vAccel.y;
        g_psSent->m_sAccel.z = (int)psState->m_vAccel.z;
      }
    }
  }
  // the turn that the pilot asks for
  if ((psState->m_fTargetRoll != g_psSent->m_fTargetRoll &&
       IsDue(UPDATE_TURN_Z)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_Z;
    *(float*)pbOut = psState->m_fTargetRoll;
    pbOut += sizeof(float);
    g_psSent->m_fTargetRoll = psState->m_fTargetRoll;
  }
  if (((int)psState->m_fTargetPitch != (int)g_psSent->m_fTargetPitch &&
       IsDue(UPDATE_TURN_Y)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_Y;
    *(float*)pbOut = psState->m_fTargetPitch;
    pbOut += sizeof(float);
    g_psSent->m_fTargetPitch = psState->m_fTargetPitch;
  }
  if (((int)psState->m_fTargetYaw != (int)g_psSent->m_fTargetYaw &&
       IsDue(UPDATE_TURN_X)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_X;
    *(float*)pbOut = psState->m_fTargetYaw;
    pbOut += sizeof(float);
    g_psSent->m_fTargetYaw = psState->m_fTargetYaw;
  }
  // the controls that are pressed
  if (psState->m_dwControls != g_psSent->m_dwControls ||
      IsDue(UPDATE_CONTROLS)) {
    if ((int)psState->m_dwDirection < 0)
      psState->m_dwControls |= CONTROL_BACKWARDS;
    else
      psState->m_dwControls &= ~CONTROL_BACKWARDS;
    if (!((g_psSent->m_dwControls ^ psState->m_dwControls) &
          PACK_CONTROLS_HIGH) &&
        !bFull) {
      *pdwFlags |= PACK_CONTROLS_SHORT;
      g_psSent->m_adwSent[UPDATE_CONTROLS_SHORT]++;
      *(WORD*)pbOut = (WORD)psState->m_dwControls & (WORD)~CONTROL_HOLD;
      pbOut += sizeof(WORD);
    } else if (psState->m_dwControls != g_psSent->m_dwControls ||
               g_pcRandom->RandInt(1, PACK_REPEAT) == PACK_REPEAT) {
      *pdwFlags |= PACK_CONTROLS;
      *(DWORD*)pbOut = psState->m_dwControls & ~CONTROL_HOLD;
      pbOut += sizeof(DWORD);
    }
    g_psSent->m_dwControls = psState->m_dwControls;
  }
  // the turn that the ship has now
  if (((int)psState->m_vTurnRate.z != (int)g_psSent->m_fRollRate &&
       IsDue(UPDATE_TURN_NOW_Z)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_NOW_Z;
    *(float*)pbOut = psState->m_vTurnRate.z;
    pbOut += sizeof(float);
    g_psSent->m_fRollRate = psState->m_vTurnRate.z;
  }
  if (((int)psState->m_vTurnRate.y != (int)g_psSent->m_fPitchRate &&
       IsDue(UPDATE_TURN_NOW_Y)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_NOW_Y;
    *(float*)pbOut = psState->m_vTurnRate.y;
    pbOut += sizeof(float);
    g_psSent->m_fPitchRate = psState->m_vTurnRate.y;
  }
  if (((int)psState->m_vTurnRate.x != (int)g_psSent->m_fYawRate &&
       IsDue(UPDATE_TURN_NOW_X)) ||
      bFull) {
    *pdwFlags |= PACK_TURN_NOW_X;
    *(float*)pbOut = psState->m_vTurnRate.x;
    pbOut += sizeof(float);
    g_psSent->m_fYawRate = psState->m_vTurnRate.x;
  }
  // and how fast that turn changes
  if ((int)psState->m_vTurnAccel.z != (int)g_psSent->m_fRollAccel &&
      IsDue(UPDATE_TURN_ACCEL_Z)) {
    *pdwFlags |= PACK_TURN_ACCEL_Z;
    *(float*)pbOut = psState->m_vTurnAccel.z;
    pbOut += sizeof(float);
    g_psSent->m_fRollAccel = psState->m_vTurnAccel.z;
  }
  if ((int)psState->m_vTurnAccel.y != (int)g_psSent->m_fPitchAccel &&
      IsDue(UPDATE_TURN_ACCEL_Y)) {
    *pdwFlags |= PACK_TURN_ACCEL_Y;
    *(float*)pbOut = psState->m_vTurnAccel.y;
    pbOut += sizeof(float);
    g_psSent->m_fPitchAccel = psState->m_vTurnAccel.y;
  }
  if ((int)psState->m_vTurnAccel.x != (int)g_psSent->m_fYawAccel &&
      IsDue(UPDATE_TURN_ACCEL_X)) {
    *pdwFlags |= PACK_TURN_ACCEL_X;
    *(float*)pbOut = psState->m_vTurnAccel.x;
    pbOut += sizeof(float);
    g_psSent->m_fYawAccel = psState->m_vTurnAccel.x;
  }
  // the attitude: where the nose and the right wing point
  if (IsDue(UPDATE_AXES)) {
    float fX, fY, fZ;
    fX = psState->m_vDir.x * PACK_AXIS_SCALE;
    fY = psState->m_vDir.y * PACK_AXIS_SCALE;
    fZ = psState->m_vDir.z * PACK_AXIS_SCALE;
    iX = (int)fX - g_psSent->m_sDir.x;
    iY = (int)fY - g_psSent->m_sDir.y;
    iZ = (int)fZ - g_psSent->m_sDir.z;
    if (iX || iY || iZ || bFull) {
      uX = ABS(iX);
      uY = ABS(iY);
      uZ = ABS(iZ);
      if (uX < PACK_CHAR_LIMIT && uY < PACK_CHAR_LIMIT &&
          uZ < PACK_CHAR_LIMIT && !bFull) {
        *pdwFlags |= PACK_DIR_CHAR;
        g_psSent->m_adwSent[UPDATE_DIR_CHAR]++;
        *(char*)pbOut = iX;
        pbOut += sizeof(char);
        *(char*)pbOut = iY;
        pbOut += sizeof(char);
        *(char*)pbOut = iZ;
        pbOut += sizeof(char);
      } else if (uX < PACK_SHORT_LIMIT && uY < PACK_SHORT_LIMIT &&
                 uZ < PACK_SHORT_LIMIT && !bFull) {
        *pdwFlags |= PACK_DIR_SHORT;
        g_psSent->m_adwSent[UPDATE_DIR_SHORT]++;
        *(short*)pbOut = iX;
        pbOut += sizeof(short);
        *(short*)pbOut = iY;
        pbOut += sizeof(short);
        *(short*)pbOut = iZ;
        pbOut += sizeof(short);
      } else {
        *pdwFlags |= PACK_DIR;
        *(float*)pbOut = psState->m_vDir.x;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vDir.y;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vDir.z;
        pbOut += sizeof(float);
      }
      g_psSent->m_sDir.x = (int)fX;
      g_psSent->m_sDir.y = (int)fY;
      g_psSent->m_sDir.z = (int)fZ;
    }
    fX = psState->m_vRight.x * PACK_AXIS_SCALE;
    fY = psState->m_vRight.y * PACK_AXIS_SCALE;
    fZ = psState->m_vRight.z * PACK_AXIS_SCALE;
    iX = (int)fX - g_psSent->m_sRight.x;
    iY = (int)fY - g_psSent->m_sRight.y;
    iZ = (int)fZ - g_psSent->m_sRight.z;
    if (iX || iY || iZ || bFull) {
      uX = ABS(iX);
      uY = ABS(iY);
      uZ = ABS(iZ);
      if (uX < PACK_CHAR_LIMIT && uY < PACK_CHAR_LIMIT &&
          uZ < PACK_CHAR_LIMIT && !bFull) {
        *pdwFlags |= PACK_RIGHT_CHAR;
        g_psSent->m_adwSent[UPDATE_RIGHT_CHAR]++;
        *(char*)pbOut = iX;
        pbOut += sizeof(char);
        *(char*)pbOut = iY;
        pbOut += sizeof(char);
        *(char*)pbOut = iZ;
        pbOut += sizeof(char);
      } else if (uX < PACK_SHORT_LIMIT && uY < PACK_SHORT_LIMIT &&
                 uZ < PACK_SHORT_LIMIT && !bFull) {
        *pdwFlags |= PACK_RIGHT_SHORT;
        g_psSent->m_adwSent[UPDATE_RIGHT_SHORT]++;
        *(short*)pbOut = iX;
        pbOut += sizeof(short);
        *(short*)pbOut = iY;
        pbOut += sizeof(short);
        *(short*)pbOut = iZ;
        pbOut += sizeof(short);
      } else {
        *pdwFlags |= PACK_RIGHT;
        g_psSent->m_adwSent[UPDATE_RIGHT]++;
        *(float*)pbOut = psState->m_vRight.x;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vRight.y;
        pbOut += sizeof(float);
        *(float*)pbOut = psState->m_vRight.z;
        pbOut += sizeof(float);
      }
      g_psSent->m_sRight.x = (int)fX;
      g_psSent->m_sRight.y = (int)fY;
      g_psSent->m_sRight.z = (int)fZ;
    }
  }
  // the guns' rates of fire, all of them as soon as one has changed
  if (pcShip->m_pcSceneObj && (IsDue(UPDATE_GUNS) || bFull)) {
    bool bChanged = false;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = pcShip->m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode;
         pcNode = pcNode->GetNext()) {
      if (pcNode->GetItem()->IsGunSystem()) {
        CGunSystemData* pcGun = (CGunSystemData*)pcNode->GetItem();
        float fRate = pcGun->GetSentRate();
        if (fRate != pcGun->GetLastRate()) {
          pcGun->m_fSentRate = fRate;
          bChanged = true;
        }
      }
    }
    if (bChanged || bFull) {
      BYTE* pbCount = pbOut++;
      *pbCount = 0u;
      for (pcNode = pcShip->m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode;
           pcNode = pcNode->GetNext()) {
        if (pcNode->GetItem()->IsGunSystem()) {
          CGunSystemData* pcGun = (CGunSystemData*)pcNode->GetItem();
          (*pbCount)++;
          if (pcGun->m_dwId > PACK_MAX_GUN_ID)
            g_cLog.Printf(
                "WARNING CSystemPacker::PackSystemInfo Unique ID[%d] too large "
                "for 16-bit",
                pcGun->m_dwId);
          *(WORD*)pbOut = (WORD)pcGun->GetId();
          pbOut += sizeof(WORD);
          *pbOut++ = (BYTE)(pcGun->m_fSentRate * GUN_RATE_STEPS);
        }
      }
      *pdwFlags |= PACK_GUNS;
#if AOA_VERSION >= AOA_2_8_2
      if (pcShip->m_bSequentialFire || pcShip->m_bSimpleDamage)
#else
      if (pcShip->m_bSequentialFire)
#endif
        *pbCount |= GUNS_SEQUENTIAL;
    }
  }
  // the point that the ship aims at
  if (IsDue(UPDATE_GUESS)) {
#if AOA_VERSION >= AOA_2_9_2
    float fGuess = psSU->m_fGuessY;
    fGuess += psSU->m_fGuessZ;
    fGuess += psSU->m_fGuessX;
#elif AOA_VERSION >= AOA_2_8_2
    float fGuess = psSU->m_fGuessX + (psSU->m_fGuessY + psSU->m_fGuessZ);
#else
    float fGuess = psSU->m_fGuessX;
    fGuess += psSU->m_fGuessY;
    fGuess += psSU->m_fGuessZ;
#endif
    if (g_psSent->m_fGuess != fGuess) {
      g_psSent->m_fGuess = fGuess;
      *pdwFlags |= PACK_GUESS;
      *(float*)pbOut = psSU->m_fGuessX;
      pbOut += sizeof(float);
      *(float*)pbOut = psSU->m_fGuessY;
      pbOut += sizeof(float);
      *(float*)pbOut = psSU->m_fGuessZ;
      pbOut += sizeof(float);
    }
  }
  if (IsDue(UPDATE_THROTTLE)) {
    if (psState->m_sLimits.m_usMaxSpeed != g_psSent->m_usMaxSpeed) {
      g_psSent->m_usMaxSpeed = psState->m_sLimits.m_usMaxSpeed;
      *pdwFlags |= PACK_THROTTLE;
      *(DWORD*)pbOut = psState->m_sLimits.m_usMaxSpeed;
      pbOut += sizeof(WORD);  // the next part overwrites the upper half
    }
  }
  // What follows belongs to the second set of flags. First the targets in the
  // target windows
  bool bMore = false;
  int i;
  if (IsDue(UPDATE_TARGETS)) {
    START_MORE();
    *pdwFlags |= MORE_TARGETS;
    for (i = 0; i < g_pcWorld->m_pcTargets->m_ucEntries; i++) {
      *(DWORD*)pbOut = g_pcWorld->m_pcTargets->m_pdwWindowTarget[(BYTE)i];
      pbOut += sizeof(DWORD);
      CGameShip* pcTarget = g_pcWorld->m_pcTargets->GetEntry(i);
      if (pcTarget) {
        if (i == (BYTE)g_pcWorld->m_pcTargets->m_cWindow)
          *pbOut = pcTarget->GetDispSlot() | TARGET_SELECTED;
        else
          *pbOut = pcTarget->GetDispSlot();
      } else
        *pbOut = 0u;
      pbOut++;
    }
  }
  // the hits of the ship's own shots since the last update
  if (psSU->m_pcHitLog && IsDue(UPDATE_HITS)) {
    START_MORE();
    *pdwFlags |= MORE_HITS;
    if (psSU->m_pcHitLog->m_dwCount >= PACK_MAX_BYTE) return;
    *pbOut++ = (BYTE)psSU->m_pcHitLog->m_dwCount;
    for (i = 0; i < (int)psSU->m_pcHitLog->m_dwCount; i++) {
      *(DWORD*)pbOut = psSU->m_pcHitLog->m_adwNetIds[i];
      pbOut += sizeof(DWORD);
      *pbOut++ = psSU->m_pcHitLog->m_acGuns[i];
      *pbOut++ = psSU->m_pcHitLog->m_abHits[i];
    }
    g_pcWorld->m_pcHitLog->Clear();
  }
  // the ship's state as other players see it, and the player's connection
  if (psSU->m_psStatus) {
    if (IsDue(UPDATE_DAMAGE)) {
      if (psSU->m_psStatus->m_cDamageLevel) {
        START_MORE();
        *pdwFlags |= MORE_DAMAGE;
        *pbOut++ = psSU->m_psStatus->m_cDamageLevel;
      }
    }
    if (IsDue(UPDATE_PING)) {
      if (psSU->m_psStatus->m_dwPing) {
        START_MORE();
        DWORD dwPing = psSU->m_psStatus->m_dwPing / PACK_PING_UNIT;
        if (dwPing > PACK_MAX_BYTE) dwPing = PACK_MAX_BYTE;
        *pdwFlags |= MORE_PING;
        *pbOut++ = (BYTE)dwPing;
      }
    }
    if (IsDue(UPDATE_FPS)) {
      if (psSU->m_psStatus->m_byFps) {
        START_MORE();
        *pdwFlags |= MORE_FPS;
        *pbOut++ = psSU->m_psStatus->m_byFps;
      }
    }
    if (IsDue(UPDATE_SHIELDS)) {
      if (psSU->m_psStatus->m_sShields) {
        START_MORE();
        *pdwFlags |= MORE_SHIELDS;
        *(short*)pbOut = psSU->m_psStatus->m_sShields;
        pbOut += sizeof(short);
      }
    }
  }
  if (IsDue(UPDATE_ECM)) {
    if (psSU->m_cEcm) {
      START_MORE();
      *pdwFlags |= MORE_ECM;
      *pbOut++ = psSU->m_cEcm;
      *pbOut++ = psSU->m_cEccm;
    }
  }
  // the score, either the short form or the one with the shots
  if (IsDue(UPDATE_SCORE)) {
    if (psSU->m_psStats->m_bValid && !psSU->m_psStats->m_bFullStats) {
      START_MORE();
      *pdwFlags |= MORE_SCORE;
      *(short*)pbOut = psSU->m_psStats->m_sKills;
      pbOut += sizeof(short);
      *(short*)pbOut = psSU->m_psStats->m_sDeaths;
      pbOut += sizeof(short);
      *(short*)pbOut = psSU->m_sBounty;
      pbOut += sizeof(short);
      *(short*)pbOut = 0;
      pbOut += sizeof(short);
      *(long*)pbOut = psSU->m_psStats->m_lScore;
      pbOut += sizeof(long);
    }
  }
  if (IsDue(UPDATE_STATS)) {
    if (psSU->m_psStats->m_bFullStats) {
      START_MORE();
      *pdwFlags |= MORE_STATS;
      *(short*)pbOut = psSU->m_psStats->m_sKills;
      pbOut += sizeof(short);
      *(short*)pbOut = psSU->m_psStats->m_sDeaths;
      pbOut += sizeof(short);
      *(short*)pbOut = psSU->m_sBounty;
      pbOut += sizeof(short);
      *(short*)pbOut = 0;
      pbOut += sizeof(short);
      *(DWORD*)pbOut = psSU->m_psStats->m_dwShotsFired;
      pbOut += sizeof(DWORD);
      *(DWORD*)pbOut = psSU->m_psStats->m_dwShotsHit;
      pbOut += sizeof(DWORD);
      *(WORD*)pbOut = psSU->m_psStats->m_wServerStatA;
      pbOut += sizeof(WORD);
      *(DWORD*)pbOut = psSU->m_psStats->m_dwRatingWon;
      pbOut += sizeof(DWORD);
      *(DWORD*)pbOut = psSU->m_psStats->m_dwRatingLost;
      pbOut += sizeof(DWORD);
      *(long*)pbOut = psSU->m_psStats->m_lScore;
      pbOut += sizeof(long);
    }
  }
  // the numbers of the players who are allied with this one
  if (IsDue(UPDATE_ALLIED)) {
    if (psSU->m_psStats->m_bValid) {
      START_MORE();
      int j = 0;
      for (i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
        if (g_pcWorld->m_acSelf[i].m_iDisposition == DISP_ALLIED) j++;
      if (j) {
        *pdwFlags |= MORE_ALLIED;
        *pbOut++ = j;
        for (i = 1; i < g_pcWorld->m_ucMaxPlayers; i++) {
          if (g_pcWorld->m_acSelf[i].m_iDisposition == DISP_ALLIED) {
            *pbOut++ = i;
            j--;
          }
        }
        if (j)
          g_cLog.Printf("WARNING: j not 0 (was %d) after Allied packed", j);
      }
    }
  }
  if (IsDue(UPDATE_CHECKSUM)) {
    if (psSU->m_bHasChecksum) {
      START_MORE();
      *pdwFlags |= MORE_CHECKSUM;
      *(WORD*)pbOut = psSU->m_wChecksum;
      pbOut += sizeof(WORD);
    }
  }
  *pdwLen = pbOut - pbStart;
}

// FUNCTION: AOA_2_8_0 0x497B90
// ?Decode@CSystemPacker@@QAEHPAEPAUSPositionData@@K@Z
int CSystemPacker::Decode(BYTE* pbData, SPositionData* psSU, DWORD dwFlags) {
  int i;
  SShipState* psState = psSU->m_psState;
  STargetSlots* psTargets = psSU->m_psTargets;
  CGameShip* pcShip = psSU->m_pcShip;
  psSU->m_cEcm = 0;
  psSU->m_cEccm = 0;
  psSU->m_psStats->m_bValid = false;
  psSU->m_psStats->m_bFullStats = false;
  psSU->m_bHasChecksum = false;
  if (psSU->m_pcHitLog) psSU->m_pcHitLog->m_dwCount = 0u;
  BYTE* pbStart = pbData;
  // The parts stand one behind the other, and each flag says that one of them
  // is there. Vectors come whole, or as small changes of two bytes or one byte
  // for each number.
  if (dwFlags & PACK_POSITION) {
    psState->m_vTargetPos.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetPos.y = *(float*)pbData;
    pbData += sizeof(float);
    D3DVECTOR& rvPos = psState->m_vTargetPos;
    rvPos.z = *(float*)pbData;
    pbData += sizeof(float);
    if (pcShip->m_bSnapToServer) psState->SetPos(rvPos.x, rvPos.y, rvPos.z);
  }
  // most vectors come whole, or as a difference in 16 or 8 bits
  if (dwFlags & PACK_VELOCITY) {
    psState->m_vVelocity.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vVelocity.y = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vVelocity.z = *(float*)pbData;
    pbData += sizeof(float);
  } else if (dwFlags & PACK_VELOCITY_SHORT) {
    psState->m_vVelocity.x += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vVelocity.y += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vVelocity.z += *(short*)pbData;
    pbData += sizeof(short);
  } else if (dwFlags & PACK_VELOCITY_CHAR) {
    psState->m_vVelocity.x += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vVelocity.y += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vVelocity.z += *(char*)pbData;
    pbData += sizeof(char);
  }
  if (dwFlags & PACK_WANT_VELOCITY) {
    psState->m_vTargetVelocity.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetVelocity.y = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetVelocity.z = *(float*)pbData;
    pbData += sizeof(float);
  } else if (dwFlags & PACK_WANT_VELOCITY_SHORT) {
    psState->m_vTargetVelocity.x += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vTargetVelocity.y += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vTargetVelocity.z += *(short*)pbData;
    pbData += sizeof(short);
  } else if (dwFlags & PACK_WANT_VELOCITY_CHAR) {
    psState->m_vTargetVelocity.x += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vTargetVelocity.y += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vTargetVelocity.z += *(char*)pbData;
    pbData += sizeof(char);
  }
  if (dwFlags & PACK_ACCEL) {
    psState->m_vAccel.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vAccel.y = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vAccel.z = *(float*)pbData;
    pbData += sizeof(float);
  } else if (dwFlags & PACK_ACCEL_SHORT) {
    psState->m_vAccel.x += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vAccel.y += *(short*)pbData;
    pbData += sizeof(short);
    psState->m_vAccel.z += *(short*)pbData;
    pbData += sizeof(short);
  } else if (dwFlags & PACK_ACCEL_CHAR) {
    psState->m_vAccel.x += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vAccel.y += *(char*)pbData;
    pbData += sizeof(char);
    psState->m_vAccel.z += *(char*)pbData;
    pbData += sizeof(char);
  }
  // turning, one axis at a time
  if (dwFlags & PACK_TURN_Z) {
    psState->m_fTargetRoll = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_Y) {
    psState->m_fTargetPitch = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_X) {
    psState->m_fTargetYaw = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_CONTROLS) {
    psState->m_dwControls = *(DWORD*)pbData;
    pbData += sizeof(DWORD);
    psState->KeepControls();
  } else if (dwFlags & PACK_CONTROLS_SHORT) {
    psState->m_dwControls = *(short*)pbData;
    pbData += sizeof(short);
    psState->KeepControls();
  }
  if (dwFlags & PACK_TURN_NOW_Z) {
    psState->m_vTurnRate.z = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_NOW_Y) {
    psState->m_vTurnRate.y = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_NOW_X) {
    psState->m_vTurnRate.x = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_ACCEL_Z) {
    psState->m_vTurnAccel.z = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_ACCEL_Y) {
    psState->m_vTurnAccel.y = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_TURN_ACCEL_X) {
    psState->m_vTurnAccel.x = *(float*)pbData;
    pbData += sizeof(float);
  }
  // the axes: the nose and the right side
  if (dwFlags & PACK_DIR) {
    psState->m_vTargetDir.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetDir.y = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetDir.z = *(float*)pbData;
    pbData += sizeof(float);
  } else if (dwFlags & PACK_DIR_SHORT) {
    psState->m_vTargetDir.x += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
    psState->m_vTargetDir.y += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
    psState->m_vTargetDir.z += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
  } else if (dwFlags & PACK_DIR_CHAR) {
    psState->m_vTargetDir.x += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
    psState->m_vTargetDir.y += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
    psState->m_vTargetDir.z += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
  }
  if (dwFlags & PACK_RIGHT) {
    psState->m_vTargetRight.x = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetRight.y = *(float*)pbData;
    pbData += sizeof(float);
    psState->m_vTargetRight.z = *(float*)pbData;
    pbData += sizeof(float);
  } else if (dwFlags & PACK_RIGHT_SHORT) {
    psState->m_vTargetRight.x += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
    psState->m_vTargetRight.y += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
    psState->m_vTargetRight.z += *(short*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(short);
  } else if (dwFlags & PACK_RIGHT_CHAR) {
    psState->m_vTargetRight.x += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
    psState->m_vTargetRight.y += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
    psState->m_vTargetRight.z += *(char*)pbData * PACK_AXIS_UNIT;
    pbData += sizeof(char);
  }
  // The rate of each gun. m_pdwBuffer counts how often a number has come, since
  // several guns can have the same.
  if (dwFlags & PACK_GUNS) {
    memset(m_pdwBuffer, 0, m_dwSize * sizeof(DWORD));
    BYTE ucGuns = *pbData++;
    pcShip->m_bSequentialFire = ucGuns >> GUNS_SEQUENTIAL_SHIFT;
    ucGuns &= ~GUNS_SEQUENTIAL;
    for (i = 0; i < ucGuns; i++) {
      unsigned int uGun = *(WORD*)pbData;
      pbData += sizeof(WORD);
      float fRate = *pbData / GUN_RATE_STEPS;
      if (pcShip->m_pcSceneObj) {
        CGunSystemData* pcGun =
            (CGunSystemData*)pcShip->m_pcSceneObj->FindGunById(
                uGun, m_pdwBuffer[uGun]);
        if (pcGun) pcGun->SetRate(fRate);
        m_pdwBuffer[uGun]++;
      }
      pbData++;
    }
  }
  psSU->m_fGuessX = 0.0f;
  psSU->m_fGuessY = 0.0f;
  psSU->m_fGuessZ = 0.0f;
  if (dwFlags & PACK_GUESS) {
    psSU->m_fGuessX = *(float*)pbData;
    pbData += sizeof(float);
    psSU->m_fGuessY = *(float*)pbData;
    pbData += sizeof(float);
    psSU->m_fGuessZ = *(float*)pbData;
    pbData += sizeof(float);
  }
  if (dwFlags & PACK_THROTTLE) {
    psState->m_sLimits.m_usMaxSpeed = *(WORD*)pbData;
    pbData += sizeof(WORD);
  }
  // the rarer parts have flags of their own
  if (dwFlags & PACK_MORE) {
    dwFlags = *(DWORD*)pbData;
    pbData += sizeof(DWORD);
    if (dwFlags & MORE_TARGETS) {
      for (i = 0; i < TARGETWIN_COUNT; i++) {
        psTargets->m_adwIds[i] = *(DWORD*)pbData;
        pbData += sizeof(DWORD);
        BYTE ucSlot = *pbData++;
        if (ucSlot & TARGET_SELECTED) {
          ucSlot &= ~TARGET_SELECTED;
          psTargets->m_dwTarget = psTargets->m_adwIds[i];
        }
        CPlayer* pcSelf = g_pcWorld->FindSelfByNetId(psTargets->m_adwIds[i]);
        if (pcSelf) psTargets->m_adwDispSlots[(BYTE)pcSelf->m_dwNetId] = ucSlot;
      }
    }
    if (dwFlags & MORE_HITS) {
      psSU->m_pcHitLog->m_dwCount = *pbData++;
      for (i = 0; i < (int)psSU->m_pcHitLog->m_dwCount; i++) {
        psSU->m_pcHitLog->m_adwNetIds[i] = *(DWORD*)pbData;
        pbData += sizeof(DWORD);
        psSU->m_pcHitLog->m_acGuns[i] = *pbData++;
        psSU->m_pcHitLog->m_abHits[i] = *pbData++;
      }
    }
    if (dwFlags & MORE_DAMAGE) psSU->m_psStatus->m_cDamageLevel = *pbData++;
    if (dwFlags & MORE_PING) {
      psSU->m_psStatus->m_dwPing = *pbData++;
      psSU->m_psStatus->m_dwPing *= PACK_PING_UNIT;
    }
    if (dwFlags & MORE_FPS) psSU->m_psStatus->m_byFps = *pbData++;
    if (dwFlags & MORE_SHIELDS) {
      psSU->m_psStatus->m_sShields = *(short*)pbData;
      pbData += sizeof(short);
    }
    if (dwFlags & MORE_ECM) {
      psSU->m_cEcm = *pbData++;
      psSU->m_cEccm = *pbData++;
    } else
      psSU->m_cEcm = 0;
    if (dwFlags & MORE_SCORE) {
      psSU->m_psStats->m_bValid = true;
      psSU->m_psStats->m_sKills = *(short*)pbData;
      pbData += sizeof(short);
      psSU->m_psStats->m_sDeaths = *(short*)pbData;
      pbData += sizeof(short);
      psSU->m_sBounty = (short)*(long*)pbData;
      pbData += sizeof(long);
      psSU->m_psStats->m_lScore = *(long*)pbData;
      pbData += sizeof(long);
    }
    if (dwFlags & MORE_STATS) {
      psSU->m_psStats->m_bFullStats = true;
      psSU->m_psStats->m_sKills = *(short*)pbData;
      pbData += sizeof(short);
      psSU->m_psStats->m_sDeaths = *(short*)pbData;
      pbData += sizeof(short);
      psSU->m_sBounty = (short)*(long*)pbData;
      pbData += sizeof(long);
      psSU->m_psStats->m_dwShotsFired = *(DWORD*)pbData;
      pbData += sizeof(DWORD);
      psSU->m_psStats->m_dwShotsHit = *(DWORD*)pbData;
      pbData += sizeof(DWORD);
      psSU->m_psStats->m_wServerStatA = *(WORD*)pbData;
      // m_dwRatingWon and m_dwRatingLost stand behind it
      pbData += sizeof(WORD) + 2u * sizeof(DWORD);
      psSU->m_psStats->m_lScore = *(long*)pbData;
      pbData += sizeof(long);
    }
    if (dwFlags & MORE_HOSTILES) {
      if (!psSU->pubHostiles)
        g_cLog.Printf("WARNING: psSU->pubHostiles was NULL");
      else
        for (int j = 0; j < psSU->m_iPlayers + 1; j++)
          psSU->pubHostiles[j] = 0u;
      for (i = *pbData++; i > 0; i--) {
        if (psSU->pubHostiles) psSU->pubHostiles[i] = *pbData;
        pbData++;
      }
    }
    if (dwFlags & MORE_ALLIED) {
      if (!psSU->pubAllied)
        g_cLog.Printf("WARNING: psSU->pubAllied was NULL");
      else {
        for (i = 0; i < psSU->m_iPlayers + 1; i++) psSU->pubAllied[i] = 0u;
        for (i = *pbData++; i > 0; i--)
          psSU->pubAllied[*pbData++] = DISP_ALLIED;
      }
    }
    if (dwFlags & MORE_CHECKSUM) {
      psSU->m_bHasChecksum = true;
      psSU->m_wChecksum = *(WORD*)pbData;
      pbData += sizeof(WORD);
    }
    return pbData - pbStart;
  }
  return pbData - pbStart;
}
