// The ids of the resources in AoAClient.rc, by dialog. A number can have
// several names: the dialogs were made at different times and use the same
// numbers.
// All names but NOGFX_DIALOG are ours. Rows below "only in the .rc file" stand
// for controls that no code asks for.
#ifndef RESOURCE_H
#define RESOURCE_H

// Dialogs
#define IDD_RELOGIN 0x65
#define IDD_ACCOUNT_INFO 0x67
#define IDD_LOGIN 0x7F
#define IDD_STATION 0x80
#define IDD_DISCLAIMER 0x82
#define IDD_BUG_REPORT 0x83
#define IDD_STATION_SQUADS 0x84
#define IDD_ST_ROSTER_PANE 0x85
#define IDD_ST_DISPOSITION 0x86
#define IDD_ST_FIND_PANE 0x87
#define IDD_ST_NEW_SQUAD 0x88
#define IDD_ACCOUNT 0x89
#define IDD_ST_PLAYER_INFO 0x8A
#define IDD_ST_OPTIONS 0x8B
#define IDD_OC_MAIN 0x8C
#define IDD_OC_BANK 0x8F
#define IDD_OC_HANGER 0x90
#define IDD_OC_NAME_SEARCH 0x91
#define IDD_OC_STORE 0x92
#define IDD_ST_ADD_HANDLE 0x93
#define IDD_HANDLE 0x9B
#define IDD_ASSERT 0x9C  // unused
#define IDD_UPDATE 0x9D
// the code asks for it by this text, which finds nothing (docs/QUIRKS.md)
#define NOGFX_DIALOG 0x9E
#define IDD_LOGIN_ERR 0x9F
#define IDD_OC_PROGRESS 0xA1
#define IDD_MOTD_LIST 0xA3
#define IDD_MOTD_MESSAGE 0xA4
#define IDD_OC_SYSTEMS 0xA6
#define IDD_OC_GUNS 0xA7
#define IDD_OC_RACKS 0xA8
#define IDD_STATION_CHAT 0xAB
#define IDD_STATION_PROFILE 0xAC
#define IDD_STATION_SERVERS 0xAD
#define IDD_STATION_OPTIONS 0xAE
#define IDD_SQUAD_TREATY 0xBA
#define IDD_ST_SQUAD_MGR 0xBB
#define IDD_SQUAD_ROSTER 0xBC
#define IDD_STATION_DEFUNCT 0xBF  // old controls of IDD_STATION, unused
#define IDD_SQUAD_MESSAGES 0xC0
#define IDD_SCENARIO 0xC1
#define IDD_CHARACTER 0xC3
#define IDD_WARNING 0xC4
#define IDD_NEW_CHARACTER 0xC5
#define IDD_CHARACTER_ATTRIBUTES 0xC6
#define IDD_CHARACTER_SKILLS 0xC7
#define IDD_CHARACTER_HISTORY 0xC8
#define IDD_CHARACTER_START 0xC9
#define IDD_SELECT 0xCA

// Cursors
#define IDC_GAME_ARROW 0x66
#define IDC_GAME_CROSS 0x67

// Bitmaps
#define IDB_SYMBOLS 0x7B  // five signs with their masks, unused
#define IDB_SYMBOL_MASKS 0x7D
#define IDB_ST_HANDLES 0x81  // loaded and freed again, unused

// Menus
#define IDR_SQUAD_MENU 0xA5  // unused
#define IDR_TREATY_PROPOSE_MENU 0xBC
#define IDR_TREATY_CANCEL_MENU 0xBD

// Commands of IDR_SQUAD_MENU
#define ID_MAKE_LEADER 40002
#define ID_MAKE_DEPUTY 40003
#define ID_MAKE_WING_LEADER 40004
#define ID_DEMOTE 40005
#define ID_KICK 40006
#define ID_PLAYER_INFO 40007
#define ID_SEARCH_INFO 40008
#define ID_ACCEPT_MESSAGE 40009
#define ID_DENY_MESSAGE 40010
#define ID_DELETE_MESSAGE 40011
#define ID_CLEAR_MESSAGES 40012

