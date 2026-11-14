#ifndef PRIMARYREF_HPP
#define PRIMARYREF_HPP
class CDxSurface;
// Holds the primary surface for other objs (0x5e3b48). Placeholder.
class CPrimaryRef
{
public:
    CPrimaryRef();                    // 0x49b1b0
    ~CPrimaryRef();                   // 0x49b170
    void Set(CDxSurface* pcSurface);  // 0x49c1e0
};
#endif
