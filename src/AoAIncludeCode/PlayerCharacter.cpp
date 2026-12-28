// CPlayerCharacter (0x4C1780 of build 2.9.2; the original's file and names are
// unknown).
#include "PlayerCharacter.hpp"

#define CHARACTER_VALUE_NAME_LEN 0x100

// What a value of a character is called.
struct SCharacterValueKind {  // 0x204 bytes
  unsigned int m_uKind;
  char m_acTitle[CHARACTER_VALUE_NAME_LEN];
  char m_acKey[CHARACTER_VALUE_NAME_LEN];
};

// Nothing reads the two tables. That they stand in this file is a guess: there
// is one name for each of a character's 36 values, and the tables' place in the
// exe fits every file from ShipState.cpp to ScenarioHdlr.cpp. The spelling
// mistakes are the original's.
extern const float g_afValueSteps[] = {0.1f, 0.05f, 0.03f, 0.02f, 0.01f};

// clang-format off
extern const SCharacterValueKind g_asValueKinds[PLAYER_CHARACTER_VALUES] = {
    {0u, "Radar Range", "radar_range"},
    {1u, "Tactical Intelligence", "tac_int"},
    {2u, "Info Points", "info_points"},
    {3u, "Supply Points", "supply_points"},
    {4u, "Rank Cost", "rank_cost"},
    {5u, "Fuel Usage", "fuel_usage"},
    {6u, "Fame Points", "fame_points"},
    {7u, "ECM", "ecm"},
    {8u, "ECCM", "eccm"},
    {9u, "Power", "power"},
    {10u, "Thrust", "thrust"},
    {11u, "Maneuverability", "maneuverability"},
    {12u, "Repair Rate", "repair_rate"},
    {13u, "Repait Cost", "repair_cost"},
    {14u, "System Repair Stats", "system_repair_status"},
    {15u, "Shield Repair", "shield_repair"},
    {16u, "Shield Harmonization", "shield_harm"},
    {17u, "Secure Comm", "secure_comm"},
    {18u, "Tap Comm", "tap_comm"},
    {19u, "Rack Cycle Rate", "rack_cycle_rate"},
    {20u, "Survival Roll", "survival_roll"},
    {21u, "Head Dissipation", "heat_dissipation"},
    {22u, "Prospecting", "prospecting"},
    {23u, "Contact Cost", "contact_cost"},
    {24u, "Skill Cost Self", "skill_cost_self"},
    {25u, "Skll Cost Other", "skill_cost_other"},
    {26u, "Reprisal", "reprisal"},
    {27u, "Org Rank Cost", "org_rank_cost"},
    {28u, "Enfironmental Effects", "environ_effects"},
    {29u, "Spy Roll", "spy_roll"},
    {30u, "Roll to Understand Alien Technology", "roll_under_alien"},
    {31u, "Cost of Buying", "cost_of_buying"},
    {32u, "Fee for Selling", "fee_for_selling"},
    {33u, "Change Roll with Money", "change_roll_with_money"},
    {34u, "Disable Computer Systems", "disable_computer_systems"},
    {35u, "Cost of Refining Material", "cost_of_refine"},
};
// clang-format on

// FUNCTION: AOA_2_9_2 0x4C1780
// ??0CPlayerCharacter@@QAE@XZ
CPlayerCharacter::CPlayerCharacter() {
  for (int i = 0; i < PLAYER_CHARACTER_VALUES; i++) {
    m_adwUnused[i] = 0u;
    m_adwValues[i] = 0u;
  }
  m_bEmpty = true;
}

// Empty in the original, folded with 0x4010F0.
CPlayerCharacter::~CPlayerCharacter() {}

// FUNCTION: AOA_2_9_2 0x4C17B0
// ?GetValues@CPlayerCharacter@@QBEPBKXZ
const DWORD* CPlayerCharacter::GetValues() const { return m_adwValues; }

// FUNCTION: AOA_2_9_2 0x4C17C0
// ?SetValues@CPlayerCharacter@@QAEXPBK@Z
void CPlayerCharacter::SetValues(const DWORD* pdwValues) {
  if (!pdwValues) return;
  m_bEmpty = false;
  for (int i = 0; i < PLAYER_CHARACTER_VALUES; i++)
    m_adwValues[i] = pdwValues[i];
}