// Commands of the treaty menus. The code takes "Non-Aggression" and "Neutrality
// Pact" the wrong way round, here and for the two buttons
#define ID_DECLARE_WAR 40014
#define ID_PROPOSE_NON_AGGRESSION 40015
#define ID_PROPOSE_NEUTRALITY 40016
#define ID_PROPOSE_PARTNERSHIP 40017
#define ID_PROPOSE_ALLIANCE 40018
#define ID_SQUAD_DETAILS 40019
#define ID_CANCEL_TREATY 40020

// Text that no build has: there is no string table
#define IDP_SOCKETS_INIT_FAILED 0x68

// The login window (IDD_LOGIN)
#define IDC_LOGIN_EMAIL 0x3F1
#define IDC_SAVE_PASSWORD 0x3F2
#define IDC_SAVE_LOGIN 0x3F3
#define IDC_SERVER 0x3F5
#define IDC_PASSWORD 0x3F9
#define IDC_QUIT 0x432
#define IDC_LOGIN_STATUS 0x434
#define IDC_LOGIN_SKIN 0x504  // ActiveSkin form control
// buttons; the skin's objects for them have other names
#define IDC_LOGIN 0x3F4           // "PlayOnlineButton"
#define IDC_PLAY_OFFLINE 0x3F6    // "PlayOfflineButton"
#define IDC_TUTORIAL_MODE 0x3F7   // "TutorialModeButton": offline too
#define IDC_SEND_PASSWORD 0x3F8   // "SendPasswordButton"
#define IDC_CREATE_ACCOUNT 0x43E  // "CreateAccountButton"

// The box for login errors (IDD_LOGIN_ERR)
#define IDC_ERR_TITLE 0x402
#define IDC_ERR_OK 0x403
#define IDC_ERR_TEXT 0x404

// "Would you like to create it?" (IDD_HANDLE)
#define IDC_HANDLE_LOGIN 0x40B
#define IDC_HANDLE_NO 0x40C
#define IDC_HANDLE_YES 0x40D

// The dialogs for accounts (IDD_ACCOUNT, IDD_RELOGIN, IDD_ACCOUNT_INFO)
#define IDC_ACCOUNT_OK 0x4A7
#define IDC_RELOGIN_EMAIL 0x3F3
#define IDC_NEW_ACCOUNT_FOCUS 0x473
#define IDC_ACCOUNT_EMAIL 0x43F
#define IDC_FORM_FIRST_NAME 0x41B
#define IDC_ACCOUNT_CANCEL 0x443  // the relogin dialog has it too
#define IDC_NEW_ACCOUNT_EMAIL 0x475
#define IDC_ACCOUNT_FIRST_NAME 0x473
#define IDC_ACCOUNT_LAST_NAME 0x474
#define IDC_ACCOUNT_CPU 0x4F7
#define IDC_ACCOUNT_NOTIFY_UPDATES 0x4F8
#define IDC_ACCOUNT_NOTIFY_EVENTS 0x4F9
#define IDC_ACCOUNT_VIDEO 0x4FD
#define IDC_ACCOUNT_SEND 0x4A7

// The update of the game's files (IDD_UPDATE)
#define IDC_UPD_QUIT 0x40E
#define IDC_UPD_FILE 0x413
#define IDC_UPD_NEXT_FILE 0x414
// the status of the file and of its record, up to 2.3.1's dialog
#define IDC_UPD_FILE_STATUS 0x415
#define IDC_UPD_RECORD_STATUS 0x416
#define IDC_UPD_TOTAL_PERCENT 0x417
#define IDC_UPD_FILE_PERCENT 0x418
#define IDC_UPD_RATE 0x419
#define IDC_UPD_ACTION 0x491
#define IDC_UPD_RESOURCE_LABEL 0x492
#define IDC_UPD_FILE_COUNT 0x554
#define IDC_UPD_TOTAL_COUNT 0x555
#define IDC_UPD_FILE_BAR 0x556
#define IDC_UPD_TOTAL_BAR 0x557

// The disclaimer (IDD_DISCLAIMER)
// only in the .rc file
#define IDC_DISCLAIMER_CONTINUE 0x42F
#define IDC_DISCLAIMER_QUIT 0x432
#define IDC_DISCLAIMER_TITLE 0x433
#define IDC_DISCLAIMER_AGREE 0x431
#define IDC_DISCLAIMER_FRAME 0x43C

