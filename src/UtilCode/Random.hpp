// Random number generators from Numerical Recipes in C (ran1, ran2, ran3, psdes).
// One global instance (g_cRandom); its ctor (0x56c2f0) seeds every generator
// from time(). Class and member names are placeholders.
#ifndef RANDOM_HPP
#define RANDOM_HPP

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

class CRandom
{
public:
    CRandom();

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
    // seed and psdes (ran4) state
    long  m_lSeed;                // +0x1fc
    long  m_lUnk200;              // +0x200
    long  m_lIdum4;               // +0x204
    unsigned long m_aulC1[4];     // +0x208
    unsigned long m_aulC2[4];     // +0x218
};

extern CRandom g_cRandom;         // 0x608d60

#endif
