// Random number generators from Numerical Recipes in C (ran1, ran2, ran3,
// psdes).
// Two instances: g_cRandom (built at start-up) and *g_pcRandom
// (InitAppResources).
#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <time.h>

#define RAN_NTAB 32

// ran1: Park-Miller minimal standard with a Bays-Durham shuffle
#define RAN1_IA 16807
#define RAN1_IM 2147483647
#define RAN1_AM (1.0f / RAN1_IM)
#define RAN1_IQ 127773
#define RAN1_IR 2836
#define RAN1_NDIV (1 + (RAN1_IM - 1) / RAN_NTAB)
#define RAN_EPS 1.2e-7f
#define RAN_RNMX (1.0f - RAN_EPS)

// ran2: only the first of its two generators is run here
#define RAN2_IM1 2147483563
#define RAN2_IA1 40014
#define RAN2_IQ1 53668
#define RAN2_IQ2 52774
#define RAN2_IR1 12211

// ran3
#define RAN3_MBIG 1000000000
#define RAN3_MSEED 161803398
#define RAN_WARMUPS 8  // values thrown away before the table is filled
#define RAN3_SIZE 55
#define RAN3_STEP 21  // how the table is filled
#define RAN3_LAG 31
#define RAN3_MIX_ROUNDS 4
#define RAN_SEED_OFFSET 1234567896
#define RAN_SEED_MASK 0x7FFFFFFF  // seeds are positive
#define RANBIT_TOP 0x20000        // irbit2's shift register: bit 18
#define RANBIT_TAPS 0x13          // and bits 5, 2 and 1
#define PSDES_ROUNDS 4

// makes seeds taken within the same second differ
static long s_lSeedCount =
    0;  // one per source file: 0x5E3510, 0x608F88, 0x608FF0; also where only
        // the place is left, as 0x5E3814 for HyBattle.cpp

// The generators and their state. That CRandom is a separate class shows in
// InitAppResources, where the constructor call's result is not used.
class CRandomGen {
 public:
  // Seeds every generator; 0 takes the seed from the time.
#if AOA_VERSION >= AOA_2_9_2
  CRandomGen(long lSeed = 0)
#else
  CRandomGen(long lSeed)  // 0x448960
#endif
  {
    if (lSeed == 0) {
      lSeed = time(NULL) ^ (s_lSeedCount + RAN_SEED_OFFSET);
      s_lSeedCount++;
    }
    lSeed &= RAN_SEED_MASK;

    int i, j;
    long k;
#if AOA_VERSION >= AOA_2_9_2
    m_lIdum1 = lSeed;
    m_lIy1 = 0;
#else
    m_lIy1 = 0;
    m_lIdum1 = lSeed;
#endif
    for (j = RAN_NTAB + RAN_WARMUPS - 1; j >= 0; j--) {
      k = m_lIdum1 / RAN1_IQ;
      m_lIdum1 = RAN1_IA * (m_lIdum1 - k * RAN1_IQ) - RAN1_IR * k;
      if (m_lIdum1 < 0) m_lIdum1 += RAN1_IM;
      if (j < RAN_NTAB) m_alIv1[j] = m_lIdum1;
    }
    m_lIy1 = m_alIv1[0];

    m_lIy2 = 0;
    m_lIdum2 = m_lIdum1;
    m_lIdum2b = m_lIdum1;
    for (j = RAN_NTAB + RAN_WARMUPS - 1; j >= 0; j--) {
      // the original divides by IQ2 here, where ran2 has IQ1
      k = m_lIdum2 / RAN2_IQ2;
      m_lIdum2 = RAN2_IA1 * (m_lIdum2 - k * RAN2_IQ1) - k * RAN2_IR1;
      if (m_lIdum2 < 0) m_lIdum2 += RAN2_IM1;
      if (j < RAN_NTAB) m_alIv2[j] = m_lIdum2;
    }
    m_lIy2 = m_alIv2[0];

    long mj = RAN3_MSEED - m_lIdum1;
    mj %= RAN3_MBIG;
    m_alMa3[RAN3_SIZE] = mj;
    long mk = 1;
    for (i = 1; i < RAN3_SIZE - 1; i++) {
      int ii = (RAN3_STEP * i) % RAN3_SIZE;
      m_alMa3[ii] = mk;
      mk = mj - mk;
      if (mk < 0) mk += RAN3_MBIG;
      mj = m_alMa3[ii];
    }
    for (k = 1; k <= RAN3_MIX_ROUNDS; k++) {
      for (i = 1; i <= RAN3_SIZE; i++) {
        m_alMa3[i] -= m_alMa3[1 + (i + RAN3_LAG - 1) % RAN3_SIZE];
        if (m_alMa3[i] < 0) m_alMa3[i] += RAN3_MBIG;
      }
    }
    m_iNext3 = 0;
    m_iNextp3 = RAN3_LAG;

    m_lSeed = lSeed;
    m_lIdum4 = 1;
    m_lIdums = lSeed;
    m_aulC1[0] = 0xBAA96887u;
    m_aulC1[1] = 0x1E17D32Cu;
    m_aulC1[2] = 0x03BCDC3Cu;
    m_aulC1[3] = 0x0F33D1B2u;
    m_aulC2[0] = 0x4B0F3B58u;
    m_aulC2[1] = 0xE874F0C3u;
    m_aulC2[2] = 0x6955C5A6u;
    m_aulC2[3] = 0x55A7CA46u;
  }