// The choice of a scenario for offline play (IDD_SCENARIO)
// only in the .rc file
#define IDC_SCENARIO_MISSION 0x558
#define IDC_SCENARIO_GROUP 0x495
#define IDC_SCENARIO_CONTINUE 0x559

// The station window (IDD_STATION); its pages also stand alone in
// IDD_STATION_SERVERS, .._PROFILE and .._OPTIONS

// Names of the login window's controls that the code looks for here, where the
// last two (IDC_SERVER is the other) are Play and Bug Report
#define IDC_NAME 0x3F1
#define IDC_LOGIN_BUTTON 0x3F4

// The old controls
#define IDC_STATUS 0x3F8
#define IDC_BTN_SQUADMGR 0x464
// two group boxes, "Chat" and "AoA Notify", gone from the dialog since 2.7.1;
// CAOAStationDlg::MeasureLayout still wants to move them along
#define IDC_ST_CHAT_GROUP 0x48E
#define IDC_ST_NOTIFY_GROUP 0x48F
// the rest is still there
#define IDC_ST_PLAYER_LIST 0x3E8
#define IDC_ST_PLAY 0x3F4
#define IDC_ST_BUG_REPORT 0x3F5
#define IDC_ST_ADD_HANDLE 0x3F6
#define IDC_ST_QUIT 0x432
#define IDC_ST_MESSAGES 0x443
#define IDC_ST_COMMIT 0x47E  // the new password
#define IDC_ST_CHANGE_PASSWORD 0x481
#define IDC_ST_OUTERCHANGE 0x49A
#define IDC_SRV_SHOW_SELECTED 0x427  // players of the chosen server
#define IDC_SRV_SHOW_ONLINE 0x42A    // players of all servers
#define IDC_SRV_SHOW_STATION 0x42C   // players in the station
#define IDC_SRV_LIST 0x42B
#define IDC_SRV_TOTAL_PLAYERS 0x429
#define IDC_SRV_TOTAL_PLAYERS2 0x42D
#define IDC_SRV_ARENA_PLAYERS 0x42E

// ActiveSkin controls. They have no text in the dialog, so most names only say
// what they are and which page they belong to. The buttons lie over the old
// ones.
#define IDC_STATION_SKIN 0x504  // ActiveSkin form control
#define IDC_SKIN_PLAY 0x509
#define IDC_SKIN_QUIT 0x50A
#define IDC_SKIN_BUG_REPORT 0x50B
#define IDC_SKIN_SHOW_ALL 0x50C  // player list filter tabs
#define IDC_SKIN_ONLINE_SELECTED 0x50D
#define IDC_SKIN_ONLINE_STATION 0x50E
#define IDC_SKIN_RESET_HUD 0x52D         // options page
#define IDC_SKIN_PROFILE_PASSWORD 0x52F  // profile page
#define IDC_SKIN_ADD_HANDLE 0x530
#define IDC_SKIN_COMMIT 0x531
#define IDC_SKIN_OUTERCHANGE 0x538
#define IDC_SKIN_CHARACTER 0x53A  // 2.9.2
#define IDC_SRV_PANEL1 0x514
#define IDC_SRV_PANEL2 0x515
#define IDC_SRV_SELECTED_LABEL 0x50F
#define IDC_SRV_ALL_LABEL 0x510
#define IDC_SRV_STATION_LABEL 0x511
#define IDC_SRV_LOGINS_LABEL 0x508
#define IDC_SRV_SHOW_ALL 0x428  // players that are offline too
#define IDC_ST_FIND_COLUMN 0x477
#define IDC_ST_TEXT_ANCHOR 0x436  // where the text window sits
#define IDC_ST_CHAT_EDIT 0x473
#define IDC_ST_MESSAGE_LIST 0x485  // the chat, up to 2.3.1
#define IDC_ST_OPTIONS 0x405       // "More Options...", up to 2.3.1
#define IDC_GFX_DEBUG 0x43D        // "Gfx Debug": play in a window
#define IDC_ST_PLAYER_INFO 0x465   // station window

