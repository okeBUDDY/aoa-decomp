# Fast client start (autologin)

This explains how AoAClient can log in without the user typing anything: what turns it on, the settings record that the client reads
first, the `params.aoa` table that supplies the port, and the `.lgn` player login file, exact enough to write one. `tools/make_lgn.py`
writes a valid `.lgn` and the file that picks the server.

It holds for 2.8.0, 2.8.2, 2.9.2 and 2.11.1: all four work the same way and read and write the same files. Addresses in the text are those
of 2.8.0; [section 7](#7-addresses-in-each-build) has the others. All integers in the files are little-endian. Both ways to turn it on were run with
the original exe of each build under Wine, up to the request to the station's server.

## 1. Triggers

Autologin turns on in either of two ways. Only the first lets you choose the server.

**`notify_state.dat`.** `CClientComm::Init` (0x432F30) opens `notify_state.dat` in the current directory, reads it with
`fscanf("%d %d %f %f %f %d")`, and then deletes it. The fields are:

| # | Type | Member of CClientComm | Meaning |
|---|---|---|---|
| 1 | int | `m_cNotifyAddr` | Station server's IPv4 address as a raw `in_addr` (network byte order read as a little-endian int). 127.0.0.1 = `16777343` |
| 2 | int | | When the file was written, a `GetTickCount()` value |
| 3–5 | float | `m_afNotifyPos` | The ship's position; 0 works |
| 6 | int | `m_iNotifyNumber` | A number that the client only reads back and writes again; 0 works |

If `GetTickCount() < tick + 20000` (an unsigned compare), it logs `CClientComm::Init BF enable`, deletes `execchk.bin`, and sets
`g_bAutoLogin` and `m_bNotifyAutoLogin`. To make the check pass whenever the file is read, use tick `-20001`: then `tick + 20000` wraps
to 0xFFFFFFFF.

Example: `16777343 -20001 0 0 0 0`

The game writes this file itself, every second in flight, so that a client that restarts itself for an update can log in again and fly on
where it was. That is why this way also skips the download of new resources after the login (the update dialog), which the command line
does not.

**Command line.** `CAoAClientApp::InitInstance` (0x407AA0) does `_stricmp(m_lpCmdLine, "autologin")`. The **whole** command line must be
the word `autologin` (any case) with nothing else, so run `AoAClient.exe autologin`. It sets `g_bAutoLogin` (0x5E3516). The server can't be
chosen this way: see step 4 below.

## 2. What happens on autologin

1. `CAOALoginDlg::SetLoginWnd` (0x445AD0) reads the settings record (section 3). If `m_bSaveLogin` is set **or** autologin is on, it loads the `.lgn`
   for the name in `m_acLastLogin` into `g_cLoginInfo` (0x5E3848), through `CAOAScene::LoadLoginInfo` (0x455C10).
2. `FillFields` (0x445D50) copies the login e-mail (.lgn +0x44) into the login box. In autologin mode it also copies the password (+0x38).
3. The port is `CParams::GetValue("STATION_RUNONPORT")` (section 4). It is written into the settings' `m_usPort`.
4. The dialog sends itself `WM_COMMAND IDC_LOGIN`, without looking up `aoahost.com` first. `LoginToStation` (0x445E00) first overwrites the
   settings' `m_cServerAddr` with the address in the server box, `inet_addr(text)`. In autologin nothing has filled that box yet, so **the
   server that `settings.aoa` remembers is lost here**. Then it picks the host in this order:
   1. `m_cNotifyAddr` (the address from `notify_state.dat`) if it is not zero;
   2. otherwise the settings' `m_cServerAddr` if it is not zero;
   3. otherwise `66.154.81.18`.

   For an empty text, `inet_addr` gives INADDR_NONE on Windows Server 2003 and later, so the second case holds and the client tries
   255.255.255.255 (all four builds did under Wine). On Windows XP and earlier it gives 0
   ([Microsoft's page](https://learn.microsoft.com/en-us/windows/win32/api/winsock2/nf-winsock2-inet_addr)), so the third case holds there.

   It writes the address back to `m_cServerAddr`, logs `autologin [%s]` and calls `SetServerHost`.
5. Before it picks the host, `LoginToStation` copies the login box into `m_acLastLogin`, saves `settings.aoa` (`CAOAWorld::FreeResources`, 0x4A7C60) and
   saves the `.lgn` (`SaveLoginInfo`, 0x455950). Afterwards it calls `SetLoginServer(host, port)` and `ConnectToStation`.

If the server doesn't know the player, 2.8.x asks whether to make a new handle; from 2.9.2 on the login ends there, and accounts are made
on a web page.

## 3. Settings record (`settings.aoa`)

The settings are a record of 0x26C bytes (`CPrefs`, AoAGame.h) named `aoa_settings` inside the data file `settings.aoa`. `g_pcWorld` holds
the file's handler, `m_pcSettings`, and the record, `m_pcPrefs`. The data file (`CDataHandler`: ctor 0x56A980, FindEntry 0x56AB20,
GetEntrySize 0x56B940, GetEntry 0x56B590, ReadIn 0x56B320, PutData 0x56AC00) has a directory of 0x118-byte entries: name, crc16 at +0xFE,
file position at +0x100, size at +0x108, and compress/encrypt flags at +0x10C/+0x110. The record is **compressed and then encrypted**
(`CCipher::Encrypt`, 0x56D400 and 0x56D5D0), so it is not practical to write by hand. Let the client make it, and steer autologin with
`notify_state.dat` and the `.lgn` instead.

If the file is missing or invalid, the client uses these defaults:

| Offset | Value | Meaning |
|---|---|---|
| +0x000 to +0x13F | | options of the flight display; some are on |
| +0x140 | 10 (byte) | |
| +0x144 | 1.0f | |
| +0x148 | 5 (byte) | |
| +0x14A | 50000 (u16) | |
| +0x14C | 10000 (u32) | |
| +0x152 | 5033 (u16) | local port |
| +0x154 | 5033 (u16) | `m_usPort`, station port (overwritten from STATION_RUNONPORT) |
| +0x158 | 0x423963D8 (`in_addr` 216.99.57.66) | `m_cServerAddr`, last station server |
| +0x15C | 1 | |
| +0x15D | 1 | `m_bSaveLogin` |
| +0x15E, +0x15F | 1 | |
| +0x168 | `"1024x768x16"` | display mode |
| +0x1A4 | `""` | `m_acLastLogin`, last login name |

**First-run catch.** With the default `m_acLastLogin` = `""`, the path of the `.lgn` becomes `\_.lgn`, at the root of the current drive. So autologin
only works after one manual login, which stores the name and writes `<name>\<name>_.lgn`. You can also place a file at `\_.lgn`, which
`make_lgn.py --path` supports.

## 4. CParams and `params.aoa`

`CParams` works on a static table at 0x5D75F8 of 0x44-byte entries (`char name[0x40]; float value;`), ended by one whose name starts
with `~`. It has 115 names in 2.8.x and 120 from 2.9.2 on. Lookups (`GetIndexedLookup`, 0x4C2240) are case-insensitive. The overloads of
`GetValue` convert the float to the type that the caller wants.

`CParams::Init` (0x4C1F70), called when the world starts, reads the **text** file `params.aoa` from the current directory:

- One `NAME VALUE` pair per line, separated by whitespace. The value is parsed with `atof`.
- Lines starting with `#` are comments.
- An unknown name logs `WARNING CParams::Init could not match` and is skipped.
- **The last line is dropped if it has no trailing newline.**
- If the file is missing, the built-in defaults stay.

Port defaults, the same in all four builds:

| Name | Default |
|---|---|
| STATION_RUNONPORT | 5033 |
| SERVERPORT | 5033 |
| LOCALPORT | 5033 |
| NAMESERVERPORT | 5032 |
| GAMESERVERPORT | 5031 |
| STATION_TCPJOBPORT | 5034 |

Example `params.aoa`:

```
# point the client's station login at port 6033
STATION_RUNONPORT 6033
```

## 5. `.lgn` file format

- Path: `"%s\\%s_.lgn"` filled with (name, name), relative to the current directory. For example, `Pilot\Pilot_.lgn`.
- Loader: `LoadLoginInfo` (0x455C10). It reads the whole file (`CDataFile::Load`, 0x56A7E0) and calls `CPlayerLoginInfo::Read` (0x47B7B0).
  An empty or missing file is ignored.
- Writer: `SaveLoginInfo` (0x455950) makes the folder, with `WARNING: Unable to create player login info file.` in the log if that fails, and calls
  `CPlayerLoginInfo::Write` (0x47B380).
- The file is plain: **no compression and no encryption**.

The four builds write the same file but for the game's version in row 3. `make_lgn.py` writes the same bytes as 2.8.0, and
with `--build 2` as 2.8.2. Later builds read its file too, but take it for an older version's.

### CStr encoding

A string field is:

```
u32  0x05765768        tag
u32  len               strlen, not counting the NUL
u8   chars[len + 1]    including the terminating NUL
```

An empty string is `68 57 76 05 00 00 00 00 00` (9 bytes).

### Layout (format version 13)

| # | Type | Object offset | Read when | Meaning |
|---|---|---|---|---|
| 1 | u32 | – | always | magic `0x7058DA7A`. On mismatch, Read rewinds 4 bytes and returns false. |
| 2 | u32 | – | always | `0x0001000D`. The high word must be 1; the low word is the format version *v* (13). |
| 3 | u32 ×3 | +0xA8, +0xAC, +0xB0 | always | version of the game that wrote the file, as 2, 8, 0. An older one than the program's only makes the client show the window with news about the game (`CheckLoginName`, 0x455500). |
| 4 | CStr | +0x2C | always | player / login name |
| 5 | CStr | +0x38 | always | password (plain text) |
| 6 | CStr | +0x44 | always | login e-mail (shown in the login box) |
| 7 | CStr | +0x50 | always | first name, of an old form for new accounts |
| 8 | CStr | +0x5C | always | unused |
| 9 | CStr | +0x68 | always | last name, of the same form |
| 10 | u32 | +0xBC | always | flags (below) |
| 11 | CStr | +0x8C | v > 1 | the ship, default `"Ym Khtat"` |
| 12 | CStr | +0x80 | v ≥ 3 | display device, default `"Primary"` |
| 13 | CStr | +0x74 | v ≥ 3 | resolution, default `"1024x768"` |
| 14 | u32 ×4 | +0x18, +0x1C, +0x20, +0x24 | v > 3 | of the same form: time zone, processor's MHz, processor, where the player heard of the game |
| 15 | float | +0x28 | v > 4 | brightness, default 0.5 |
| 16 | u32 n, then n × 64 bytes | +0x4 | v > 6 | marks for other players: id, disposition, radar mark, 52 unused bytes |
| 17 | u32 n, then n × 8 bytes | +0xC0 | v > 7 | when to tell that a player came online: id, one of `NOTIFY_..` |
| 18 | CStr | +0x98 | v > 8 | unused |
| 19 | float | +0xB4 | v ≥ 11 | curve of the joystick, default 0.5 (`0x3F000000`) |
| 20 | u32 | +0xB8 | v ≥ 13 | sight: 0 dot, 1 crosshair |

`CPlayerLoginInfo::Reset` (0x47AFE0) sets the defaults before Read runs: empty strings and zeros but for those shown, and the flags 0x22FB.

**A file that ends early triggers the assert, and the client calls `exit(2)`.** Write every field for the version you declare.

### Flags (+0xBC)

| Bit | | Meaning |
|---|---|---|
| 0, 1 | 0x3 | mail about updates and events, of the old form |
| 2 | 0x4 | unused, cleared on read |
| 3 | 0x8 | music |
| 4 | 0x10 | billboarding |
| 5 | 0x20 | nebulae |
| 6 | 0x40 | sound |
| 7 | 0x80 | remember the password |
| 8 | 0x100 | offline, set by "Play Offline" |
| 9 | 0x200 | switch the display mode (otherwise in a window) |
| 10 | 0x400 | simple safe zones |
| 11 | 0x800 | fly with the mouse |
| 12 | 0x1000 | invert Y |
| 13 | 0x2000 | joystick |
| 14 | 0x4000 | the joystick's throttle trims |
| 15 | 0x8000 | new account, cleared on read |

Version fix-ups on read: v < 3 clears 0x190, v < 6 clears 0x400, and v ≤ 10 does `flags = (flags & 0xFFFFA7FF) | 0x2000`. For v13, write
the default `0x22FB`.

### Minimal v13 file

```
7A DA 58 70                  magic
0D 00 01 00                  version 13
02 00 00 00  08 00 00 00  00 00 00 00   game version 2.8.0
CStr name, CStr password, CStr e-mail
CStr "", CStr "", CStr ""
FB 22 00 00                  flags
CStr "Ym Khtat", CStr "Primary", CStr "1024x768"
00×16                        four u32
00 00 00 3F                  0.5f
00 00 00 00                  0 × 64-byte records
00 00 00 00                  0 × 8-byte records
CStr ""
00 00 00 3F                  0.5f
00 00 00 00                  u32
```

`python3 tools/make_lgn.py NAME PASSWORD EMAIL [--out DIR | --path FILE] [--build N] [--notify IP]` writes exactly this, to
`DIR/NAME/NAME_.lgn` by default. `--build` is the last number of the game version, 0 for 2.8.0. `--notify IP` also writes `DIR/notify_state.dat` (section 1).

## 6. Recipe: start straight into the station login

1. Log in manually once so that `settings.aoa` records your name. If you skip this, write the `.lgn` to `\_.lgn` on the client's drive.
2. Generate `<name>\<name>_.lgn` next to the exe with `make_lgn.py`.
3. Write `notify_state.dat` with your server's IP as a raw int and tick `-20001`, or let `make_lgn.py --notify IP` do it, and start the client without
   arguments. It is deleted at every start, so write it before each one.
4. To pick the port: add `STATION_RUNONPORT <port>` to `params.aoa`, ending with a newline.

On a machine with sound, let a new installation unpack its sounds once before you use this: start "Play Offline", or log in without `notify_state.dat` and let the
update dialog finish. Without that the client crashes when it enters the arena (seen in 2.8.0 and 2.11.1), and `notify_state.dat` skips the step.

## 7. Addresses in each build

| What | 2.8.0 | 2.8.2 | 2.9.2 | 2.11.1 |
|---|---|---|---|---|
| `CAoAClientApp::InitInstance` | 0x407AA0 | 0x406DB0 | 0x407BF0 | 0x407BC0 |
| `CClientComm::Init` | 0x432F30 | 0x431D70 | 0x42F0E0 | 0x42F4E0 |
| `CAOALoginDlg::SetLoginWnd` | 0x445AD0 | 0x4448B0 | 0x442F60 | 0x443220 |
| `CAOALoginDlg::FillFields` | 0x445D50 | 0x444B30 | 0x4431E0 | 0x4434A0 |
| `CAOALoginDlg::LoginToStation` | 0x445E00 | 0x444BE0 | 0x443290 | 0x443550 |
| `LoginDlgProc` | 0x446A20 | 0x445800 | 0x443CB0 | 0x443F70 |
| `CAOAScene::CheckLoginName` | 0x455500 | 0x454260 | 0x453150 | 0x453410 |
| `CAOAScene::SaveLoginInfo` | 0x455950 | 0x4546B0 | 0x4535A0 | 0x453860 |
| `CAOAScene::LoadLoginInfo` | 0x455C10 | 0x454970 | 0x453860 | 0x453B20 |
| `CPlayerLoginInfo::Reset` | 0x47AFE0 | 0x47BCC0 | 0x478B20 | 0x478FE0 |
| `CPlayerLoginInfo::Write` | 0x47B380 | 0x47C060 | 0x478E30 | 0x4792F0 |
| `CPlayerLoginInfo::Read` | 0x47B7B0 | 0x47C490 | 0x479260 | 0x479720 |
| `CAOAWorld::FreeResources` | 0x4A7C60 | 0x4A8790 | 0x4A58F0 | 0x4A58C0 |
| `CParams::Init` | 0x4C1F70 | 0x4C2560 | 0x4C11F0 | 0x4C0F60 |
| `CParams::GetIndexedLookup` | 0x4C2240 | 0x4C2830 | 0x4C14C0 | 0x4C1230 |
| `CDataFile::Load` | 0x56A7E0 | 0x56BC70 | 0x5283B0 | 0x5283D0 |
| `CDataHandler::CDataHandler` | 0x56A980 | 0x56BD90 | 0x5284D0 | 0x5284F0 |
| the table of `CParams` | 0x5D75F8 | 0x5D7D70 | 0x5D8110 | 0x5D8108 |
| `g_pcWorld` | 0x5E34F4 | 0x5E45C8 | 0x5E7728 | 0x5E7728 |
| `g_bAutoLogin` | 0x5E3516 | 0x5E3CD2 | 0x5E6E2A | 0x5E6E2A |
| `g_cLoginInfo` | 0x5E3848 | 0x5E4088 | 0x5E7208 | 0x5E7208 |

| Offset of | 2.8.0 | 2.8.2 | 2.9.2 | 2.11.1 |
|---|---|---|---|---|
| `CClientComm::m_iNotifyNumber` | +0x11F4 | +0x11F4 | +0x11F8 | +0x11F8 |
| `CClientComm::m_bNotifyAutoLogin` | +0x11F8 | +0x11F8 | +0x11FC | +0x11FC |
| `CClientComm::m_afNotifyPos` | +0x11FC | +0x11FC | +0x1200 | +0x1200 |
| `CClientComm::m_cNotifyAddr` | +0x1208 | +0x1208 | +0x120C | +0x120C |
| `CAOAWorld::m_pcPrefs` | +0xDDB64 | +0xDEC34 | +0xDEF50 | +0xDEF50 |

The offsets in the settings record, in `g_cLoginInfo` and in the files are the same in all four.
