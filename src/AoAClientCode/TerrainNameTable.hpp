// What the TERRAIN_* types are called (build 2.9.2). Nothing in the exe reads
// the names, but 63 of its files have a table of them. In the original it must
// have stood beside the types in a header; here a file that has the table
// includes this one, since AoAGame.h goes to more files than the original's.
#ifndef TERRAINNAMETABLE_HPP
#define TERRAINNAMETABLE_HPP

#if AOA_VERSION >= AOA_2_9_2
static const char* s_apcTerrainNames[] = {
    "none",     "turret",        "safezone", "object",  "heatzone",
    "radzone",  "powerupzone",   "warp",     "flag",    "captureflag",
    "tfcflag",  "dock",          "dock2",    "syswarp", "arenawarp",
    "navpoint", "prospectpoint", "last",     "",
};
#endif

#endif