// Its page of options, and the options dialog (IDD_ST_OPTIONS)
#define IDC_OPT_BILLBOARDING 0x3FA
#define IDC_OPT_NEBULAE 0x3FB
#define IDC_OPT_SIMPLE_SAFE_ZONE 0x3FC
#define IDC_OPT_SOUND 0x3FF
#define IDC_OPT_MUSIC 0x400
#define IDC_OPT_DEVICE 0x401        // combo box of the display devices
#define IDC_OPT_MODE 0x402          // combo box of the display modes
#define IDC_OPT_DETECT 0x406        // "<-": detect the display hardware
#define IDC_OPT_GAMMA_NORMAL 0x41F  // "Normal"
#define IDC_OPT_GAMMA_P1 0x420      // "+1"
#define IDC_OPT_GAMMA_P2 0x421      // "+2"
#define IDC_OPT_GAMMA_M1 0x422      // "-1"
#define IDC_OPT_GAMMA_M2 0x423      // "-2"
#define IDC_OPT_INVERT_Y 0x48A
#define IDC_OPT_FLIGHT_CONTROL 0x48B
#define IDC_OPT_THROTTLE_TRIM 0x48C
#define IDC_OPT_PANEL1 0x51E
#define IDC_OPT_PANEL2 0x523
#define IDC_OPT_PANEL3 0x522
#define IDC_OPT_PANEL4 0x521
#define IDC_OPT_DEVICE_LABEL 0x527
#define IDC_OPT_MODE_LABEL 0x528
#define IDC_OPT_SAFE_ZONE_LABEL 0x529
#define IDC_OPT_NEBULAE_LABEL 0x52C
#define IDC_OPT_BILLBOARDING_LABEL 0x52B
#define IDC_OPT_SOUND_LABEL 0x51F
#define IDC_OPT_MUSIC_LABEL 0x520
#define IDC_OPT_GAMMA_LABEL 0x52E
#define IDC_OPT_CONTROL_LABEL 0x524
#define IDC_OPT_THROTTLE_LABEL 0x525
#define IDC_OPT_INVERT_Y_LABEL 0x526
// the button of the dialog is IDC_OPT_RESET_HUD, so nothing sends this
#define IDC_ST_RESET_HUD 0x490
#define IDC_OPT_GRAPHICS 0x3F6
// only in the .rc file
#define IDC_OPT_RESET_HUD 0x48D

// Its page of the player's profile, and the dialog for it (IDD_ST_PLAYER_INFO)
#define IDC_PRF_SQUAD 0x441
#define IDC_PRF_HANDLE 0x442
#define IDC_PRF_NEW_PASSWORD 0x474
#define IDC_PRF_CONFIRM_PASSWORD 0x475
#define IDC_PRF_OLD_PASSWORD 0x489
#define IDC_PRF_PANEL 0x535
#define IDC_PRF_HANDLE_LABEL 0x536
#define IDC_PRF_SQUAD_LABEL 0x537
#define IDC_PRF_OLD_LABEL 0x532
#define IDC_PRF_NEW_LABEL 0x533
#define IDC_PRF_CONFIRM_LABEL 0x534
#define IDC_INFO_LIST 0x47F
#define IDC_INFO_HANDLE 0x482
// only in the .rc file
#define IDC_INFO_OLD_LABEL 0x486
#define IDC_INFO_NEW_LABEL 0x487
#define IDC_INFO_CONFIRM_LABEL 0x488

// A new handle (IDD_ST_ADD_HANDLE)
#define IDC_NEW_HANDLE_NAME 0x442
#define IDC_NEW_HANDLE_CANCEL 0x443
#define IDC_NEW_HANDLE_EMAIL 0x473
#define IDC_NEW_HANDLE_PASSWORD 0x475
#define IDC_NEW_HANDLE_REQUEST 0x4A7

// The bug report (IDD_BUG_REPORT)
#define IDC_RPT_SEND 0x40E
#define IDC_RPT_CANCEL 0x40F
#define IDC_RPT_TEXT 0x439
#define IDC_RPT_COUNT 0x43A
#define IDC_RPT_MAX 0x43B

