// Original file name unknown (UtilCode). No __FILE__ string survives for it.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on

// the headers below need these first
#include "Compress.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Comm.hpp"
#include "LogFile.hpp"

#include "AoAAssert.hpp"

#define COMP_WORK_SIZE 0x10000u
#define MAX_PASSES 3u
#define SMALL_WORK_SIZE 0x100u
// each byte of flags stands before the data of so many
#define BYTES_PER_FLAGS 8u
#define SMALL_HASH_SHIFT 2
#define HASH_SHIFT 4

// FUNCTION: AOA_2_8_0 0x56C680
CCompress::CCompress() {
  memset(this, 0, sizeof(*this));
  m_pbWork = new BYTE[COMP_WORK_SIZE];
  m_pbUnusedByte = new BYTE[1];
}

// FUNCTION: AOA_2_8_0 0x56C6B0
CCompress::~CCompress() {
  SAFE_DELETE_ARRAY(m_pbWork);
  SAFE_DELETE_ARRAY(m_pbUnusedByte);
}

// Packs, several times over if that helps, and appends a byte that tells how
// (and the check sum in front of it).
// FUNCTION: AOA_2_8_0 0x56C6F0
BYTE* CCompress::Compress(BYTE* pbSrc, unsigned int* puLen, bool bSmall,
                          bool bCrc, bool bMultiPass) {
  unsigned int uPrev = *puLen;
  unsigned int uLen = uPrev;
  if (uPrev == 0u) return pbSrc;

  m_byPasses = 0u;
  m_byRatio = 1u;
  m_bCrc = true;
  if (bCrc) {
    m_wCrc = CalcCrc16(pbSrc, uLen, 0u);
    uPrev = uLen;
  }

  BYTE* pbCur = Pass(pbSrc, &uLen, bSmall, false);

  // no gain: store it as it is
  if (uPrev < uLen - 1u) {
    uLen = uPrev;
    if (bCrc) {
      delete[] pbCur;
      pbCur = new BYTE[uLen + COMP_CRC_TRAILER_LEN];
      memcpy(pbCur, pbSrc, uLen);
      delete[] pbSrc;
      *(WORD*)&pbCur[uLen] = m_wCrc;
      pbCur[uLen + COMP_CRC_LEN] = bSmall
                                       ? COMP_SMALL + COMP_STORED + COMP_HAS_CRC
                                       : COMP_STORED + COMP_HAS_CRC;
      uLen += COMP_CRC_TRAILER_LEN;
    } else {
      delete[] pbCur;
      pbCur = new BYTE[uLen + 1u];
      memcpy(pbCur, pbSrc, uLen);
      delete[] pbSrc;
      pbCur[uLen] = bSmall ? COMP_SMALL + COMP_STORED : COMP_STORED;
      uLen++;
    }
    *puLen = uLen;
    return pbCur;
  }

  delete[] pbSrc;
  m_byRatio = __max(uPrev / uLen + 1u, m_byRatio);
  if (!bMultiPass) {
    m_byPasses++;
  } else {
    for (;;) {
      uPrev = uLen;
      BYTE* pbNext = Pass(pbCur, &uLen, bSmall, false);
      m_byRatio = __max(uPrev / uLen + 1u, m_byRatio);
      m_byPasses++;
      if (uPrev <= uLen || m_byPasses >= MAX_PASSES) {
        uLen = uPrev;
        delete[] pbNext;
        break;
      }
      delete[] pbCur;
      pbCur = pbNext;
    }
  }

  // what the unpacker has to know
  BYTE* pbOut;
  if (bCrc) {
    pbOut = new BYTE[uLen + COMP_CRC_TRAILER_LEN];
    memcpy(pbOut, pbCur, uLen);
    pbOut[uLen + COMP_CRC_LEN] =
        (m_byRatio << COMP_RATIO_SHIFT) + m_byPasses | COMP_HAS_CRC;
    if (bSmall) pbOut[uLen + COMP_CRC_LEN] |= COMP_SMALL;
    *(WORD*)&pbOut[uLen] = m_wCrc;
    uLen += COMP_CRC_TRAILER_LEN;
  } else {
    pbOut = new BYTE[uLen + 1u];
    memcpy(pbOut, pbCur, uLen);
    pbOut[uLen] = (m_byRatio << COMP_RATIO_SHIFT) + m_byPasses;
    if (bSmall) pbOut[uLen] |= COMP_SMALL;
    uLen++;
  }
  delete[] pbCur;
  *puLen = uLen;
  return pbOut;
}

