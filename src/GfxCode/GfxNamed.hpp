// The base of everything with a name.
#ifndef GFXNAMED_HPP
#define GFXNAMED_HPP

#include "Str.hpp"

// Something with a name (the second base of an item).
class CGfxNamed
{
public:
    CGfxNamed(const char* pcName = NULL) { if (pcName) m_cName.Set(pcName); }
    const CStr& GetName() const { return m_cName; }

    CStr m_cName;                   // +0x00
};

#endif