// The chat windows (IDD_STATION_CHAT, NOGFX_DIALOG)
#define IDC_CHAT_SKIN 0x504  // ActiveSkin form control
#define IDC_CHAT_EDIT 0x473
#define IDC_CHAT_LIST 0x49B
#define IDC_CHAT_QUIT 0x3F5
#define IDC_CHAT_ACTIVATE 0x3F6  // check box: give the game window the focus
#define IDC_CHAT_LINE 0x40F
#define IDC_CHAT_MESSAGES 0x43B

// The messages of the day (IDD_MOTD_LIST, IDD_MOTD_MESSAGE)
#define IDC_MOTD_DELETE 0x443
#define IDC_MOTD_TEXT 0x473
#define IDC_MOTD_MESSAGES 0x49B
#define IDC_MOTD_READ 0x4F9

// The old squad manager (IDD_ST_SQUAD_MGR), its panes and a new squad
#define IDC_ST_SQUAD_COMBO 0x465  // squad manager
#define IDC_ST_FIND_LIST 0x468    // find pane results
#define IDC_ST_MOTD_LIST 0x45A    // squad pane: message-of-the-day list
#define IDC_ST_ROSTER_LIST 0x45C  // squad pane: roster list
#define IDC_ST_DENY_INVITES 0x452
#define IDC_ST_CLEAR_SELECTED 0x453      // squad manager
#define IDC_ST_DENY_SOLICITATIONS 0x453  // roster
#define IDC_ST_EXPEL_MEMBER 0x444        // roster page buttons
#define IDC_ST_SET_LEADER 0x445
#define IDC_ST_ROSTER_ANCHOR 0x470  // where the roster pane sits
#define IDC_ST_INVITE 0x469         // find pane buttons
#define IDC_ST_SOLICIT 0x46A
#define IDC_ST_SQUAD_INFO 0x46B
#define IDC_ST_FIND_SQUADS 0x46F   // find pane: search squads (else players)
#define IDC_ST_FIND_GO 0x46D       // find pane: search
#define IDC_ST_FIND_PLAYERS 0x46E  // find pane: search players
#define IDC_ST_FIND_ANCHOR 0x471   // where the find pane sits
#define IDC_ST_FIND_EDIT 0x476
#define IDC_ST_ACCEPT_REQUEST 0x44F  // of the MOTD pane, by what they do
#define IDC_ST_DENY_REQUEST 0x450
#define IDC_ST_CLEAR_REQUESTS 0x451
#define IDC_ST_RETIRE_SQUAD 0x443
#define IDC_ST_NEW_SQUAD 0x466
#define IDC_ST_LEAVE_SQUAD 0x467
#define IDC_ST_SQUAD_NAME 0x478  // roster pane, up to 2.3.1: the squad's name
#define IDC_ST_MY_SQUAD 0x47A    // roster pane, up to 2.3.1: show the own squad
// these four stand in no dialog of any build, and nothing reads their choice
#define IDC_ST_RADIO1 0x479
#define IDC_ST_RADIO2 0x47A
#define IDC_ST_RADIO3 0x47B
#define IDC_ST_RADIO4 0x47C
#define IDC_ST_DISPOSITION_FRAME 0x472
#define IDC_ST_FIND_DISPOSITION 0x46C  // find pane, up to 2.3.1
#define IDC_ST_NOT_THERE_474 0x474     // in no dialog of the squad window
#define IDC_NEW_SQUAD_NAME 0x473
#define IDC_NEW_SQUAD_LEADER 0x475
// only in the .rc file
#define IDC_DISPOSITION_ALLY 0x455
#define IDC_DISPOSITION_FRIEND 0x456
#define IDC_DISPOSITION_UNFRIENDLY 0x457
#define IDC_DISPOSITION_HOSTILE 0x458
#define IDC_DISPOSITION_NEUTRAL 0x459
#define IDC_DISPOSITION_LIST 0x45D
#define IDC_DISPOSITION_CLEAR_ALL 0x442

