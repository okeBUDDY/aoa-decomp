// Interface the client comm object calls back when chat text arrives
// (base vtable 0x592a90). Both the lobby chat dialog and CAOAStationDlg
// derive from it. Only slot 1 is known; the others are the empty stubs the
// linker folded at 0x403850, 0x44e7f0, 0x44e7e0 and 0x403870.
#ifndef CHATLISTENER_H
#define CHATLISTENER_H

class IChatListener
{
public:
    virtual void Unknown0();            // slot 0 (also called after a password change)
    virtual void OnChatText();
    virtual void Unknown2();
    virtual void StationMessageBox(const char* pcText);   // slot 3 (CAOAStationDlg 0x45f120)
    virtual void Unknown4();
    virtual void Unknown5();
};

#endif