  // uniform in [0, 1)
  float Ran1() {
    long k = m_lIdum1 / RAN1_IQ;
    m_lIdum1 = RAN1_IA * (m_lIdum1 - k * RAN1_IQ) - RAN1_IR * k;
    if (m_lIdum1 < 0) m_lIdum1 += RAN1_IM;
    int j = (int)(m_lIy1 / (float)RAN1_NDIV);
    m_lIy1 = m_alIv1[j];
    m_alIv1[j] = m_lIdum1;
    float fTemp = RAN1_AM * m_lIy1;
    if (fTemp > RAN_RNMX) return RAN_RNMX;
    return fTemp;
  }

  // uniform in [-iRange, iRange)
  int RandSigned(int iRange) {
    return (int)((float)(iRange * 2) * Ran1() - iRange);
  }

  // a whole number between two bounds, given in either order
  int RandRange(int iA, int iB) {
    if (iB >= iA) return (int)((iB - iA + 1) * Ran1() + iA);
    return (int)((iA - iB + 1) * Ran1() + iB);
  }
  // the same, but Ran1 is one inline level further down and stays a call
  // (0x507950)
  int RandInt(int iA, int iB) {
    if (iB >= iA) return RandFrom(iB - iA + 1, iA);
    return RandFrom(iA - iB + 1, iB);
  }
  // one of iCount whole numbers from iFirst on
  int RandFrom(int iCount, int iFirst) {
    return (int)(iCount * Rand1() + iFirst);
  }
  float Rand1() { return Ran1(); }
  int RandUpTo(int iMost) { return RandInt(0, iMost); }
#if AOA_VERSION >= AOA_2_9_2
  // a whole number between two others that are not reached, in either order
  int RandInside(int iA, int iB) {
    if (iB >= iA) return (int)((iB - iA - 1) * Ran1() + iA + 1.0f);
    return (int)((iA - iB - 1) * Ran1() + iB + 1.0f);
  }
#endif
  // a whole number from 1 to iMost, less iLess
  int RandLess(int iMost, int iLess) { return RandInt(1, iMost) - iLess; }

  // irbit2: one bit from a shift register
  bool RandBit() {
    if (m_lSeed & RANBIT_TOP) {
      m_lSeed = ((m_lSeed ^ RANBIT_TAPS) << 1) | 1;
      return true;
    }
    m_lSeed <<= 1;
    return false;
  }

  // ran1
  long m_lIdum1;           // +0x000
  long m_lIy1;             // +0x004
  long m_alIv1[RAN_NTAB];  // +0x008
  // ran2 (L'Ecuyer with shuffle)
  long m_lIdum2;           // +0x088
  long m_lIdum2b;          // +0x08C
  long m_lIy2;             // +0x090
  long m_alIv2[RAN_NTAB];  // +0x094
  // ran3 (Knuth subtractive)
  int m_iNext3;                 // +0x114
  int m_iNextp3;                // +0x118
  long m_alMa3[RAN3_SIZE + 1];  // +0x11C
  // irbit2 (starts as the seed), then ran4 with the constants of psdes
  long m_lSeed;                         // +0x1FC
  long m_lIdum4;                        // +0x200
  long m_lIdums;                        // +0x204
  unsigned long m_aulC1[PSDES_ROUNDS];  // +0x208
  unsigned long m_aulC2[PSDES_ROUNDS];  // +0x218
};

#if AOA_VERSION >= AOA_2_9_2
typedef CRandomGen CRandom;  // its constructor is expanded a level higher
#else
class CRandom : public CRandomGen {
 public:
  CRandom(long lSeed = 0) : CRandomGen(lSeed) {}
};
#endif

extern CRandom g_cRandom;  // 0x608D60

#endif