// The squads window (IDD_STATION_SQUADS)
#define IDC_LEAVE_SQUAD 0x546
#define IDC_RETIRE_SQUAD 0x547
#define IDC_CREATE_SQUAD 0x548  // "New Squad"
#define IDC_PAGE_FRAME 0x549    // where the pages sit
#define IDC_ROSTERS 0x54A       // these three show a page each
#define IDC_DIPLOMACY 0x54B
#define IDC_SQUAD_MESSAGES 0x54C
#define IDC_SQUAD_COMBO 0x465
#define IDC_SQUADS_SKIN 0x504  // ActiveSkin form control

// Its page of rosters (IDD_SQUAD_ROSTER)
#define IDC_ROSTER_LIST 0x45C
// skin controls, named by their captions
#define IDC_INFO_PANEL 0x550
#define IDC_LIST_PANEL 0x551
#define IDC_KICK 0x552
#define IDC_SUSPEND 0x553
#define IDC_MAKE_MEMBER 0x554
#define IDC_MAKE_FLIGHT_LEADER 0x555
#define IDC_MAKE_DEPUTY 0x556
#define IDC_MAKE_EXECUTIVE 0x557
#define IDC_TRANSFER_LEADER 0x558  // "Transfer Wingleader Status"
// only in the .rc file
#define IDC_ROSTER_KILLS 0x54B
#define IDC_ROSTER_SCORE 0x54C
#define IDC_ROSTER_DEATHS 0x54D
#define IDC_ROSTER_WEBSITE_LABEL 0x54E
#define IDC_ROSTER_WEBSITE 0x473
#define IDC_ROSTER_AGENDA_LABEL 0x54F
#define IDC_ROSTER_AGENDA 0x474

// Its page of messages (IDD_SQUAD_MESSAGES)
#define IDC_SEARCH_RESULTS 0x468
#define IDC_MESSAGES_REQUESTS 0x45A
#define IDC_MESSAGES_PLAYERS 0x46E
#define IDC_MESSAGES_SQUADS 0x46F
#define IDC_MESSAGES_NAME 0x476
#define IDC_ACCEPT_REQUEST 0x44F
#define IDC_DENY_REQUEST 0x450
#define IDC_CLEAR_REQUESTS 0x451   // "Clear All"
#define IDC_DELETE_REQUESTS 0x453  // "Clear Selected"
#define IDC_INVITE 0x469
#define IDC_SOLICIT 0x46A
#define IDC_SEARCH 0x46D
#define IDC_SQUAD_INFO 0x553
// only in the .rc file
#define IDC_DENY_INVITES 0x452

// Its page of treaties (IDD_SQUAD_TREATY)
#define IDC_TREATY_FIND_NAME 0x476
#define IDC_TREATY_SQUAD_LIST 0x49B  // the squads found
#define IDC_TREATY_WITH_LIST 0x4FD   // active treaties
#define IDC_TREATY_TO_LIST 0x4FE     // treaties we have proposed
#define IDC_TREATY_FROM_LIST 0x4FF   // treaties offered to us
// skin controls, named by their captions
#define IDC_PROPOSED_PANEL 0x516  // "Treaties you have proposed"
#define IDC_OFFERED_PANEL 0x517   // "Treaties offered to you"
#define IDC_TREATY_FIND 0x53D
#define IDC_SQUADS_PANEL 0x53E
#define IDC_ACTIVE_PANEL 0x53F  // "Active Pacts and Declarations"
#define IDC_DECLARE_WAR 0x540
#define IDC_NON_AGGRESSION 0x541
#define IDC_NEUTRALITY 0x542
#define IDC_PARTNERSHIP 0x543  // "Strategic Partner"
#define IDC_ALLIANCE 0x544
#define IDC_BREAK_TREATY 0x545   // "Break"
#define IDC_REFUSE_TREATY 0x546  // beside "YES", without a caption
#define IDC_ACCEPT_TREATY 0x547  // "YES"

// The Outerchange (IDD_OC_MAIN, IDD_OC_PROGRESS)
#define IDC_OC_TAB 0x498
#define IDC_OC_SHIPS 0x49B
#define IDC_OC_PAGE_FRAME 0x49E  // on the parent: where the page goes
#define IDC_OC_PROGRESS 0x4F4
#define IDC_OC_STOP 0x4F5
#define IDC_OC_REFRESH 0x53C
// only in the .rc file
#define IDC_OC_PROGRESS_TEXT 0x4F6