// Packs the data where it lies, over and over with bMultiPass until it no
// longer gets smaller. One byte behind it says how it was packed, with the
// checksum of the plain data in front of that byte if bCrc.
// FUNCTION: AOA_2_8_0 0x56C9C0
void CCompress::CompressInPlace(BYTE* pbBuf, unsigned int* puLen, bool bSmall,
                                bool bCrc, bool bMultiPass) {
  unsigned int uLen = *puLen;
  m_byPasses = 0u;
  m_byRatio = 1u;
  if (bCrc) {
    m_bCrc = true;
    m_wCrc = CalcCrc16(pbBuf, uLen, 0u);
  } else {
    m_bCrc = false;
  }

  unsigned int uPrev = uLen;
  BYTE* pbCur = Pass(pbBuf, &uLen, bSmall, false);
  if (pbCur == NULL) return;

  if (uPrev < uLen - 1u) {
    // compressing made it bigger: leave the data as is
    uLen = uPrev;
    delete[] pbCur;
    if (bCrc) {
      *(WORD*)&pbBuf[uLen] = m_wCrc;
      pbBuf[uLen + COMP_CRC_LEN] = bSmall
                                       ? COMP_SMALL + COMP_STORED + COMP_HAS_CRC
                                       : COMP_STORED + COMP_HAS_CRC;
      uLen += COMP_CRC_TRAILER_LEN;
    } else {
      pbBuf[uLen] = bSmall ? COMP_SMALL + COMP_STORED : COMP_STORED;
      uLen++;
    }
    *puLen = uLen;
    return;
  }

  m_byRatio = __max(uPrev / uLen + 1u, m_byRatio);
  if (!bMultiPass) {
    m_byPasses++;
  } else {
    for (;;) {
      uPrev = uLen;
      BYTE* pbNext = Pass(pbCur, &uLen, bSmall, false);
      m_byRatio = __max(uPrev / uLen + 1u, m_byRatio);
      m_byPasses++;
      if (uPrev <= uLen || m_byPasses >= MAX_PASSES) {
        uLen = uPrev;
        delete[] pbNext;
        break;
      }
      delete[] pbCur;
      pbCur = pbNext;
    }
  }

  if (bCrc) {
    memcpy(pbBuf, pbCur, uLen);
    pbBuf[uLen + COMP_CRC_LEN] =
        (m_byRatio << COMP_RATIO_SHIFT) + m_byPasses | COMP_HAS_CRC;
    if (bSmall) pbBuf[uLen + COMP_CRC_LEN] |= COMP_SMALL;
    *(WORD*)&pbBuf[uLen] = m_wCrc;
    uLen += COMP_CRC_TRAILER_LEN;
  } else {
    memcpy(pbBuf, pbCur, uLen);
    pbBuf[uLen] = (m_byRatio << COMP_RATIO_SHIFT) + m_byPasses;
    if (bSmall) pbBuf[uLen] |= COMP_SMALL;
    uLen++;
  }
  delete[] pbCur;
  *puLen = uLen;
}

// what the last byte says about the buffer
static inline void ReadTrailer(CCompress* pcCompress,
                               const SCompTrailer* psTrailer) {
  pcCompress->m_byRatio = psTrailer->uRatio;
  pcCompress->m_byPasses = psTrailer->uPasses;
  pcCompress->m_bSmall = psTrailer->bSmall;
  pcCompress->m_bCrc = psTrailer->bCrc;
}

