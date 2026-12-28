// The table of terrain names together with the C++ library's header that came
// along with it: from build 2.8.2 on, in nearly every file that has the table,
// operator delete throws nothing, as <new> declares it. The files where it
// doesn't include TerrainNameTable.hpp alone. In a few others <new> has to
// stand first, which they do themselves.
#ifndef TERRAINNAMES_HPP
#define TERRAINNAMES_HPP

#if AOA_VERSION >= AOA_2_8_2
#include <new>
#endif
#include "TerrainNameTable.hpp"

#endif
