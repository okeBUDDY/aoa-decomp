// CCipher (0x56D250-0x56D5F0). Original file name unknown (UtilCode). In the
// exe the key stands behind the texts of CCompress::DoDecompress; VC6 puts a
// table in front of a file's own texts, so this was another file than
// Compress.cpp.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#include <stdlib.h>
#include <string.h>
#include "Comm.hpp"
#include "Random.hpp"

// The key that Encrypt and Decrypt take when they get none.
// GLOBAL: AOA_2_8_0 0x5E1548
BYTE g_abCipherKey[CIPHER_KEY_SIZE] = {
    0x2Au, 0x40u, 0x28u, 0x1Cu, 0xF9u, 0x26u, 0x3Au, 0x9Eu, 0xF3u, 0xC4u, 0xA6u,
    0xC6u, 0xF1u, 0x53u, 0x6Fu, 0xA1u, 0x1Bu, 0x3Cu, 0xA8u, 0x94u, 0x1Eu, 0x30u,
    0xD0u, 0x12u, 0x29u, 0xECu, 0xBBu, 0xB9u, 0x5Cu, 0x7Fu, 0x0Du, 0xDEu, 0xB4u,
    0x3Eu, 0x68u, 0x24u, 0x16u, 0x70u, 0x39u, 0xE8u, 0xB0u, 0xDFu, 0xC9u, 0x74u,
    0x6Cu, 0xE7u, 0xFEu, 0x6Eu, 0xCEu, 0x4Bu, 0xB5u, 0x03u, 0x2Bu, 0xD5u, 0x62u,
    0x6Du, 0x5Du, 0x88u, 0x64u, 0x13u, 0xC5u, 0x84u, 0x09u, 0x89u, 0x95u, 0xF0u,
    0x31u, 0x69u, 0x57u, 0xA5u, 0xB1u, 0x46u, 0x5Bu, 0x3Du, 0xAAu, 0xD7u, 0xEFu,
    0x2Du, 0xAEu, 0x22u, 0x5Au, 0x91u, 0x4Cu, 0xDDu, 0x14u, 0x48u, 0xC3u, 0xF4u,
    0x9Du, 0xCDu, 0xF8u, 0x17u, 0x38u, 0x5Fu, 0x18u, 0xC2u, 0x65u, 0xE5u, 0x96u,
    0x19u, 0x78u, 0x23u, 0x44u, 0x7Cu, 0x15u, 0x8Du, 0x4Eu, 0x20u, 0x21u, 0xB2u,
    0x4Fu, 0x8Fu, 0xE1u, 0xBCu, 0x81u, 0x25u, 0x5Eu, 0x7Bu, 0xE0u, 0x72u, 0x52u,
    0x1Fu, 0x00u, 0x50u, 0xD1u, 0x0Fu, 0x43u, 0x92u};  // the rest is 0

static inline void SwapBytes(BYTE& rbyA, BYTE& rbyB) {
  BYTE bySave = rbyA;
  rbyA = rbyB;
  rbyB = bySave;
}

// FUNCTION: AOA_2_8_0 0x56D250
// ?Init@CCipher@@QAEXPBE@Z
// FUNCTION: AOA_2_9_2 0x52AC80
// ?Init@CCipher@@QAEXPBE@Z
void CCipher::Init(const BYTE* pbKey) {
  if (pbKey == NULL) {
    // every value once, shuffled
    CRandom cRandom;
    int i;
    for (i = 0; i < CIPHER_KEY_SIZE; i++) m_abState[i] = i;
    for (i = 0; i < CIPHER_KEY_SIZE; i++) {
      BYTE byOther = cRandom.RandRange(i, CIPHER_KEY_SIZE - 1);
      SwapBytes(m_abState[i], m_abState[byOther]);
    }
  } else
    memcpy(m_abState, pbKey, sizeof(m_abState));
}

// FUNCTION: AOA_2_8_0 0x56D400
// ?Encrypt@CCipher@@QAEXPAEIPBE@Z
void CCipher::Encrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey) {
  if (uLen < 2u) return;
  const BYTE* pbK = m_abState;
  if (pbKey != NULL) pbK = pbKey;
  uLen--;
  BYTE byA, byOld;
  unsigned int i = 0u;
  do {
    byA = pbK[(BYTE)(i + 3u)] + pbData[i];
    byOld = byA;
    byA ^= (pbK[(BYTE)(i + 4u)] + pbData[i + 1u]) ^ pbK[(BYTE)i];
    pbData[i + 1u] = byA;
    pbData[i] = pbK[(BYTE)(i + 1u)] ^ byOld ^ byA;
    i++;
  } while (i < uLen);
  int j = uLen - 1u;
  do {
    byA = pbData[j];
    byOld = byA;
    byA ^= pbK[(BYTE)(j + 2)] ^ pbData[j + 1];
    pbData[j + 1] = byA;
    pbData[j] = pbK[(BYTE)(j + 3)] ^ byOld ^ byA;
    j--;
  } while (j != 0);
}

// FUNCTION: AOA_2_8_0 0x56D4F0
// ?Decrypt@CCipher@@QAEXPAEIPBE@Z
void CCipher::Decrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey) {
  if (uLen < 2u) return;
  uLen--;
  const BYTE* pbK = m_abState;
  if (pbKey != NULL) pbK = pbKey;
  BYTE byA, byOld;
  unsigned int i = 1u;
  do {
    byA = pbData[i + 1u];
    byOld = byA;
    byA ^= pbData[i] ^ pbK[(BYTE)(i + 3u)];
    pbData[i] = byA;
    pbData[i + 1u] = pbK[(BYTE)(i + 2u)] ^ byOld ^ byA;
    i++;
  } while (uLen - 1u >= i);
  i = uLen - 1u;
  do {
    byA = pbData[i + 1u];
    byOld = byA;
    byA ^= pbData[i] ^ pbK[(BYTE)(i + 1u)];
    pbData[i] = byA - pbK[(BYTE)(i + 3u)];
    pbData[i + 1u] = (pbK[(BYTE)i] ^ byOld ^ byA) - pbK[(BYTE)(i + 4u)];
    i--;
  } while (i != -1);
}

// Mixes each byte with its neighbor and the key, once forward and once back, so
// a change in one byte spreads over the rest.
// FUNCTION: AOA_2_8_0 0x56D5D0
// ?Encrypt@CCipher@@QAEXPAEI@Z
void CCipher::Encrypt(BYTE* pbData, unsigned int uLen) {
  Encrypt(pbData, uLen, g_abCipherKey);
}

// The two passes of Encrypt undone, the last one first.
// FUNCTION: AOA_2_8_0 0x56D5F0
// ?Decrypt@CCipher@@QAEXPAEI@Z
void CCipher::Decrypt(BYTE* pbData, unsigned int uLen) {
  Decrypt(pbData, uLen, g_abCipherKey);
}