// Undoes CompressInPlace into a new buffer. Data that was not packed comes back
// in the old one. m_bCrc is false afterwards if the checksum is wrong.
// FUNCTION: AOA_2_8_0 0x56CC00
char* CCompress::Expand(char* pcBuf, unsigned int* puLen) {
  unsigned int uLen = *puLen;
  SCompTrailer* psTrailer = (SCompTrailer*)&pcBuf[uLen - 1u];
  ReadTrailer(this, psTrailer);
  uLen--;
  if (m_bCrc) {
    m_wCrc = CONTAINING_RECORD(psTrailer, SCompCrcTrailer, sTrailer)->wCrc;
    uLen -= COMP_CRC_LEN;
  }
  if (m_byPasses) {
    BYTE* pbData = DoDecompress((BYTE*)pcBuf, &uLen, m_bSmall, m_byRatio, true);
    for (BYTE i = 1u; i < m_byPasses; i++)
      pbData = DoDecompress(pbData, &uLen, m_bSmall, m_byRatio, true);
    pcBuf = new char[uLen];
    memcpy(pcBuf, pbData, uLen);
    delete[] pbData;
  }
  if (m_bCrc && CalcCrc16((BYTE*)pcBuf, uLen, 0u) != m_wCrc) {
    m_bCrc = false;
    *puLen = uLen;
    return pcBuf;
  }
  *puLen = uLen;
  return pcBuf;
}

// Undoes CompressInPlace where the data lies. If the result does not fit into
// uMax bytes, the buffer stays as it was.
// FUNCTION: AOA_2_8_0 0x56CD30
void CCompress::Decompress(BYTE* pbBuf, unsigned int* puLen,
                           unsigned int uMax) {
  unsigned int uLen = *puLen;
  SCompTrailer* psTrailer = (SCompTrailer*)&pbBuf[uLen - 1u];
  ReadTrailer(this, psTrailer);
  uLen--;
  if (m_bCrc) {
    m_wCrc = CONTAINING_RECORD(psTrailer, SCompCrcTrailer, sTrailer)->wCrc;
    uLen -= COMP_CRC_LEN;
  }
  BYTE* pbData = new BYTE[uLen + 1u];
  memcpy(pbData, pbBuf, uLen);
  if (m_byPasses) {
    pbData = DoDecompress(pbData, &uLen, m_bSmall, m_byRatio, true);
    if (uLen >= uMax) {
      delete[] pbData;
      m_bCrc = false;
      return;
    }
    for (BYTE i = 1u; i < m_byPasses; i++) {
      pbData = DoDecompress(pbData, &uLen, m_bSmall, m_byRatio, true);
      if (uLen >= uMax) break;
    }
  }
  if (uLen >= uMax) {
    delete[] pbData;
    m_bCrc = false;
    return;
  }
  memcpy(pbBuf, pbData, uLen);
  if (m_bCrc && CalcCrc16(pbData, uLen, 0u) != m_wCrc) m_bCrc = false;
  delete[] pbData;
  *puLen = uLen;
}

// The Predictor scheme of RFC 1978: a table remembers which byte came last
// after the bytes before it; a flag bit says that it was right again.
// FUNCTION: AOA_2_8_0 0x56CEA0
BYTE* CCompress::Pass(BYTE* pbSrc, unsigned int* puLen, bool bSmall,
                      bool bFree) {
  BYTE* pbOut =
      new BYTE[*puLen + (*puLen + BYTES_PER_FLAGS - 1u) / BYTES_PER_FLAGS];
  BYTE* pbDest = pbOut;
  BYTE* pbIn = pbSrc;
  if (bSmall) {
    memset(m_pbWork, 0, SMALL_WORK_SIZE);
    m_wHash = 0u;
    while (*puLen) {
      BYTE* pbFlags = pbOut++;
      int iFlags = 0;
      int iMask = 1;
      for (unsigned int i = 0u; i < BYTES_PER_FLAGS; i++, iMask <<= 1) {
        if (*puLen == 0u) break;
        if (m_pbWork[m_wHash] == *pbIn)
          iFlags |= iMask;
        else {
          m_pbWork[m_wHash] = *pbIn;
          *pbOut++ = *pbIn;
        }
        m_wHash = (BYTE)((m_wHash << SMALL_HASH_SHIFT) ^ *pbIn);
        pbIn++;
        (*puLen)--;
      }
      *pbFlags = iFlags;
    }
  } else {
    memset(m_pbWork, 0, COMP_WORK_SIZE);
    m_wHash = 0u;
    while (*puLen) {
      BYTE* pbFlags = pbOut++;
      int iFlags = 0;
      int iMask = 1;
      for (unsigned int i = 0u; i < BYTES_PER_FLAGS; i++, iMask <<= 1) {
        if (*puLen == 0u) break;
        if (m_pbWork[m_wHash] == *pbIn)
          iFlags |= iMask;
        else {
          m_pbWork[m_wHash] = *pbIn;
          *pbOut++ = *pbIn;
        }
        m_wHash = (m_wHash << HASH_SHIFT) ^ *pbIn;
        pbIn++;
        (*puLen)--;
      }
      *pbFlags = iFlags;
    }
  }
  *puLen = pbOut - pbDest;
  if (bFree) delete[] pbSrc;
  return pbDest;
}