// Its bank (IDD_OC_BANK) and the search for a name (IDD_OC_NAME_SEARCH)
#define IDC_OC_SEARCH 0x443
#define IDC_OC_AMOUNT 0x474
#define IDC_OC_TRANSFER_TO 0x475
#define IDC_OC_HISTORY 0x49B
#define IDC_BANK_CREDITS 0x4A1
#define IDC_OC_TRANSFER 0x4A5
#define IDC_OC_INVENTORY 0x4F2
#define IDC_OC_NAME 0x473
#define IDC_OC_RESULTS 0x49B
#define IDC_OC_SQUADS 0x49D  // radio buttons
#define IDC_OC_PLAYERS 0x49F
// only in the .rc file
#define IDC_BANK_MAINTENANCE 0x4A2
#define IDC_BANK_TO_PLAYER 0x49D
#define IDC_BANK_TO_SQUAD 0x49F
#define IDC_BANK_TAX 0x4A6
#define IDC_OC_SEARCH_PLAYERS 0x49E  // the code asks for IDC_OC_PLAYERS

// Its store (IDD_OC_STORE)
#define IDC_OC_QUANTITY 0x473
#define IDC_OC_DESCRIPTION 0x474
#define IDC_STORE_CREDITS 0x475
#define IDC_STORE_MISSILES 0x49C
#define IDC_OC_PODS 0x49D
#define IDC_OC_OWNED 0x49E
#define IDC_OC_GUNS 0x49F
#define IDC_OC_BUY 0x4AA
#define IDC_OC_SELL 0x4AB
#define IDC_STORE_ICON 0x4AC
#define IDC_OC_ITEM 0x4AD
#define IDC_STORE_PRICE 0x4AE
#define IDC_OC_ITEM2 0x4AF
#define IDC_OC_TOTAL 0x4B0

// Its hangar (IDD_OC_HANGER)
#define IDC_OC_SAVE 0x443
#define IDC_HANGER_TAB 0x4B2
#define IDC_OC_CONFIG 0x4B4
#define IDC_HANGER_PRICE 0x4B6
#define IDC_HANGER_ICON 0x4F1
#define IDC_HANGER_TAB_FRAME 0x4FC
#define IDC_OC_NOT_YET 0x4DB  // "System Config Not Yet Implemented"
// only in the .rc file
#define IDC_HANGER_NAME 0x473
#define IDC_HANGER_NAME_LABEL 0x4DC

// The page of guns in it (IDD_OC_GUNS)
#define IDC_OC_GUN1 0x4DF
#define IDC_OC_GUN2 0x49E
#define IDC_OC_GUN3 0x4E2
#define IDC_OC_GUN4 0x49F
#define IDC_OC_GUN5 0x4E7
#define IDC_OC_GUN6 0x4A0
// only in the .rc file
#define IDC_OC_GUN_SPEC 0x494

// The page of racks in it (IDD_OC_RACKS)
#define IDC_OC_PREV_RACK 0x443
#define IDC_OC_ADD_MISSILE 0x444
#define IDC_OC_REMOVE_MISSILE 0x445
#define IDC_RACKS_MISSILES 0x49B
#define IDC_OC_RACK_LIST 0x4FD
#define IDC_OC_RACK 0x4FF
#define IDC_OC_RACK_SIZE 0x500
#define IDC_OC_RACK_SPACE 0x501
#define IDC_OC_RACK_LEFT 0x502
#define IDC_OC_NEXT_RACK 0x53A
// only in the .rc file
#define IDC_OC_RACK_LEFT_LABEL 0x506

// A page of ship systems that nothing opens (IDD_OC_SYSTEMS)
// only in the .rc file
#define IDC_SYSTEM_LIST1 0x4BB
#define IDC_SYSTEM_LIST2 0x4BF
#define IDC_SYSTEM_LIST3 0x4B5
#define IDC_SYSTEM_LIST5 0x4B9
#define IDC_SYSTEM_LIST4 0x4BD
#define IDC_SYSTEM_LIST6 0x4BE
#define IDC_SYSTEM_LIST7 0x4C0
#define IDC_SYSTEM_LIST8 0x4C1
#define IDC_SYSTEM_COMBO8 0x495
#define IDC_SYSTEM_COMBO5 0x4D1
#define IDC_SYSTEM_COMBO2 0x496
#define IDC_SYSTEM_COMBO3 0x497
#define IDC_SYSTEM_COMBO1 0x498
#define IDC_SYSTEM_COMBO4 0x499
#define IDC_SYSTEM_COMBO6 0x49A
#define IDC_SYSTEM_COMBO7 0x49C
#define IDC_SYSTEMS_CLEAR 0x4CE

