// The table of the guns by grade. In the exe it stands between the texts of
// GameRuleHdlr.cpp and the data of KeyInfo.cpp, so it had a file of its own
// there (the name is a guess).
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
// clang-format on
#include "GunSystemData.hpp"
#include "aoa_sound.hpp"

// The guns by grade; the first and the last row are empty.
// GLOBAL: AOA_2_8_0 0x5D6A20
SGunGrade g_asGunGrades[] = {
    {0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, ceSoundGUN5},
    {250, 5000, 2000, 15, 7, 1.5f, 150.0f, 30.0f, 110, 130, 800, 1000,
     ceSoundGUN6},
    {280, 5000, 2200, 30, 14, 2.7f, 150.0f, 32.0f, 120, 130, 800, 1000,
     ceSoundGUN4},
    {310, 4900, 2400, 35, 21, 3.9f, 150.0f, 34.0f, 135, 130, 800, 1000,
     ceSoundGUN5},
    {360, 4800, 2600, 50, 28, 5.1f, 150.0f, 36.0f, 145, 130, 800, 1000,
     ceSoundGUN5},
    {410, 4500, 2800, 65, 35, 6.4f, 150.0f, 38.0f, 165, 130, 800, 1000,
     ceSoundGUN7},
    {460, 4500, 3000, 80, 42, 7.7f, 150.0f, 40.0f, 175, 130, 800, 1000,
     ceSoundGUN7},
    {550, 3000, 8500, 100, 70, 10.0f, 300.0f, 150.0f, 256, 150, 1500, 2000,
     ceSoundCANNON1},
    {650, 2800, 8500, 120, 90, 15.0f, 300.0f, 200.0f, 306, 150, 1500, 2000,
     ceSoundCANNON1},
    {750, 2400, 8500, 140, 110, 20.0f, 300.0f, 250.0f, 356, 150, 1500, 2000,
     ceSoundCANNON1},
    {850, 2200, 8500, 160, 130, 25.0f, 300.0f, 300.0f, 406, 150, 1500, 2000,
     ceSoundCANNON1},
    {0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0},
};
