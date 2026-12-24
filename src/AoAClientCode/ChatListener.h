// Interface the client comm object calls back when chat text arrives
// (base vtable 0x592a90). Both the lobby chat dialog and CAOAStationDlg
// derive from it. Only slot 1 is known; the others are the empty stubs the
// linker folded at 0x403850, 0x44e7f0, 0x44e7e0 and 0x403870.
#ifndef CHATLISTENER_H
#define CHATLISTENER_H

class IChatListener
{
public:
    virtual void OnPasswordChanged();   // slot 0
    virtual void OnChatText();
    virtual void OnHandleList(char (*pacHandles)[0x20]);  // slot 2: the account's ten handles
    virtual void StationMessageBox(const char* pcText);   // slot 3 (CAOAStationDlg 0x45f120)
    // slot 4: no such handle; offer to create it
    virtual void OnHandleMissing(const char* pcHandle, const char* pcPassword);
    virtual void Unknown5();
    virtual void OnRequestFailed(BYTE byType);  // slot 6: a station request got no full answer
};

#endif