// The character window (IDD_CHARACTER) and its warnings (IDD_WARNING)
#define IDC_CHARACTER_ATTRIBUTES 0x561
#define IDC_CHARACTER_SKILLS 0x562
#define IDC_CHARACTER_HISTORY 0x563
#define IDC_CHARACTER_DELETE 0x55F
#define IDC_CHARACTER_FRAME 0x56F  // where the pages sit
#define IDC_CHARACTER_SKIN 0x504   // ActiveSkin form control
#define IDC_CHARACTER_POINTS 0x581
#define IDC_CHARACTER_GENDER 0x56B
#define IDC_WARNING_TEXT 0x565
#define IDC_WARNING_YES 0x564
#define IDC_WARNING_NO 0x563

// A new character (IDD_NEW_CHARACTER)
#define IDC_NATIONS_LIST 0x567
#define IDC_NATION_TEXT 0x566
#define IDC_RACES_LIST 0x568
#define IDC_RACE_TEXT 0x569
#define IDC_CREATE_CHARACTER 0x56E
#define IDC_CANCEL_CHARACTER 0x443
#define IDC_SHOW_ALL_RACES 0x56F
#define IDC_SHOW_ALL_NATIONS 0x570
// only in the .rc file
#define IDC_CHARACTER_PAGE_SKIN 0x586

// The page of attributes (IDD_CHARACTER_ATTRIBUTES)
#define IDC_ATTRIBUTES_LIST 0x574
#define IDC_ATTRIBUTE_TEXT 0x56F
#define IDC_ATTRIBUTES_ORGANIZATION 0x56D
#define IDC_ATTRIBUTES_NATION 0x582
#define IDC_ATTRIBUTES_RACE 0x583
#define IDC_ATTRIBUTE_INCREASE 0x580
#define IDC_ATTRIBUTE_DECREASE 0x443
// only in the .rc file
#define IDC_ATTRIBUTES_ORG_TEXT 0x56E

// The page of skills (IDD_CHARACTER_SKILLS)
#define IDC_SKILLS_LIST 0x57A
#define IDC_PERKS_LIST 0x49C
#define IDC_BACKGROUNDS_LIST 0x49D
#define IDC_SKILL_TEXT 0x582
#define IDC_PERK_TEXT 0x583
#define IDC_BACKGROUND_TEXT 0x475
#define IDC_SKILL_INCREASE 0x584
#define IDC_SKILL_DECREASE 0x585
// only in the .rc file
#define IDC_PERK_INCREASE 0x586
#define IDC_PERK_DECREASE 0x587
#define IDC_BACKGROUND_INCREASE 0x588
#define IDC_BACKGROUND_DECREASE 0x589
#define IDC_SKILLS_SKIN 0x58A

// The page of the history (IDD_CHARACTER_HISTORY)
#define IDC_BIRTH_REGION 0x577
#define IDC_POLITICAL_VIEW 0x497
#define IDC_POLITICAL_PARTY 0x495
// only in the .rc file
#define IDC_REGION_TEXT 0x578
#define IDC_VIEW_TEXT 0x579
#define IDC_PARTY_TEXT 0x475
#define IDC_HISTORY_TEXT 0x576
#define IDC_HISTORY_SUBMIT 0x4A7

// A list to choose from that nothing opens (IDD_SELECT)
// only in the .rc file
#define IDC_SELECT_NAME 0x57B
#define IDC_SELECT_TEXT 0x57C
#define IDC_SELECT_OK 0x57D
#define IDC_SELECT_CANCEL 0x443
#define IDC_SELECT_LIST 0x57E

#endif  // RESOURCE_H
