// A quadratic equation for the autopilot (0x4e3de0). It is in a file of its
// own, since CAutoPilot::Steer calls it instead of expanding it inline.
#include <math.h>

// The smallest root of fA*x*x + fB*x + fC that isn't negative, -1 if there is
// none (placeholder name).
// FUNCTION: AOA_2_8_0 0x4e3de0
// ?SolveQuadratic@@YAMMMM@Z
float SolveQuadratic(float fA, float fB, float fC)
{
    float fDisc = fB * fB - fA * fC * 4.0f;
    if (fDisc < 0.0f)
        return -1.0f;
    float fRoot;
    if (fDisc != 0.0f)
        fRoot = (float)sqrt(fDisc);
    else
        fRoot = 0.0f;
    float f2A = fA + fA;
    float f1 = (fRoot - fB) / f2A;
    float f2 = (-fB - fRoot) / f2A;
    if (f1 >= 0.0f && (f2 < 0.0f || f1 < f2))
        return f1;
    return f2;
}
