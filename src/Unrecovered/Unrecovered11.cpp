// GUESS: a file of the original project that can't be recovered. The tool stamp
// in the header of AoAClient.exe counts it, but nothing in the exe calls its
// code, so the linker dropped all of it. Its name is ours. See docs/guesses.md.
// In 2.9.2 its table with the names of the terrain types stands
// behind NavDisplay.cpp.
#include "TerrainNames.hpp"

#if AOA_VERSION >= AOA_2_9_2
// TgaReader.cpp was taken from the library behind GfxMat.cpp, so a file behind
// ExplosionHdlr.cpp refers to it. Made up: that it is this one, and how.
#include "Str.hpp"
#include "TgaReader.hpp"
#include "WinTypes.hpp"
void ResetTgaInfo(CTgaInfo& rcInfo) { rcInfo.Reset(); }
#endif
