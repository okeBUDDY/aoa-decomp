// A quadratic equation for the autopilot (0x4E3DE0). It is in a file of its
// own, since CAutoPilot::Steer calls it instead of expanding it inline.
#include <math.h>

// The smallest root of fA*x*x + fB*x + fC that isn't negative; a negative
// number if there is none.
// FUNCTION: AOA_2_8_0 0x4E3DE0
// ?SolveQuadratic@@YAMMMM@Z
float SolveQuadratic(float fA, float fB, float fC) {
  float fDisc = fB * fB - fA * fC * 4.0f;
  if (fDisc < 0.0f) return -1.0f;
  float fRoot;
  if (fDisc != 0.0f)
    fRoot = (float)sqrt(fDisc);
  else
    fRoot = 0.0f;
  float fTwoA = fA + fA;
  float fRootA = (fRoot - fB) / fTwoA;
  float fRootB = (-fB - fRoot) / fTwoA;
  if (fRootA >= 0.0f && (fRootB < 0.0f || fRootA < fRootB)) return fRootA;
  return fRootB;
}
