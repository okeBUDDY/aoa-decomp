# Quirks of the original

Mistakes and oddities of the original program, found while its code was written again. The source keeps them, since it has to give the same
bytes. They come from reading the code; hardly any was tried in the running game. Addresses are those of 2.8.0; where nothing else is said,
all four builds have the quirk.

## Dialogs that can't open

In 2.0.0 and 2.3.1 five dialogs had names in the exe's resources: `ASSERT_DIALOG`, `IDD_LOGIN_ERR`, `IDD_RES_UPDATE_DIALOG`, `NEWP_DIALOG`
and `NOGFX_DIALOG`. From 2.7.1 on all dialogs have numbers instead, but two places in the code still ask for the name. Windows finds nothing
there, so no window opens, and the code doesn't notice.

| Where | Asks for | The dialog is now | What the player sees |
|---|---|---|---|
| `CAOAChatDlg::Open` (0x461660) | `"NOGFX_DIALOG"` | number 158 | The chat window that replaces the flight view when graphics are off never appears |
| `CAOAStationDlg::LoginArena` (0x458150) | `"IDD_LOGIN_ERR"` | number 159 | No error box when "Play" can't connect to an arena server, only the text in the station's status line |

- The login window (`AoA_LoginDlg.cpp`) asks for the same error box by its number, so there it does open.
- Graphics can hardly be turned off any more: the check box is in the dialog `IDD_ST_OPTIONS`, and the button "More Options..." that opened it
  is gone from the station window. What is left is the setting saved in the player's login file.

## Station

- **Keyboard focus after a failed connection.** `LoginArena` sets the focus by the ids of the login window. In the station window two of
  them are other buttons, "Play" and "Bug Report", and the third (`IDC_NAME`) doesn't exist.
- **Gamma in the options dialog.** `OptionsDlgProc` (0x45F220) looks for the gamma buttons among the notifications of a combo box, so they
  do nothing there. The dialog can't be opened any more (see above); the same buttons on the station's options page work.
- **Failed socket start.** `CAoAClientApp::InitInstance` (0x407AA0) shows text number 0x68, but the exe has no string table.
- **Message of the day.** `CMotdDlg::ListMessages` (0x4715C0) never closes the file with the saved messages.
- **One wingman without a team (from 2.9.2 on).** In the offline arena that `LoginArena` sets up, the line that should put "Wing1" into the good team
  names a tug again, the ship "Ocea IV".
- **Typing errors in resources and texts:** the title "Ace of Angles (No Gfx)", and "Repait Cost" in a table that nothing reads.

## Squads

- **Two treaties are swapped.** "Non-Aggression" proposes a Neutrality Pact and "Neutrality Pact" proposes Non-Aggression, by menu
  (0x4025D0, 0x402660) and by button (0x402D10, 0x402DB0). The lists show the treaty that was really proposed.
- **Wrong column headings.** In the three lists of treaties the column "With", "To" or "From" holds the kind of treaty, and "Treaty" holds the
  other squad.

## Outerchange

- **Missile racks are not saved.** `COCHangerDlg::ShowShip` (0x4737F0) marks only guns as used, and saving a configuration skips what isn't marked.
- **"Add To Rack" also removes.** A `break` is missing in `HangerRacksDlgProc` (0x474410): the button runs the code of "Remove" too, for the
  missile chosen in the rack.
- **Name search.** `COCNameSearch` sets the radio button 0x49F, but "Player" in its dialog is 0x49E. It does no harm: only "Squad" is asked.

## Flight

- **Previous missile.** The key does nothing: `CMountSystemData::CycleMissileSlot` (0x4DFD50) returns at once when it is to go backwards.
- **Shaking view.** In `CFlightEngine::StartShake` (0x4902E0) the two branches are swapped: a new shake replaces one that is running, even a
  stronger one, instead of adding to it.
- **Controls.** A test in `CFlightEngine::ProcessKinetics` (0x48D430) joins a constant with `|` where `&` was meant, so it is always true.
- **Targets of a shot.** `CGunshot::AddTarget` (0x491340) looks for the ship only in the first entry of the list, so it can add a ship twice.
- **Hit test.** In `CGfxMesh::HitTest` (0x500A00) the ellipsoid test gives -1 for a miss, but the code compares with 0, so a miss counts as a
  hit. For small objects it works out a distance as x² + y² + 2z instead of x² + y² + z².
- **Training.** In the sparring lesson `CMentorText::OnGoalsReached` (0x46E350) sets its clock to now and then asks how long the fight took. The answer is
  always "That was too easy.", never the text for a longer fight.

## Mission scripts

- **Hostile range.** The range of the action that picks a hostile target is compared with squares of distances, but it isn't squared itself
  (`ParseAcquireHostileAction`, 0x4E3720). Hardly any ship is near enough.
- **Mission times.** For a time counted from the start of the mission, `CTimeEvent::SetTime` (0x4E3CC0) adds the present time twice, so
  such events come far too late.
- **Waiting at a waypoint.** The delay is used as milliseconds, but `CActionIntercept::SetTimes` first divides the script's number by 1000, so
  the ship practically doesn't wait.

## Memory and drawing

- **New settings.** When `CAOAWorld::Init` (0x4A4AD0) makes the settings for the first time, it writes two switches behind the end of their table,
  into the text of the display mode.
- **Frames.** `CGfxList::SetFramePosition` (0x52B620) fills in as many corners as the frame has indices, 18 instead of 8, and so writes
  behind it.
- **Width of letters.** With textures of 15 bits for color `CDxTextMgr::TrimGlyph` (0x5549F0) uses the mask 0xEFFF; 0x7FFF would be right. It
  therefore counts the alpha bit as color and leaves out a bit of red.
- **Capabilities in the log.** `DxCapsString` (0x563C10) tests the place behind each list of raster operations.
