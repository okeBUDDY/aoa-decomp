# How AoAClient.exe gets into the game

This is the way from the start of the process to the first frame of a flight. It is the same in all four builds but where the text says
otherwise. Addresses are those of 2.8.0; the table at the end has the others. How to skip the login dialog is in [AUTOLOGIN.md](AUTOLOGIN.md).

## 1. Start of the program

`WinMainCRTStartup` (0x5845EA, library) runs the 37 initialisers of global objects (table 0x5C2000 to 0x5C2094). One of them is the
constructor of `theApp` (0x407A60). MFC's `AfxWinMain` then calls the two functions of sections 2 and 5.

## 2. `CAoAClientApp::InitInstance` (0x407AA0)

1. `AfxSocketInit`, `AfxEnableControlContainer`, up to 2.8.2 `Enable3dControls`, and `SetRegistryKey("Ace of Angels")`.
2. It opens the two logs in `Logs\`, `aoa` and `report`, and writes "Entering Ace of Angels runtime client ver(%d.%d.%d)."
3. If the command line is `autologin`, it sets `g_bAutoLogin`.
4. It makes the main window, `CMainFrame`. Its messages go to **`AoAWndProc`** (0x448030), which on `WM_CREATE` calls
   **`InitAppResources`** (0x4483A0). That makes everything that lives as long as the program:
   - the timer, the scene (`CAOAScene`) and the random numbers;
   - the world (`CAOAWorld`), whose `Init` (0x4A4AD0) reads `settings.aoa` and `params.aoa`;
   - the flight engine;
   - the network (`CClientComm`), whose `Init` reads `notify_state.dat`;
   - the sound, the gunshots and the joystick.

   From 2.9.2 on there are also the texts by language (`CLocalization`) and the missions (`CMissionProcessHdlr`), and the scene comes after the world.
5. It runs the login dialog, `CLoginDlg` with the template `IDD_LOGIN`, with `DoModal`.
6. If the login succeeded and the user has not quit (`g_bQuit`), it makes the station's window, `CStationDlg` with `IDD_STATION`, which stays open beside the main window.

## 3. Login dialog

`CLoginDlg::DefWindowProc` (0x403A00) passes each message to **`LoginDlgProc`** (0x446A20) and ends the dialog when that returns
`LOGINPROC_CONNECTED`.

| Message or control | What happens |
|---|---|
| `WM_INITDIALOG` | `CAOALoginDlg::SetLoginWnd` (0x445AD0) loads the last login, fills the fields and looks up `aoahost.com` in the background. In autologin it presses Login instead |
| `WM_HOSTLOOKUP` | The answer to that. It fills in the server's address and enables the buttons |
| `IDC_LOGIN` | `LoginToStation(false)` (0x445E00) connects to the station's server, then downloads new resources |
| `IDC_PLAY_OFFLINE`, `IDC_TUTORIAL_MODE` | `LoginToStation(true)` asks no server |
| `IDC_CREATE_ACCOUNT` | The dialog for a new account; from 2.9.2 on a web page |
| `IDC_SEND_PASSWORD` | Has the password sent by e-mail |

## 4. Station

`CStationDlg::OnInitDialog` (0x408C80) builds the window with its ActiveSkin controls and makes the chat window (`IDD_STATION_CHAT`) as its
child. Messages go to **`StationDlgProc`** (0x459A50). Its button `IDC_ST_PLAY` calls **`CAOAStationDlg::LoginArena`** (0x458150), if a handle is
selected or the client is offline. That function

1. connects to the game server that is selected, after it has taken over that server's terrain and background. Offline it sets up a small world of
   its own instead: the player "Curt3" of the squad "EDefenders" alone, and from 2.9.2 on a battle to look at. The player's ship comes from `AoAObjects.odb`;
2. switches to the flight view with `CAOAScene::ActivateGfxEngine` (0x44B350), with the display device and the mode that the options name. If the
   login options say "no graphics mode", it only opens the chat window;
3. starts the sound and the music, if they are on;
4. sets `m_bInArena`.

## 5. `CAoAClientApp::Run` (0x407E10)

A `PeekMessage` loop written for the game. It handles the messages of the station and chat windows with `IsDialogMessage`. When there is no message, it calls
**`CAOAScene::Frame`** (0x44D410) if all of these are true:

- `g_bAppActive`: the program is in front. `AoAWndProc` sets it on `WM_ACTIVATEAPP`, and then also restores what the display lost (`CAOAScene::Restore`, 0x44BCA0).
- `g_cAOAStationDlg.m_bInArena`: `LoginArena` has set it; `CAOAStationDlg::Activate` clears it.
- The last frame is at least `FRAME_TIME` ago: 10 ms up to 2.8.2, 16 ms from 2.9.2 on.

`Frame` returns false when the flight is over. Then `Run` deletes the scene and makes a new one, shuts the display down (`CDx7Api::Setup(NULL, NULL)`, 0x51A440),
minimizes the main window and shows the station again (`Activate`, 0x457770, and `Show`, 0x4577B0).

After the loop it logs "(LoginTrace) ending game loop" and "AOA: Shutting Down.", frees everything and, if an update of the program was
downloaded, starts the updater with `_execl`.

While the main window is not the active one, a timer (`WakeupTimerProc`, 0x449CF0) keeps the client alive: it calls `Frame` in flight without the graphics, and
otherwise handles the network's messages or tells the server that the client is still there.

## 6. A frame

`CAOAScene::Frame` does the following:

1. `UpdateTime` (0x44BFC0), then `TickScene` (0x44C090): mouse, network messages, ships, music, terrain and joystick.
2. `CGunshot::Update` (0x491B70) and `CAOAWorld::Update` (0x4AEE90) move the shots and the world.
3. `CWinMgr::Tick` (0x514650) and `CGfxWin::Tick` (0x511C70) for the windows and the options.
4. If the options are open, it draws them. Otherwise `CWinMgr::Update` (0x5149A0) and the scene's draw function `m_pfnDraw` follow, which in flight is
   `DrawFlight` (0x44D690), the 3D view. The list of players (`CUserListDx`, 0x47F750 and 0x483280), the other windows, the mentor's texts
   (`CMentorDisplay::Draw`, 0x470000) and the cursor come on top.
5. `CDx7Api::PageFlip` (0x51BA30) shows the picture.
6. `CGameWndMgr::Tick` (0x50E870) ends the frame.

## Addresses in each build

| What | 2.8.0 | 2.8.2 | 2.9.2 | 2.11.1 |
|---|---|---|---|---|
| `CAoAClientApp::InitInstance` | 0x407AA0 | 0x406DB0 | 0x407BF0 | 0x407BC0 |
| `CAoAClientApp::Run` | 0x407E10 | 0x407120 | 0x407F50 | 0x407F20 |
| `AoAWndProc` | 0x448030 | 0x446DF0 | 0x4450D0 | 0x445390 |
| `InitAppResources` | 0x4483A0 | 0x447160 | 0x445440 | 0x445700 |
| `LoginDlgProc` | 0x446A20 | 0x445800 | 0x443CB0 | 0x443F70 |
| `CAOALoginDlg::SetLoginWnd` | 0x445AD0 | 0x4448B0 | 0x442F60 | 0x443220 |
| `CAOALoginDlg::LoginToStation` | 0x445E00 | 0x444BE0 | 0x443290 | 0x443550 |
| `StationDlgProc` | 0x459A50 | 0x4589F0 | 0x4586D0 | 0x458A50 |
| `CAOAStationDlg::LoginArena` | 0x458150 | 0x4570F0 | 0x4563B0 | 0x456740 |
| `CAOAScene::CAOAScene` | 0x44A730 | 0x4494F0 | 0x448070 | 0x448330 |
| `CAOAScene::ActivateGfxEngine` | 0x44B350 | 0x44A090 | 0x448C40 | 0x448F00 |
| `CAOAScene::Frame` | 0x44D410 | 0x44C160 | 0x44AD60 | 0x44B020 |
| `CAOAScene::TickScene` | 0x44C090 | 0x44ADE0 | 0x449900 | 0x449BC0 |
| `CAOAScene::DrawFlight` | 0x44D690 | 0x44C3E0 | 0x44AFD0 | 0x44B290 |
| `WakeupTimerProc` | 0x449CF0 | 0x448AB0 | 0x446E70 | 0x447130 |
| `CAOAWorld::Init` | 0x4A4AD0 | 0x4A55C0 | 0x4A2770 | 0x4A2740 |
| `CAOAWorld::Update` | 0x4AEE90 | 0x4AF970 | 0x4AD250 | 0x4AD220 |
| `CDx7Api::Setup` | 0x51A440 | 0x51B2A0 | 0x551F30 | 0x552040 |
| `CDx7Api::PageFlip` | 0x51BA30 | 0x51C890 | 0x5530A0 | 0x5531B0 |
| `g_bAppActive` | 0x5E3514 | 0x5E3CD0 | 0x5E6E28 | 0x5E6E28 |
| `g_bQuit` | 0x5E3515 | 0x5E3CD1 | 0x5E6E29 | 0x5E6E29 |
| `g_cAOAStationDlg` | 0x5E36F0 | 0x5E3F18 | 0x5E70A8 | 0x5E70A8 |

The addresses of all functions are in `docs/versions/`. To read a function, look for its address of 2.8.0 in `src/`.
