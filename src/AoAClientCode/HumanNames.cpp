// The names of players, 0x5C9DD4-0x5CA4C3, for ships that the computer flies as
// it seems. The exe has the table between the data of FighterSelectWin.cpp and
// JoyCfgWinDx.cpp, but no function reads it: the linker dropped the functions
// of this file, because nothing called them. File and variable name are
// guesses.

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "ObjectAI.hpp"

char* g_apcHumanNames[] =  // 0x5C9DD4
    {"Ash",
     "Ahmed",
     "Doggnutz",
     "Fearless",
     "Seenar",
     "Jolly Roger",
     "Duace Maxell",
     "ranger55",
     "etherial",
     "Big Guns",
     "Gargas",
     "Knife",
     "EdgeCrusher",
     "Malachi",
     "Galraedia",
     "Gargas",
     "Andeny777",
     "xenoFaminE",
     "graffix",
     "Krytoss",
     "Wildstar",
     "GW_Reaper",
     "GW_Nova",
     "GW_Deathscythe",
     "NubNub",
     "Mykron",
     "Zinhue",
     "Shashmir",
     "Sylia",
     "Nene",
     "URG_thrash",
     "URG_Death",
     "URG_GenID",
     "URG_Repoman",
     "URG_VolatiLe",
     "URG_Omega",
     "URG_Graffix",
     "URG_Gunz",
     "URG_do9",
     "icysteve38",
     "Sargeant",
     "Gene Starwind",
     "Monkey_b",
     "Hojo",
     "ace_24",
     "hex4def6",
     "Hawkeye32",
     "Threc",
     "Hamster",
     "Gerbil",
     "Gerbil Boy",
     "Ferret",
     "Super Gerbil 2K",
     "Darth Gerbil",
     "Dancin Gopher",
     "Mouselord",
     "fireleaf73",
     "VITAMIN-M203",
     "Mepf_II",
     "Covertghost",
     "Nigmenog",
     "nyxx",
     "Warpig",
     "Kibbysaur",
     "ZeroSephiroth",
     "Devourer",
     "landju",
     "pxdqq",
     "Crazy Bard",
     "slapd",
     "Antrhaxx",
     "Bryan Stephens",
     "Tim",
     "Homer",
     "Cletus",
     "Bart",
     "Maggie",
     "Princess",
     "Scooby",
     "Pyscho Chicken",
     "Left-Foot Donkey",
     "ahmed Supreme",
     "Jackal",
     "Junker",
     "ahmed minor",
     "Maverick",
     "Goose",
     "Ice Man",
     "Slider",
     "Cougar",
     "Merlin",
     "Viper",
     "Jester",
     "Wolfman",
     "Hollywood",
     "Louie",
     "Astroboy",
     "Slimer",
     "Varible",
     "Void",
     "Wicked Slug",
     "Okra",
     "Cabbage Head",
     "Hairpin",
     "Claw",
     "RadioVCR",
     "ClimateControl",
     "Sausage Waffle",
     "Pork on Rice",
     "Mighty Mouse",
     "Danger Mouse",
     "Mickey Mouse",
     "Pinfold",
     "Cheetah",
     "Lion",
     "Tiger",
     "Ocelot",
     "Jaguar",
     "Panther",
     "Leopard",
     "Bobcat",
     "Omega"};

#define ROBOT_START_AHEAD 3000.0f

// GUESS: not in the exe, the linker dropped it. Known from: "scripts.aoa",
// "robot_ai.scr" and the warning stand behind the names, as at the end of
// CAOAWorld::AddAI, and the number 3000 in this file's place. Made up: the
// rest.
void AttachRobot(CAIScriptHdlr* pcScripts, CGameShip* pcShip) {
  CObjectAI* pcAI = new CRobotAI;
  pcAI->m_vHome.z = pcShip->m_sState.m_vPos.z + ROBOT_START_AHEAD;
  if (!pcScripts->ObjectToAI(pcShip, NULL, pcAI, "robot_ai.scr",
                             "scripts.aoa")) {
    g_cLog.Printf("WARNING CAOAWorld::AddAI bad b");
    delete pcAI;
  }
}
