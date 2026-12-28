// Reads a table, a text file with commas between its values. Nothing uses it
// any more, and the linker dropped all of it from 2.8.0 on. Build 2.7.1 has it
// between AoA_Gunshot.cpp and aoa_sound.cpp (0x4E07E0 to 0x4E0C50), where the
// place of atof among the imports of 2.8.0 still shows it. The names are ours;
// see docs/guesses.md.
//
// 2.7.1 has two functions more. One reads a text in quotes into a static buffer
// (0x4E0960). The other looks a missile up by its name in the table missile.db
// of data.aoa, which no build that we have comes with (0x4E0A40). 2.8.0 has no
// room for that buffer among its variables, so at least the first was gone or
// had changed by then, and they are left out here.
#include <stdlib.h>
#include <string.h>

// In 2.7.1 these functions call each other, small as they are, so the file was
// compiled without automatic inlining, unlike the others of this folder.
#pragma auto_inline(off)

// Reads the values of a table one after the other.
class CTableReader {
 public:
  CTableReader();     // 2.7.1: 0x4E07E0
  void SkipLine();    // 2.7.1: 0x4E0810
  int ReadInt();      // 2.7.1: 0x4E0850
  float ReadFloat();  // 2.7.1: 0x4E08D0
  bool CheckEnd();    // 2.7.1: 0x4E0A20

  bool m_bMore;          // +0x00
  unsigned int m_uPos;   // +0x04
  char* m_pcTable;       // +0x08
  unsigned int m_uSize;  // +0x0C

 protected:
  void SkipValue() {
    while (m_pcTable[m_uPos] != ',' && m_uPos <= m_uSize) m_uPos++;
    m_uPos++;
  }
};

CTableReader::CTableReader() {
  memset(this, 0, sizeof(CTableReader));
  m_bMore = false;
  m_uPos = 0u;
  m_pcTable = NULL;
}

void CTableReader::SkipLine() {
  while (m_pcTable[m_uPos] != '\n' && m_uPos <= m_uSize) m_uPos++;
  m_uPos++;
}

// An empty value is 0.
int CTableReader::ReadInt() {
  if (m_pcTable[m_uPos] == ',') {
    m_uPos++;
    CheckEnd();
    return 0;
  }
  int iValue = atoi(&m_pcTable[m_uPos]);
  SkipValue();
  CheckEnd();
  return iValue;
}

float CTableReader::ReadFloat() {
  if (m_pcTable[m_uPos] == ',') {
    m_uPos++;
    CheckEnd();
    return 0.0f;
  }
  float fValue = (float)atof(&m_pcTable[m_uPos]);
  SkipValue();
  CheckEnd();
  return fValue;
}

// Whether there is more to read.
bool CTableReader::CheckEnd() {
  bool bMore = m_uPos < m_uSize;
  m_bMore = bMore;
  return bMore;
}