// Undoes one pass: a set bit says that the table guessed the byte, a clear one
// that it follows.
// FUNCTION: AOA_2_8_0 0x56D030
BYTE* CCompress::DoDecompress(BYTE* pbSrc, unsigned int* puLen, bool bSmall,
                              BYTE byRatio, bool bFree) {
  int iFlags;
  BYTE* pbIn = pbSrc;
  int iMax = (byRatio + 1u) * *puLen + 1u;
  BYTE* pbOut = new BYTE[iMax];
  BYTE* pbDest = pbOut;
  m_wHash = 0u;
  if (bSmall) {
    memset(m_pbWork, 0, SMALL_WORK_SIZE);
    for (;;) {
      iFlags = *pbIn++;
      int iMask = 1;
      for (unsigned int i = 0u; i < BYTES_PER_FLAGS; i++, iMask <<= 1) {
        if (iFlags & iMask)
          *pbOut = m_pbWork[m_wHash];
        else {
          if (--*puLen == 0u) {
            *puLen = pbOut - pbDest;
            if (bFree) delete[] pbSrc;
            return pbDest;
          }
          m_pbWork[m_wHash] = *pbIn++;
          *pbOut = pbIn[-1];
        }
        m_wHash = (BYTE)((m_wHash << SMALL_HASH_SHIFT) ^ *pbOut);
        pbOut++;
        if (pbOut - pbDest >= iMax) {
          g_cLog.Printf(
              "PANIC!!! CCompress::DoDecompress Trying to overflow! <1>");
          *puLen = pbOut - pbDest;
          if (bFree) delete[] pbSrc;
          return pbDest;
        }
      }
      if (--*puLen == 0u) {
        *puLen = pbOut - pbDest;
        if (bFree) delete[] pbSrc;
        return pbDest;
      }
    }
  } else {
    memset(m_pbWork, 0, COMP_WORK_SIZE);
    for (;;) {
      iFlags = *pbIn++;
      int iMask = 1;
      for (unsigned int i = 0u; i < BYTES_PER_FLAGS; i++, iMask <<= 1) {
        if (iFlags & iMask)
          *pbOut = m_pbWork[m_wHash];
        else {
          if (--*puLen == 0u) {
            *puLen = pbOut - pbDest;
            if (bFree) delete[] pbSrc;
            return pbDest;
          }
          m_pbWork[m_wHash] = *pbIn++;
          *pbOut = pbIn[-1];
        }
        m_wHash = (m_wHash << HASH_SHIFT) ^ *pbOut;
        pbOut++;
        if (pbOut - pbDest >= iMax) {
          g_cLog.Printf(
              "PANIC!!! CCompress::DoDecompress Trying to overflow! <2>");
          *puLen = pbOut - pbDest;
          if (bFree) delete[] pbSrc;
          return pbDest;
        }
      }
      if (--*puLen == 0u) {
        *puLen = pbOut - pbDest;
        if (bFree) delete[] pbSrc;
        return pbDest;
      }
    }
  }
}
