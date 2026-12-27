// Random number generators from Numerical Recipes in C (ran1, ran2, ran3, psdes).
// Two instances: g_cRandom (built at start-up) and *g_pcRandom (InitAppResources).
// Class and member names are placeholders.
#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <time.h>

#define RAN_NTAB 32

// ran1: Park-Miller minimal standard with a Bays-Durham shuffle
#define RAN1_IA   16807
#define RAN1_IM   2147483647
#define RAN1_AM   (1.0f / RAN1_IM)
#define RAN1_IQ   127773
#define RAN1_IR   2836
#define RAN1_NDIV (1 + (RAN1_IM - 1) / RAN_NTAB)
#define RAN_EPS   1.2e-7f
#define RAN_RNMX  (1.0f - RAN_EPS)

// ran2: only the first of its two generators is run here
#define RAN2_IM1  2147483563
#define RAN2_IA1  40014
#define RAN2_IQ1  53668
#define RAN2_IQ2  52774
#define RAN2_IR1  12211

// ran3
#define RAN3_MBIG  1000000000
#define RAN3_MSEED 161803398

// makes seeds taken within the same second differ
static long s_lSeedCount = 0;         // one per source file: 0x5e3510, 0x608f88, 0x608ff0

// The generators and their state. That CRandom is a separate class shows in
// InitAppResources, where the constructor call's result is not used.
class CRandomGen
{
public:
    // Seeds every generator; 0 takes the seed from the time.
    CRandomGen(long lSeed)          // 0x448960
    {
        if (lSeed == 0)
        {
            lSeed = time(NULL) ^ (s_lSeedCount + 1234567896);
            s_lSeedCount++;
        }
        lSeed &= 0x7fffffff;

        int i, j;
        long k;
        m_lIy1 = 0;
        m_lIdum1 = lSeed;
        for (j = RAN_NTAB + 7; j >= 0; j--)
        {
            k = m_lIdum1 / RAN1_IQ;
            m_lIdum1 = RAN1_IA * (m_lIdum1 - k * RAN1_IQ) - RAN1_IR * k;
            if (m_lIdum1 < 0)
                m_lIdum1 += RAN1_IM;
            if (j < RAN_NTAB)
                m_alIv1[j] = m_lIdum1;
        }
        m_lIy1 = m_alIv1[0];

        m_lIy2 = 0;
        m_lIdum2 = m_lIdum1;
        m_lIdum2b = m_lIdum1;
        for (j = RAN_NTAB + 7; j >= 0; j--)
        {
            // the original divides by IQ2 here, where ran2 has IQ1
            k = m_lIdum2 / RAN2_IQ2;
            m_lIdum2 = RAN2_IA1 * (m_lIdum2 - k * RAN2_IQ1) - k * RAN2_IR1;
            if (m_lIdum2 < 0)
                m_lIdum2 += RAN2_IM1;
            if (j < RAN_NTAB)
                m_alIv2[j] = m_lIdum2;
        }
        m_lIy2 = m_alIv2[0];

        long mj = RAN3_MSEED - m_lIdum1;
        mj %= RAN3_MBIG;
        m_alMa3[55] = mj;
        long mk = 1;
        for (i = 1; i < 54; i++)
        {
            int ii = (21 * i) % 55;
            m_alMa3[ii] = mk;
            mk = mj - mk;
            if (mk < 0)
                mk += RAN3_MBIG;
            mj = m_alMa3[ii];
        }
        for (k = 1; k <= 4; k++)
        {
            for (i = 1; i <= 55; i++)
            {
                m_alMa3[i] -= m_alMa3[1 + (i + 30) % 55];
                if (m_alMa3[i] < 0)
                    m_alMa3[i] += RAN3_MBIG;
            }
        }
        m_iNext3 = 0;
        m_iNextp3 = 31;

        m_lSeed = lSeed;
        m_lUnk200 = 1;
        m_lIdum4 = lSeed;
        m_aulC1[0] = 0xbaa96887;
        m_aulC1[1] = 0x1e17d32c;
        m_aulC1[2] = 0x03bcdc3c;
        m_aulC1[3] = 0x0f33d1b2;
        m_aulC2[0] = 0x4b0f3b58;
        m_aulC2[1] = 0xe874f0c3;
        m_aulC2[2] = 0x6955c5a6;
        m_aulC2[3] = 0x55a7ca46;
    }

    // uniform in [0, 1)
    float Ran1()
    {
        long k = m_lIdum1 / RAN1_IQ;
        m_lIdum1 = RAN1_IA * (m_lIdum1 - k * RAN1_IQ) - RAN1_IR * k;
        if (m_lIdum1 < 0)
            m_lIdum1 += RAN1_IM;
        int j = (int)(m_lIy1 / (float)RAN1_NDIV);
        m_lIy1 = m_alIv1[j];
        m_alIv1[j] = m_lIdum1;
        float fTemp = RAN1_AM * m_lIy1;
        if (fTemp > RAN_RNMX)
            return RAN_RNMX;
        return fTemp;
    }

    // uniform in [-iRange, iRange)
    int RandSigned(int iRange)
    {
        return (int)((float)(iRange * 2) * Ran1() - iRange);
    }

    // a whole number between two bounds, given in either order
    int RandRange(int iA, int iB)
    {
        if (iB >= iA)
            return (int)((iB - iA + 1) * Ran1() + iA);
        return (int)((iA - iB + 1) * Ran1() + iB);
    }
    // the same, but Ran1 is one inline level further down and stays a call (0x507950)
    int RandInt(int iA, int iB)
    {
        if (iB >= iA)
            return RandFrom(iB - iA + 1, iA);
        return RandFrom(iA - iB + 1, iB);
    }
    // one of iCount whole numbers from iFirst on
    int RandFrom(int iCount, int iFirst) { return (int)(iCount * Rand1() + iFirst); }
    float Rand1() { return Ran1(); }
    int RandUpTo(int iMost) { return RandInt(0, iMost); }
    // a whole number from 1 to iMost, less iLess
    int RandLess(int iMost, int iLess) { return RandInt(1, iMost) - iLess; }

    // irbit2: one bit from a shift register
    bool RandBit()
    {
        if (m_lSeed & 0x20000)
        {
            m_lSeed = ((m_lSeed ^ 0x13) << 1) | 1;
            return true;
        }
        m_lSeed <<= 1;
        return false;
    }

    // ran1
    long  m_lIdum1;               // +0x000
    long  m_lIy1;                 // +0x004
    long  m_alIv1[RAN_NTAB];      // +0x008
    // ran2 (L'Ecuyer with shuffle)
    long  m_lIdum2;               // +0x088
    long  m_lIdum2b;              // +0x08c
    long  m_lIy2;                 // +0x090
    long  m_alIv2[RAN_NTAB];      // +0x094
    // ran3 (Knuth subtractive)
    int   m_iNext3;               // +0x114
    int   m_iNextp3;              // +0x118
    long  m_alMa3[56];            // +0x11c
    // irbit2 (starts as the seed) and psdes (ran4) state
    long  m_lSeed;                // +0x1fc
    long  m_lUnk200;              // +0x200
    long  m_lIdum4;               // +0x204
    unsigned long m_aulC1[4];     // +0x208
    unsigned long m_aulC2[4];     // +0x218
};

class CRandom : public CRandomGen
{
public:
    CRandom(long lSeed = 0) : CRandomGen(lSeed) {}
};

extern CRandom g_cRandom;         // 0x608d60

#endif
